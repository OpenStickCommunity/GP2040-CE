#include "config.pb.h"
#include "base64.h"
#include "hardware/adc.h"
#include "addons/analog.h"
#include "helper.h"

#include "drivermanager.h"
#include "storagemanager.h"
#include "eventmanager.h"
#include "layoutmanager.h"
#include "peripheralmanager.h"
#include "rebootmodes.h"
#include "system.h"
#include "config_utils.h"
#include "webapi_json.h"
#include "types.h"
#include "version.h"

#include "neopicoleds.h"

#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#include <memory>
#include <set>

#include <pico/types.h>

// for hall-effect calibration
#include "hardware/adc.h"

// HTTPD Includes
#include <ArduinoJson.h>
#include "rndis.h"
#include "fs.h"
#include "fscustom.h"
#include "fsdata.h"
#include "lwip/apps/httpd.h"
#include "lwip/def.h"
#include "lwip/mem.h"
#include "advanced_socd.h"
#include "addons/absolute_analog.h"
#include "addons/input_macro.h"
#include "addons/he_trigger.h"
#include "addons/turbo.h"
#include "addons/reactiveleds.h"
#include "addons/i2c_gpio_pcf8575.h"

#define PATH_CGI_ACTION "/cgi/action"

#define LWIP_HTTPD_POST_MAX_PAYLOAD_LEN (1024 * 16)

extern struct fsdata_file file__index_html[];

const static char* spaPaths[] = { "/animation", "/backup", "/display-config", "/led-config", "/pin-mapping", "/settings", "/reset-settings", "/add-ons", "/macro", "/peripheral-mapping", "/boot-mode-mapping" };
const static char* excludePaths[] = { "/css", "/images", "/js", "/static" };
const static uint32_t rebootDelayMs = 500;
// NOTE: these POST buffers are shared across all connections (single global
// state, no locking). Safe for the single-browser web-config use case, but a
// second simultaneous client could corrupt an in-flight POST.
static string http_post_uri;
static char http_post_payload[LWIP_HTTPD_POST_MAX_PAYLOAD_LEN];
static uint16_t http_post_payload_len = 0;

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K>
static void __attribute__((noinline)) readDoc(T& var, const DynamicJsonDocument& doc, const K& key)
{
    // A missing field keeps its saved value
    if (!doc[key].isNull()) var = doc[key];
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T>
static void __attribute__((noinline)) docToValue(T& value, const DynamicJsonDocument& doc, const char* key0, const char* key1, const char* key2)
{
    if (doc[key0][key1][key2] != nullptr)
    {
        value = doc[key0][key1][key2];
    }
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) cleanAddonGpioMappings(Pin_t& addonPin, Pin_t oldAddonPin)
{
    GpioMappingInfo* gpioMappings = Storage::getInstance().getGpioMappings().pins;
    ProfileOptions& profiles = Storage::getInstance().getProfileOptions();

    // if the new addon pin value is valid, mark it assigned in GpioMappings
    if (isValidPin(addonPin))
    {
        gpioMappings[addonPin].action = GpioAction::ASSIGNED_TO_ADDON;
        for (GpioMappings& profile : profiles.gpioMappingsSets) {
            profile.pins[addonPin].action = GpioAction::ASSIGNED_TO_ADDON;
        }
    } else {
        // -1 is our de facto value for "not assigned" in addons
        addonPin = -1;
    }

    // either way now, the addon's pin config is set to its real value, if the
    // old value is a real pin (and different), we should unset it
    if (isValidPin(oldAddonPin) && oldAddonPin != addonPin)
    {
        gpioMappings[oldAddonPin].action = GpioAction::NONE;
        for (GpioMappings& profile : profiles.gpioMappingsSets) {
            profile.pins[oldAddonPin].action = GpioAction::NONE;
        }
    }
}

// Don't inline this function, we do not want to consume stack space in the calling function
// mark every addon pin again before saving, as a pin moved between two fields
// in one save is unset when the second field releases its old pin
static void __attribute__((noinline)) markAddonGpioMappings()
{
    const Mask_t addonPinMask = ConfigUtils::getAddonPinMask(Storage::getInstance().getConfig());

    for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
        if (addonPinMask & (Mask_t{1} << pin)) {
            // the same pin as the old pin marks it and releases nothing
            Pin_t addonPin = pin;
            cleanAddonGpioMappings(addonPin, pin);
        }
    }
}

static void setAddonPin(Pin_t& pin, Pin_t newPin)
{
    const Pin_t oldPin = pin;
    pin = newPin;
    cleanAddonGpioMappings(pin, oldPin);
}

// Don't inline this function, it is called for many fields
static void __attribute__((noinline)) copyString(char* target, size_t size, const char* value)
{
    snprintf(target, size, "%s", value);
}

template <size_t N>
static void copyString(char (&target)[N], const char* value) { copyString(target, N, value); }

// The displays and the web config can only show these
static void __attribute__((noinline)) copyPrintable(char* target, size_t size, const char* value)
{
    size_t length = 0;
    for (; *value != '\0' && length < size - 1; value++) {
        if (*value >= ' ' && *value <= '~') {
            target[length++] = *value;
        }
    }
    target[length] = '\0';
}

template <size_t N>
static void copyPrintable(char (&target)[N], const char* value) { copyPrintable(target, N, value); }

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) docToPin(Pin_t& pin, const DynamicJsonDocument& doc, const char* key0, const char* key1, const char* key2)
{
    Pin_t oldPin = pin;
    if (doc.containsKey(key0) && doc[key0].containsKey(key1) && doc[key0][key1].containsKey(key2))
    {
        pin = doc[key0][key1][key2];
        cleanAddonGpioMappings(pin, oldPin);
    }
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K>
static void __attribute__((noinline)) writeDoc(DynamicJsonDocument& doc, const K& key, const T& var)
{
    doc[key] = var;
}

// Don't inline this function, we do not want to consume stack space in the calling function
// Web-config frontend compatibility workaround
template <typename K>
static void __attribute__((noinline)) writeDoc(DynamicJsonDocument& doc, const K& key, const bool& var)
{
    doc[key] = var ? 1 : 0;
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K0, typename K1>
static void __attribute__((noinline)) writeDoc(DynamicJsonDocument& doc, const K0& key0, const K1& key1, const T& var)
{
    doc[key0][key1] = var;
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K0, typename K1, typename K2>
static void __attribute__((noinline)) writeDoc(DynamicJsonDocument& doc, const K0& key0, const K1& key1, const K2& key2, const T& var)
{
    doc[key0][key1][key2] = var;
}

static int32_t cleanPin(int32_t pin) { return isValidPin(pin) ? pin : -1; }

enum class HttpStatusCode
{
    _200,
    _400,
    _404,
    _500,
};

struct DataAndStatusCode
{
    DataAndStatusCode(string&& data, HttpStatusCode statusCode) :
        data(std::move(data)),
        statusCode(statusCode)
    {}

    string data;
    HttpStatusCode statusCode;
};

static DataAndStatusCode invalidRequest()
{
    return DataAndStatusCode("{ \"error\": \"invalid JSON document\" }", HttpStatusCode::_400);
}

static std::string errorResponse(const char* error)
{
    webapi_Failure response = webapi_Failure_init_zero;
    response.has_error = true; copyString(response.error, error);
    return WebApi::toJSON(response);
}

static std::string successResponse()
{
    webapi_Success response = webapi_Success_init_zero;
    response.has_success = true; response.success = true;
    return WebApi::toJSON(response);
}

// **** WEB SERVER Overrides and Special Functionality ****
int set_file_data(fs_file* file, DataAndStatusCode&& dataAndStatusCode)
{
    const char* statusCodeStr = "";
    switch (dataAndStatusCode.statusCode)
    {
        case HttpStatusCode::_200: statusCodeStr = "200 OK"; break;
        case HttpStatusCode::_400: statusCodeStr = "400 Bad Request"; break;
        case HttpStatusCode::_404: statusCodeStr = "404 Not Found"; break;
        case HttpStatusCode::_500: statusCodeStr = "500 Internal Server Error"; break;
    }

    std::string header = "HTTP/1.0 ";
    header.append(statusCodeStr);
    header.append("\r\n");
    header.append(
        "Server: GP2040-CE " GP2040VERSION "\r\n"
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Content-Length: "
    );

    header.append(std::to_string(dataAndStatusCode.data.length()));
    header.append("\r\n\r\n");

    std::string& data = dataAndStatusCode.data;
    std::string* returnData = new std::string();
    if (data.capacity() - data.size() >= header.size())
    {
        // No second copy, there may be no memory for it
        *returnData = std::move(data);
        returnData->insert(0, header);
    }
    else
    {
        returnData->reserve(header.size() + data.size());
        returnData->append(header);
        returnData->append(data);
    }

    file->data = returnData->c_str();
    file->len = returnData->size();
    file->index = 0;//file->len;
    file->http_header_included = true;
    file->pextension = returnData;  // store for cleanup
    file->is_custom_file = 1;

    return 1;
}

int set_file_data(fs_file *file, string&& data)
{
    if (data.empty())
        return 0;
    return set_file_data(file, DataAndStatusCode(std::move(data), HttpStatusCode::_200));
}

DynamicJsonDocument get_post_data()
{
    DynamicJsonDocument doc(LWIP_HTTPD_POST_MAX_PAYLOAD_LEN);
    deserializeJson(doc, http_post_payload, http_post_payload_len);
    return doc;
}

static void save_hotkey(HotkeyEntry& hotkey, const webapi_Hotkey& request)
{
    if (request.has_auxMask) hotkey.auxMask = request.auxMask;
    if (request.has_action) hotkey.action = request.action;
    if (!request.has_buttonsMask)
        return;

    uint32_t buttonsMask = request.buttonsMask;
    uint32_t dpadMask = 0;
    if (buttonsMask & GAMEPAD_MASK_DU) {
        dpadMask |= GAMEPAD_MASK_UP;
    }
    if (buttonsMask & GAMEPAD_MASK_DD) {
        dpadMask |= GAMEPAD_MASK_DOWN;
    }
    if (buttonsMask & GAMEPAD_MASK_DL) {
        dpadMask |= GAMEPAD_MASK_LEFT;
    }
    if (buttonsMask & GAMEPAD_MASK_DR) {
        dpadMask |= GAMEPAD_MASK_RIGHT;
    }
    buttonsMask &= ~(GAMEPAD_MASK_DU | GAMEPAD_MASK_DD | GAMEPAD_MASK_DL | GAMEPAD_MASK_DR);
    hotkey.dpadMask = dpadMask;
    hotkey.buttonsMask = buttonsMask;
}

static void load_hotkey(webapi_Hotkey& response, const HotkeyEntry& hotkey)
{
    uint32_t buttonsMask = hotkey.buttonsMask;
    if (hotkey.dpadMask & GAMEPAD_MASK_UP) {
        buttonsMask |= GAMEPAD_MASK_DU;
    }
    if (hotkey.dpadMask & GAMEPAD_MASK_DOWN) {
        buttonsMask |= GAMEPAD_MASK_DD;
    }
    if (hotkey.dpadMask & GAMEPAD_MASK_LEFT) {
        buttonsMask |= GAMEPAD_MASK_DL;
    }
    if (hotkey.dpadMask & GAMEPAD_MASK_RIGHT) {
        buttonsMask |= GAMEPAD_MASK_DR;
    }
    response.has_auxMask = true; response.auxMask = hotkey.auxMask;
    response.has_buttonsMask = true; response.buttonsMask = buttonsMask;
    response.has_action = true; response.action = hotkey.action;
}

// LWIP callback on HTTP POST to validate the URI
err_t httpd_post_begin(void *connection, const char *uri, const char *http_request,
                       uint16_t http_request_len, int content_len, char *response_uri,
                       uint16_t response_uri_len, uint8_t *post_auto_wnd)
{
    LWIP_UNUSED_ARG(http_request);
    LWIP_UNUSED_ARG(http_request_len);
    LWIP_UNUSED_ARG(content_len);
    LWIP_UNUSED_ARG(response_uri);
    LWIP_UNUSED_ARG(response_uri_len);
    LWIP_UNUSED_ARG(post_auto_wnd);

    if (!uri || strncmp(uri, "/api", 4) != 0) {
        return ERR_ARG;
    }

    http_post_uri = uri;
    http_post_payload_len = 0;
    memset(http_post_payload, 0, LWIP_HTTPD_POST_MAX_PAYLOAD_LEN);
    return ERR_OK;
}

// LWIP callback on HTTP POST to for receiving payload
err_t httpd_post_receive_data(void *connection, struct pbuf *p)
{
    LWIP_UNUSED_ARG(connection);

    struct pbuf *head = p;

    // Cache the received data to http_post_payload
    while (p != NULL)
    {
        if (http_post_payload_len + p->len <= LWIP_HTTPD_POST_MAX_PAYLOAD_LEN)
        {
            MEMCPY(http_post_payload + http_post_payload_len, p->payload, p->len);
            http_post_payload_len += p->len;
        }
        else // Buffer overflow
        {
            http_post_payload_len = 0xffff;
            break;
        }

        p = p->next;
    }

    // Need to release memory here or will leak (free the chain head, p is NULL after the loop)
    pbuf_free(head);

    // If the buffer overflows, error out
    if (http_post_payload_len == 0xffff) {
        return ERR_BUF;
    }

    return ERR_OK;
}

// LWIP callback to set the HTTP POST response_uri, which can then be looked up via the fs_custom callbacks
void httpd_post_finished(void *connection, char *response_uri, uint16_t response_uri_len)
{
    LWIP_UNUSED_ARG(connection);

    if (http_post_payload_len != 0xffff) {
        strncpy(response_uri, http_post_uri.c_str(), response_uri_len);
        response_uri[response_uri_len - 1] = '\0';
    }
}

std::string serialize_json(DynamicJsonDocument &doc)
{
    std::string data;
    data.reserve(measureJson(doc));
    serializeJson(doc, data);
    return data;
}

std::string getUsedPins()
{
    webapi_UsedPins response = webapi_UsedPins_init_zero;

    GpioMappingInfo* gpioMappings = Storage::getInstance().getGpioMappings().pins;
    for (unsigned int pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
        // NOTE: addons in webconfig break by seeing their own pins here; if/when they
        // are refactored to ignore their own pins from this list, we can include them
        if (gpioMappings[pin].action != GpioAction::NONE &&
                gpioMappings[pin].action != GpioAction::ASSIGNED_TO_ADDON) {
            response.usedPins[response.usedPins_count++] = pin;
        }
    }
    return WebApi::toJSON(response);
}

static bool decodeCustomLayout(const char* base64, size_t maxSize, std::string& decoded)
{
    return Base64::Decode(base64, decoded) &&
        decoded.length() <= maxSize && (decoded.length() % CUSTOM_LAYOUT_ELEMENT_BYTES) == 0;
}

static DataAndStatusCode setDisplayOptions(DisplayOptions& displayOptions)
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_DisplayOptions>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    std::string customLayoutA;
    std::string customLayoutB;
    if (!decodeCustomLayout(request->customLayoutA, sizeof(displayOptions.customLayoutA.bytes), customLayoutA) ||
        !decodeCustomLayout(request->customLayoutB, sizeof(displayOptions.customLayoutB.bytes), customLayoutB))
        return DataAndStatusCode(errorResponse("Invalid custom layout"), HttpStatusCode::_400);

    if (request->has_flipDisplay) displayOptions.flip = request->flipDisplay;
    if (request->has_invertDisplay) displayOptions.invert = request->invertDisplay;
    if (request->has_displayContrast) displayOptions.contrast = request->displayContrast;
    if (request->has_enabled) displayOptions.enabled = request->enabled;
    if (request->has_buttonLayout) displayOptions.buttonLayout = request->buttonLayout;
    if (request->has_buttonLayoutRight) displayOptions.buttonLayoutRight = request->buttonLayoutRight;
    if (request->has_buttonLayoutOrientation) displayOptions.buttonLayoutOrientation = request->buttonLayoutOrientation;
    if (request->has_splashMode) displayOptions.splashMode = request->splashMode;
    if (request->has_splashChoice) displayOptions.splashChoice = request->splashChoice;
    if (request->has_splashDuration) displayOptions.splashDuration = request->splashDuration;
    if (request->has_splashTextEnabled) displayOptions.splashTextEnabled = request->splashTextEnabled;
    if (request->has_splashTextDuration) displayOptions.splashTextDuration = request->splashTextDuration;
    if (request->has_splashTextFirst) displayOptions.splashTextFirst = request->splashTextFirst;
    if (request->has_splashTextLineCount) displayOptions.splashTextLineCount = request->splashTextLineCount;
    if (request->has_displaySaverTimeout) displayOptions.displaySaverTimeout = request->displaySaverTimeout;
    if (request->has_displaySaverMode) displayOptions.displaySaverMode = request->displaySaverMode;
    if (request->has_turnOffWhenSuspended) displayOptions.turnOffWhenSuspended = request->turnOffWhenSuspended;
    if (request->has_inputMode) displayOptions.inputMode = request->inputMode;
    if (request->has_turboMode) displayOptions.turboMode = request->turboMode;
    if (request->has_dpadMode) displayOptions.dpadMode = request->dpadMode;
    if (request->has_socdMode) displayOptions.socdMode = request->socdMode;
    if (request->has_macroMode) displayOptions.macroMode = request->macroMode;
    if (request->has_profileMode) displayOptions.profileMode = request->profileMode;
    if (request->has_inputHistoryEnabled) displayOptions.inputHistoryEnabled = request->inputHistoryEnabled;
    if (request->has_inputHistoryLength) displayOptions.inputHistoryLength = request->inputHistoryLength;
    if (request->has_inputHistoryCol) displayOptions.inputHistoryCol = request->inputHistoryCol;
    if (request->has_inputHistoryRow) displayOptions.inputHistoryRow = request->inputHistoryRow;
    if (request->has_splashTextLine1) copyPrintable(displayOptions.splashTextLine1, request->splashTextLine1);
    if (request->has_splashTextLine2) copyPrintable(displayOptions.splashTextLine2, request->splashTextLine2);
    if (request->has_splashTextLine3) copyPrintable(displayOptions.splashTextLine3, request->splashTextLine3);
    if (request->has_customLayoutA) {
        memcpy(displayOptions.customLayoutA.bytes, customLayoutA.data(), customLayoutA.length());
        displayOptions.customLayoutA.size = customLayoutA.length();
        displayOptions.has_customLayoutA = true;
    }
    if (request->has_customLayoutB) {
        memcpy(displayOptions.customLayoutB.bytes, customLayoutB.data(), customLayoutB.length());
        displayOptions.customLayoutB.size = customLayoutB.length();
        displayOptions.has_customLayoutB = true;
    }

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

DataAndStatusCode setDisplayOptions()
{
    DataAndStatusCode response = setDisplayOptions(Storage::getInstance().getDisplayOptions());
    if (response.statusCode == HttpStatusCode::_200)
        EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return response;
}

DataAndStatusCode setPreviewDisplayOptions()
{
    return setDisplayOptions(Storage::getInstance().getDisplayOptions());
}

std::string getDisplayOptions()
{
    const DisplayOptions& displayOptions = Storage::getInstance().getDisplayOptions();
    auto response = std::make_unique<webapi_DisplayOptions>();
    response->has_flipDisplay = true; response->flipDisplay = displayOptions.flip;
    response->has_invertDisplay = true; response->invertDisplay = displayOptions.invert;
    response->has_displayContrast = true; response->displayContrast = displayOptions.contrast;
    response->has_enabled = true; response->enabled = displayOptions.enabled;
    response->has_buttonLayout = true; response->buttonLayout = displayOptions.buttonLayout;
    response->has_buttonLayoutRight = true; response->buttonLayoutRight = displayOptions.buttonLayoutRight;
    response->has_buttonLayoutOrientation = true; response->buttonLayoutOrientation = displayOptions.buttonLayoutOrientation;
    response->has_splashMode = true; response->splashMode = displayOptions.splashMode;
    response->has_splashChoice = true; response->splashChoice = displayOptions.splashChoice;
    response->has_splashDuration = true; response->splashDuration = displayOptions.splashDuration;
    response->has_splashTextEnabled = true; response->splashTextEnabled = displayOptions.splashTextEnabled;
    response->has_splashTextDuration = true; response->splashTextDuration = displayOptions.splashTextDuration;
    response->has_splashTextFirst = true; response->splashTextFirst = displayOptions.splashTextFirst;
    response->has_splashTextLineCount = true; response->splashTextLineCount = displayOptions.splashTextLineCount;
    response->has_displaySaverTimeout = true; response->displaySaverTimeout = displayOptions.displaySaverTimeout;
    response->has_displaySaverMode = true; response->displaySaverMode = displayOptions.displaySaverMode;
    response->has_turnOffWhenSuspended = true; response->turnOffWhenSuspended = displayOptions.turnOffWhenSuspended;
    response->has_inputMode = true; response->inputMode = displayOptions.inputMode;
    response->has_turboMode = true; response->turboMode = displayOptions.turboMode;
    response->has_dpadMode = true; response->dpadMode = displayOptions.dpadMode;
    response->has_socdMode = true; response->socdMode = displayOptions.socdMode;
    response->has_macroMode = true; response->macroMode = displayOptions.macroMode;
    response->has_profileMode = true; response->profileMode = displayOptions.profileMode;
    response->has_inputHistoryEnabled = true; response->inputHistoryEnabled = displayOptions.inputHistoryEnabled;
    response->has_inputHistoryLength = true; response->inputHistoryLength = displayOptions.inputHistoryLength;
    response->has_inputHistoryCol = true; response->inputHistoryCol = displayOptions.inputHistoryCol;
    response->has_inputHistoryRow = true; response->inputHistoryRow = displayOptions.inputHistoryRow;
    response->has_splashTextLine1 = true; copyString(response->splashTextLine1, displayOptions.splashTextLine1);
    response->has_splashTextLine2 = true; copyString(response->splashTextLine2, displayOptions.splashTextLine2);
    response->has_splashTextLine3 = true; copyString(response->splashTextLine3, displayOptions.splashTextLine3);
    response->has_customLayoutA = true; copyString(response->customLayoutA, Base64::Encode(reinterpret_cast<const char*>(displayOptions.customLayoutA.bytes), displayOptions.customLayoutA.size).c_str());
    response->has_customLayoutB = true; copyString(response->customLayoutB, Base64::Encode(reinterpret_cast<const char*>(displayOptions.customLayoutB.bytes), displayOptions.customLayoutB.size).c_str());
    return WebApi::toJSON(*response);
}

std::string getSplashImage()
{
    const DisplayOptions& displayOptions = Storage::getInstance().getDisplayOptions();
    auto response = std::make_unique<webapi_SplashImage>();
    static_assert(sizeof(response->splashImage) == sizeof(displayOptions.splashImage.bytes));
    memcpy(response->splashImage, displayOptions.splashImage.bytes, displayOptions.splashImage.size);
    response->splashImage_count = displayOptions.splashImage.size;
    return WebApi::toJSON(*response);
}

DataAndStatusCode setSplashImage()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_SplashImageRequest>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    DisplayOptions& displayOptions = Storage::getInstance().getDisplayOptions();
    std::string decoded;
    if (!Base64::Decode(request->splashImage, decoded) ||
            decoded.length() > sizeof(displayOptions.splashImage.bytes)) {
        return DataAndStatusCode(errorResponse("invalid splash image"), HttpStatusCode::_400);
    }

    memcpy(displayOptions.splashImage.bytes, decoded.data(), decoded.length());
    displayOptions.splashImage.size = decoded.length();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

// Everything in a profile except its pins, which are saved differently for the base profile
static void setProfileFields(GpioMappings& mappings, const webapi_PinMappings& request)
{
    copyString(mappings.profileLabel, request.profileLabel);
    mappings.enabled = request.enabled;
    mappings.pinInversionEnabled = request.pinInversionEnabled;
    ConfigUtils::clearInvertedPins(mappings);
    for (pb_size_t i = 0; i < request.invertedPins_count; i++) {
        const int32_t pin = request.invertedPins[i];
        if (pin >= 0 && pin < (int32_t)NUM_BANK0_GPIOS)
            ConfigUtils::setPinInverted(mappings, pin, true);
    }
    if (request.has_socdModeOverride) mappings.socdModeOverride = request.socdModeOverride;
    if (request.has_socdMode) mappings.socdMode = request.socdMode;
}

static void setPinMapping(GpioMappingInfo& mapping, const webapi_PinMapping& request)
{
    mapping.action = request.action;
    mapping.customButtonMask = request.customButtonMask;
    mapping.customDpadMask = request.customDpadMask;
}

static void getPinMapping(webapi_PinMapping& response, const GpioMappingInfo& mapping)
{
    response.has_action = true; response.action = mapping.action;
    response.has_customButtonMask = true; response.customButtonMask = mapping.customButtonMask;
    response.has_customDpadMask = true; response.customDpadMask = mapping.customDpadMask;
}

static void getProfile(webapi_PinMappings& response, const GpioMappings& mappings)
{
    response.has_pin00 = true; getPinMapping(response.pin00, mappings.pins[0]);
    response.has_pin01 = true; getPinMapping(response.pin01, mappings.pins[1]);
    response.has_pin02 = true; getPinMapping(response.pin02, mappings.pins[2]);
    response.has_pin03 = true; getPinMapping(response.pin03, mappings.pins[3]);
    response.has_pin04 = true; getPinMapping(response.pin04, mappings.pins[4]);
    response.has_pin05 = true; getPinMapping(response.pin05, mappings.pins[5]);
    response.has_pin06 = true; getPinMapping(response.pin06, mappings.pins[6]);
    response.has_pin07 = true; getPinMapping(response.pin07, mappings.pins[7]);
    response.has_pin08 = true; getPinMapping(response.pin08, mappings.pins[8]);
    response.has_pin09 = true; getPinMapping(response.pin09, mappings.pins[9]);
    response.has_pin10 = true; getPinMapping(response.pin10, mappings.pins[10]);
    response.has_pin11 = true; getPinMapping(response.pin11, mappings.pins[11]);
    response.has_pin12 = true; getPinMapping(response.pin12, mappings.pins[12]);
    response.has_pin13 = true; getPinMapping(response.pin13, mappings.pins[13]);
    response.has_pin14 = true; getPinMapping(response.pin14, mappings.pins[14]);
    response.has_pin15 = true; getPinMapping(response.pin15, mappings.pins[15]);
    response.has_pin16 = true; getPinMapping(response.pin16, mappings.pins[16]);
    response.has_pin17 = true; getPinMapping(response.pin17, mappings.pins[17]);
    response.has_pin18 = true; getPinMapping(response.pin18, mappings.pins[18]);
    response.has_pin19 = true; getPinMapping(response.pin19, mappings.pins[19]);
    response.has_pin20 = true; getPinMapping(response.pin20, mappings.pins[20]);
    response.has_pin21 = true; getPinMapping(response.pin21, mappings.pins[21]);
    response.has_pin22 = true; getPinMapping(response.pin22, mappings.pins[22]);
    response.has_pin23 = true; getPinMapping(response.pin23, mappings.pins[23]);
    response.has_pin24 = true; getPinMapping(response.pin24, mappings.pins[24]);
    response.has_pin25 = true; getPinMapping(response.pin25, mappings.pins[25]);
    response.has_pin26 = true; getPinMapping(response.pin26, mappings.pins[26]);
    response.has_pin27 = true; getPinMapping(response.pin27, mappings.pins[27]);
    response.has_pin28 = true; getPinMapping(response.pin28, mappings.pins[28]);
    response.has_pin29 = true; getPinMapping(response.pin29, mappings.pins[29]);
#if NUM_BANK0_GPIOS > 32
    response.has_pin30 = true; getPinMapping(response.pin30, mappings.pins[30]);
    response.has_pin31 = true; getPinMapping(response.pin31, mappings.pins[31]);
    response.has_pin32 = true; getPinMapping(response.pin32, mappings.pins[32]);
    response.has_pin33 = true; getPinMapping(response.pin33, mappings.pins[33]);
    response.has_pin34 = true; getPinMapping(response.pin34, mappings.pins[34]);
    response.has_pin35 = true; getPinMapping(response.pin35, mappings.pins[35]);
    response.has_pin36 = true; getPinMapping(response.pin36, mappings.pins[36]);
    response.has_pin37 = true; getPinMapping(response.pin37, mappings.pins[37]);
    response.has_pin38 = true; getPinMapping(response.pin38, mappings.pins[38]);
    response.has_pin39 = true; getPinMapping(response.pin39, mappings.pins[39]);
    response.has_pin40 = true; getPinMapping(response.pin40, mappings.pins[40]);
    response.has_pin41 = true; getPinMapping(response.pin41, mappings.pins[41]);
    response.has_pin42 = true; getPinMapping(response.pin42, mappings.pins[42]);
    response.has_pin43 = true; getPinMapping(response.pin43, mappings.pins[43]);
    response.has_pin44 = true; getPinMapping(response.pin44, mappings.pins[44]);
    response.has_pin45 = true; getPinMapping(response.pin45, mappings.pins[45]);
    response.has_pin46 = true; getPinMapping(response.pin46, mappings.pins[46]);
    response.has_pin47 = true; getPinMapping(response.pin47, mappings.pins[47]);
#endif
    response.has_profileLabel = true; copyString(response.profileLabel, mappings.profileLabel);
    response.has_enabled = true; response.enabled = mappings.enabled;
    response.has_pinInversionEnabled = true; response.pinInversionEnabled = mappings.pinInversionEnabled;
    for (uint32_t pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
        if (ConfigUtils::isPinInverted(mappings, pin))
            response.invertedPins[response.invertedPins_count++] = pin;
    }
    response.has_socdModeOverride = true; response.socdModeOverride = mappings.socdModeOverride;
    response.has_socdMode = true; response.socdMode = mappings.socdMode;
}

static bool isAddonOrReserved(GpioAction action)
{
    return action == GpioAction::RESERVED || action == GpioAction::ASSIGNED_TO_ADDON;
}

static void setProfilePin(GpioMappingInfo& mapping, const GpioMappingInfo& coreMapping, const webapi_PinMapping& request)
{
    // setting a pin shouldn't change a new existing addon/reserved pin
    // but if the profile definition is new, we should still capture the addon/reserved state
    if (!isAddonOrReserved(mapping.action) && !isAddonOrReserved(request.action)) {
        setPinMapping(mapping, request);
    } else if (isAddonOrReserved(request.action) && coreMapping.action == request.action) {
        mapping.action = request.action;
    }
}

DataAndStatusCode setProfileOptions()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_ProfileOptions>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();
    GpioMappings& coreMappings = Storage::getInstance().getGpioMappings();
    const pb_size_t previousCount = profileOptions.gpioMappingsSets_count;
    for (pb_size_t i = 0; i < request->alternativePinMappings_count; i++) {
        const webapi_PinMappings& profile = request->alternativePinMappings[i];
        GpioMappings& mappings = profileOptions.gpioMappingsSets[i];
        setProfilePin(mappings.pins[0], coreMappings.pins[0], profile.pin00);
        setProfilePin(mappings.pins[1], coreMappings.pins[1], profile.pin01);
        setProfilePin(mappings.pins[2], coreMappings.pins[2], profile.pin02);
        setProfilePin(mappings.pins[3], coreMappings.pins[3], profile.pin03);
        setProfilePin(mappings.pins[4], coreMappings.pins[4], profile.pin04);
        setProfilePin(mappings.pins[5], coreMappings.pins[5], profile.pin05);
        setProfilePin(mappings.pins[6], coreMappings.pins[6], profile.pin06);
        setProfilePin(mappings.pins[7], coreMappings.pins[7], profile.pin07);
        setProfilePin(mappings.pins[8], coreMappings.pins[8], profile.pin08);
        setProfilePin(mappings.pins[9], coreMappings.pins[9], profile.pin09);
        setProfilePin(mappings.pins[10], coreMappings.pins[10], profile.pin10);
        setProfilePin(mappings.pins[11], coreMappings.pins[11], profile.pin11);
        setProfilePin(mappings.pins[12], coreMappings.pins[12], profile.pin12);
        setProfilePin(mappings.pins[13], coreMappings.pins[13], profile.pin13);
        setProfilePin(mappings.pins[14], coreMappings.pins[14], profile.pin14);
        setProfilePin(mappings.pins[15], coreMappings.pins[15], profile.pin15);
        setProfilePin(mappings.pins[16], coreMappings.pins[16], profile.pin16);
        setProfilePin(mappings.pins[17], coreMappings.pins[17], profile.pin17);
        setProfilePin(mappings.pins[18], coreMappings.pins[18], profile.pin18);
        setProfilePin(mappings.pins[19], coreMappings.pins[19], profile.pin19);
        setProfilePin(mappings.pins[20], coreMappings.pins[20], profile.pin20);
        setProfilePin(mappings.pins[21], coreMappings.pins[21], profile.pin21);
        setProfilePin(mappings.pins[22], coreMappings.pins[22], profile.pin22);
        setProfilePin(mappings.pins[23], coreMappings.pins[23], profile.pin23);
        setProfilePin(mappings.pins[24], coreMappings.pins[24], profile.pin24);
        setProfilePin(mappings.pins[25], coreMappings.pins[25], profile.pin25);
        setProfilePin(mappings.pins[26], coreMappings.pins[26], profile.pin26);
        setProfilePin(mappings.pins[27], coreMappings.pins[27], profile.pin27);
        setProfilePin(mappings.pins[28], coreMappings.pins[28], profile.pin28);
        setProfilePin(mappings.pins[29], coreMappings.pins[29], profile.pin29);
#if NUM_BANK0_GPIOS > 32
        setProfilePin(mappings.pins[30], coreMappings.pins[30], profile.pin30);
        setProfilePin(mappings.pins[31], coreMappings.pins[31], profile.pin31);
        setProfilePin(mappings.pins[32], coreMappings.pins[32], profile.pin32);
        setProfilePin(mappings.pins[33], coreMappings.pins[33], profile.pin33);
        setProfilePin(mappings.pins[34], coreMappings.pins[34], profile.pin34);
        setProfilePin(mappings.pins[35], coreMappings.pins[35], profile.pin35);
        setProfilePin(mappings.pins[36], coreMappings.pins[36], profile.pin36);
        setProfilePin(mappings.pins[37], coreMappings.pins[37], profile.pin37);
        setProfilePin(mappings.pins[38], coreMappings.pins[38], profile.pin38);
        setProfilePin(mappings.pins[39], coreMappings.pins[39], profile.pin39);
        setProfilePin(mappings.pins[40], coreMappings.pins[40], profile.pin40);
        setProfilePin(mappings.pins[41], coreMappings.pins[41], profile.pin41);
        setProfilePin(mappings.pins[42], coreMappings.pins[42], profile.pin42);
        setProfilePin(mappings.pins[43], coreMappings.pins[43], profile.pin43);
        setProfilePin(mappings.pins[44], coreMappings.pins[44], profile.pin44);
        setProfilePin(mappings.pins[45], coreMappings.pins[45], profile.pin45);
        setProfilePin(mappings.pins[46], coreMappings.pins[46], profile.pin46);
        setProfilePin(mappings.pins[47], coreMappings.pins[47], profile.pin47);
#endif
        mappings.pins_count = NUM_BANK0_GPIOS;
        setProfileFields(mappings, profile);
        if (i >= previousCount) {
            mappings.keyboardMapping = Storage::getInstance().getKeyboardMapping();
            mappings.keyboardButtonMask = coreMappings.keyboardButtonMask;
        }
        profileOptions.gpioMappingsSets_count = i + 1;
    }

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getProfileOptions()
{
    const ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();
    auto response = std::make_unique<webapi_ProfileOptions>();
    for (pb_size_t i = 0; i < profileOptions.gpioMappingsSets_count; i++)
        getProfile(response->alternativePinMappings[i], profileOptions.gpioMappingsSets[i]);
    response->alternativePinMappings_count = profileOptions.gpioMappingsSets_count;
    return WebApi::toJSON(*response);
}

static_assert(ADVANCED_SOCD_SLOT_COUNT == 4);

DataAndStatusCode setGamepadOptions()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_GamepadOptions>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    GamepadOptions& gamepadOptions = Storage::getInstance().getGamepadOptions();
    if (request->has_dpadMode) gamepadOptions.dpadMode = request->dpadMode;
    if (request->has_inputMode) gamepadOptions.inputMode = request->inputMode;
    if (request->has_inputDeviceType) gamepadOptions.inputDeviceType = request->inputDeviceType;
    if (request->has_socdMode) gamepadOptions.socdMode = request->socdMode;
    if (request->has_advancedSOCDEnabled) gamepadOptions.advancedSOCDEnabled = request->advancedSOCDEnabled;
    if (request->has_switchTpShareForDs4) gamepadOptions.switchTpShareForDs4 = request->switchTpShareForDs4;
    if (request->has_lockHotkeys) gamepadOptions.lockHotkeys = request->lockHotkeys;
    if (request->has_fourWayMode) gamepadOptions.fourWayMode = request->fourWayMode;
    if (request->has_profileNumber) gamepadOptions.profileNumber = request->profileNumber;
    if (request->has_debounceDelay) gamepadOptions.debounceDelay = request->debounceDelay;
    if (request->has_inputModeB1) gamepadOptions.inputModeB1 = request->inputModeB1;
    if (request->has_inputModeB2) gamepadOptions.inputModeB2 = request->inputModeB2;
    if (request->has_inputModeB3) gamepadOptions.inputModeB3 = request->inputModeB3;
    if (request->has_inputModeB4) gamepadOptions.inputModeB4 = request->inputModeB4;
    if (request->has_inputModeL1) gamepadOptions.inputModeL1 = request->inputModeL1;
    if (request->has_inputModeL2) gamepadOptions.inputModeL2 = request->inputModeL2;
    if (request->has_inputModeR1) gamepadOptions.inputModeR1 = request->inputModeR1;
    if (request->has_inputModeR2) gamepadOptions.inputModeR2 = request->inputModeR2;
    if (request->has_ps4AuthType) gamepadOptions.ps4AuthType = request->ps4AuthType;
    if (request->has_ps5AuthType) gamepadOptions.ps5AuthType = request->ps5AuthType;
    if (request->has_xinputAuthType) gamepadOptions.xinputAuthType = request->xinputAuthType;
    if (request->has_ps4ControllerIDMode) gamepadOptions.ps4ControllerIDMode = request->ps4ControllerIDMode;
    if (request->has_switchProControllerType) gamepadOptions.switchProControllerType = request->switchProControllerType;
    if (request->has_switchProColorPreset) gamepadOptions.switchProColorPreset = request->switchProColorPreset;
    if (request->has_switchProBodyColor) gamepadOptions.switchProBodyColor = request->switchProBodyColor;
    if (request->has_switchProButtonsColor) gamepadOptions.switchProButtonsColor = request->switchProButtonsColor;
    if (request->has_switchProLeftGripColor) gamepadOptions.switchProLeftGripColor = request->switchProLeftGripColor;
    if (request->has_switchProRightGripColor) gamepadOptions.switchProRightGripColor = request->switchProRightGripColor;
    if (request->has_switchProJoyConColorPreset) gamepadOptions.switchProJoyConColorPreset = request->switchProJoyConColorPreset;
    if (request->has_switchProJoyConLeftBodyColor) gamepadOptions.switchProJoyConLeftBodyColor = request->switchProJoyConLeftBodyColor;
    if (request->has_switchProJoyConLeftButtonsColor) gamepadOptions.switchProJoyConLeftButtonsColor = request->switchProJoyConLeftButtonsColor;
    if (request->has_switchProJoyConRightBodyColor) gamepadOptions.switchProJoyConRightBodyColor = request->switchProJoyConRightBodyColor;
    if (request->has_switchProJoyConRightButtonsColor) gamepadOptions.switchProJoyConRightButtonsColor = request->switchProJoyConRightButtonsColor;
    if (request->has_switch2ProIdentity) gamepadOptions.switch2ProIdentity = request->switch2ProIdentity;
    if (request->has_switch2ProColorPreset) gamepadOptions.switch2ProColorPreset = request->switch2ProColorPreset;
    if (request->has_switch2ProBodyColor) gamepadOptions.switch2ProBodyColor = request->switch2ProBodyColor;
    if (request->has_switch2ProButtonsColor) gamepadOptions.switch2ProButtonsColor = request->switch2ProButtonsColor;
    if (request->has_switch2ProHighlightColor) gamepadOptions.switch2ProHighlightColor = request->switch2ProHighlightColor;
    if (request->has_switch2ProGripColor) gamepadOptions.switch2ProGripColor = request->switch2ProGripColor;
    if (request->has_switch2ProLeftShoulderColor) gamepadOptions.switch2ProLeftShoulderColor = request->switch2ProLeftShoulderColor;
    if (request->has_switch2ProRightShoulderColor) gamepadOptions.switch2ProRightShoulderColor = request->switch2ProRightShoulderColor;
    if (request->has_switch2ProStickColor) gamepadOptions.switch2ProStickColor = request->switch2ProStickColor;
    if (request->has_switch2ProLeftRingColor) gamepadOptions.switch2ProLeftRingColor = request->switch2ProLeftRingColor;
    if (request->has_switch2ProRightRingColor) gamepadOptions.switch2ProRightRingColor = request->switch2ProRightRingColor;
    if (request->has_switch2ProJoyCon2ColorPreset) gamepadOptions.switch2ProJoyCon2ColorPreset = request->switch2ProJoyCon2ColorPreset;
    if (request->has_switch2ProJoyCon2LeftBodyColor) gamepadOptions.switch2ProJoyCon2LeftBodyColor = request->switch2ProJoyCon2LeftBodyColor;
    if (request->has_switch2ProJoyCon2LeftButtonsColor) gamepadOptions.switch2ProJoyCon2LeftButtonsColor = request->switch2ProJoyCon2LeftButtonsColor;
    if (request->has_switch2ProJoyCon2LeftAccentColor) gamepadOptions.switch2ProJoyCon2LeftAccentColor = request->switch2ProJoyCon2LeftAccentColor;
    if (request->has_switch2ProJoyCon2LeftStickColor) gamepadOptions.switch2ProJoyCon2LeftStickColor = request->switch2ProJoyCon2LeftStickColor;
    if (request->has_switch2ProJoyCon2RightBodyColor) gamepadOptions.switch2ProJoyCon2RightBodyColor = request->switch2ProJoyCon2RightBodyColor;
    if (request->has_switch2ProJoyCon2RightButtonsColor) gamepadOptions.switch2ProJoyCon2RightButtonsColor = request->switch2ProJoyCon2RightButtonsColor;
    if (request->has_switch2ProJoyCon2RightAccentColor) gamepadOptions.switch2ProJoyCon2RightAccentColor = request->switch2ProJoyCon2RightAccentColor;
    if (request->has_switch2ProJoyCon2RightStickColor) gamepadOptions.switch2ProJoyCon2RightStickColor = request->switch2ProJoyCon2RightStickColor;
    if (request->has_genericDpadMode) gamepadOptions.genericDpadMode = request->genericDpadMode;
    if (request->has_keyboardInterfaceEnabled) gamepadOptions.keyboardInterfaceEnabled = request->keyboardInterfaceEnabled;
    if (request->has_keyboardInterfaceXInputMode) gamepadOptions.keyboardInterfaceXInputMode = request->keyboardInterfaceXInputMode;
    if (request->has_usbDescOverride) gamepadOptions.usbDescOverride = request->usbDescOverride;
    if (request->has_miniMenuGamepadInput) gamepadOptions.miniMenuGamepadInput = request->miniMenuGamepadInput;
    if (request->has_usbOverrideID) gamepadOptions.usbOverrideID = request->usbOverrideID;

    AdvancedSOCDSlot* socdSlots = gamepadOptions.advancedSOCDSlots;
    if (request->has_advancedSOCD1Enabled) socdSlots[0].enabled = request->advancedSOCD1Enabled;
    if (request->has_advancedSOCD1UpDown) socdSlots[0].upDownMode = request->advancedSOCD1UpDown;
    if (request->has_advancedSOCD1LeftRight) socdSlots[0].leftRightMode = request->advancedSOCD1LeftRight;
    if (request->has_advancedSOCD1Name) {
        copyPrintable(socdSlots[0].name, request->advancedSOCD1Name);
        socdSlots[0].has_name = true;
    }
    if (request->has_advancedSOCD2Enabled) socdSlots[1].enabled = request->advancedSOCD2Enabled;
    if (request->has_advancedSOCD2UpDown) socdSlots[1].upDownMode = request->advancedSOCD2UpDown;
    if (request->has_advancedSOCD2LeftRight) socdSlots[1].leftRightMode = request->advancedSOCD2LeftRight;
    if (request->has_advancedSOCD2Name) {
        copyPrintable(socdSlots[1].name, request->advancedSOCD2Name);
        socdSlots[1].has_name = true;
    }
    if (request->has_advancedSOCD3Enabled) socdSlots[2].enabled = request->advancedSOCD3Enabled;
    if (request->has_advancedSOCD3UpDown) socdSlots[2].upDownMode = request->advancedSOCD3UpDown;
    if (request->has_advancedSOCD3LeftRight) socdSlots[2].leftRightMode = request->advancedSOCD3LeftRight;
    if (request->has_advancedSOCD3Name) {
        copyPrintable(socdSlots[2].name, request->advancedSOCD3Name);
        socdSlots[2].has_name = true;
    }
    if (request->has_advancedSOCD4Enabled) socdSlots[3].enabled = request->advancedSOCD4Enabled;
    if (request->has_advancedSOCD4UpDown) socdSlots[3].upDownMode = request->advancedSOCD4UpDown;
    if (request->has_advancedSOCD4LeftRight) socdSlots[3].leftRightMode = request->advancedSOCD4LeftRight;
    if (request->has_advancedSOCD4Name) {
        copyPrintable(socdSlots[3].name, request->advancedSOCD4Name);
        socdSlots[3].has_name = true;
    }
    gamepadOptions.advancedSOCDSlots_count = ADVANCED_SOCD_SLOT_COUNT;

    if (request->has_usbDescManufacturer) copyString(gamepadOptions.usbDescManufacturer, request->usbDescManufacturer);
    if (request->has_usbDescProduct) copyString(gamepadOptions.usbDescProduct, request->usbDescProduct);
    if (request->has_usbDescVersion) copyString(gamepadOptions.usbDescVersion, request->usbDescVersion);
    if (request->has_usbVendorID) gamepadOptions.usbVendorID = strtoul(request->usbVendorID, nullptr, 16);
    if (request->has_usbProductID) gamepadOptions.usbProductID = strtoul(request->usbProductID, nullptr, 16);

    HotkeyOptions& hotkeyOptions = Storage::getInstance().getHotkeyOptions();
    save_hotkey(hotkeyOptions.hotkey01, request->hotkey01);
    save_hotkey(hotkeyOptions.hotkey02, request->hotkey02);
    save_hotkey(hotkeyOptions.hotkey03, request->hotkey03);
    save_hotkey(hotkeyOptions.hotkey04, request->hotkey04);
    save_hotkey(hotkeyOptions.hotkey05, request->hotkey05);
    save_hotkey(hotkeyOptions.hotkey06, request->hotkey06);
    save_hotkey(hotkeyOptions.hotkey07, request->hotkey07);
    save_hotkey(hotkeyOptions.hotkey08, request->hotkey08);
    save_hotkey(hotkeyOptions.hotkey09, request->hotkey09);
    save_hotkey(hotkeyOptions.hotkey10, request->hotkey10);
    save_hotkey(hotkeyOptions.hotkey11, request->hotkey11);
    save_hotkey(hotkeyOptions.hotkey12, request->hotkey12);
    save_hotkey(hotkeyOptions.hotkey13, request->hotkey13);
    save_hotkey(hotkeyOptions.hotkey14, request->hotkey14);
    save_hotkey(hotkeyOptions.hotkey15, request->hotkey15);
    save_hotkey(hotkeyOptions.hotkey16, request->hotkey16);

    if (request->has_forcedSetupMode)
        Storage::getInstance().getForcedSetupOptions().mode = request->forcedSetupMode;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getGamepadOptions()
{
    const GamepadOptions& gamepadOptions = Storage::getInstance().getGamepadOptions();
    auto response = std::make_unique<webapi_GamepadOptions>();
    response->has_dpadMode = true; response->dpadMode = gamepadOptions.dpadMode;
    response->has_inputMode = true; response->inputMode = gamepadOptions.inputMode;
    response->has_inputDeviceType = true; response->inputDeviceType = gamepadOptions.inputDeviceType;
    response->has_socdMode = true; response->socdMode = gamepadOptions.socdMode;
    response->has_advancedSOCDEnabled = true; response->advancedSOCDEnabled = gamepadOptions.advancedSOCDEnabled;
    response->has_switchTpShareForDs4 = true; response->switchTpShareForDs4 = gamepadOptions.switchTpShareForDs4;
    response->has_lockHotkeys = true; response->lockHotkeys = gamepadOptions.lockHotkeys;
    response->has_fourWayMode = true; response->fourWayMode = gamepadOptions.fourWayMode;
    response->has_profileNumber = true; response->profileNumber = gamepadOptions.profileNumber;
    response->has_debounceDelay = true; response->debounceDelay = gamepadOptions.debounceDelay;
    response->has_inputModeB1 = true; response->inputModeB1 = gamepadOptions.inputModeB1;
    response->has_inputModeB2 = true; response->inputModeB2 = gamepadOptions.inputModeB2;
    response->has_inputModeB3 = true; response->inputModeB3 = gamepadOptions.inputModeB3;
    response->has_inputModeB4 = true; response->inputModeB4 = gamepadOptions.inputModeB4;
    response->has_inputModeL1 = true; response->inputModeL1 = gamepadOptions.inputModeL1;
    response->has_inputModeL2 = true; response->inputModeL2 = gamepadOptions.inputModeL2;
    response->has_inputModeR1 = true; response->inputModeR1 = gamepadOptions.inputModeR1;
    response->has_inputModeR2 = true; response->inputModeR2 = gamepadOptions.inputModeR2;
    response->has_ps4AuthType = true; response->ps4AuthType = gamepadOptions.ps4AuthType;
    response->has_ps5AuthType = true; response->ps5AuthType = gamepadOptions.ps5AuthType;
    response->has_xinputAuthType = true; response->xinputAuthType = gamepadOptions.xinputAuthType;
    response->has_ps4ControllerIDMode = true; response->ps4ControllerIDMode = gamepadOptions.ps4ControllerIDMode;
    response->has_switchProControllerType = true; response->switchProControllerType = gamepadOptions.switchProControllerType;
    response->has_switchProColorPreset = true; response->switchProColorPreset = gamepadOptions.switchProColorPreset;
    response->has_switchProBodyColor = true; response->switchProBodyColor = gamepadOptions.switchProBodyColor;
    response->has_switchProButtonsColor = true; response->switchProButtonsColor = gamepadOptions.switchProButtonsColor;
    response->has_switchProLeftGripColor = true; response->switchProLeftGripColor = gamepadOptions.switchProLeftGripColor;
    response->has_switchProRightGripColor = true; response->switchProRightGripColor = gamepadOptions.switchProRightGripColor;
    response->has_switchProJoyConColorPreset = true; response->switchProJoyConColorPreset = gamepadOptions.switchProJoyConColorPreset;
    response->has_switchProJoyConLeftBodyColor = true; response->switchProJoyConLeftBodyColor = gamepadOptions.switchProJoyConLeftBodyColor;
    response->has_switchProJoyConLeftButtonsColor = true; response->switchProJoyConLeftButtonsColor = gamepadOptions.switchProJoyConLeftButtonsColor;
    response->has_switchProJoyConRightBodyColor = true; response->switchProJoyConRightBodyColor = gamepadOptions.switchProJoyConRightBodyColor;
    response->has_switchProJoyConRightButtonsColor = true; response->switchProJoyConRightButtonsColor = gamepadOptions.switchProJoyConRightButtonsColor;
    response->has_switch2ProIdentity = true; response->switch2ProIdentity = gamepadOptions.switch2ProIdentity;
    response->has_switch2ProColorPreset = true; response->switch2ProColorPreset = gamepadOptions.switch2ProColorPreset;
    response->has_switch2ProBodyColor = true; response->switch2ProBodyColor = gamepadOptions.switch2ProBodyColor;
    response->has_switch2ProButtonsColor = true; response->switch2ProButtonsColor = gamepadOptions.switch2ProButtonsColor;
    response->has_switch2ProHighlightColor = true; response->switch2ProHighlightColor = gamepadOptions.switch2ProHighlightColor;
    response->has_switch2ProGripColor = true; response->switch2ProGripColor = gamepadOptions.switch2ProGripColor;
    response->has_switch2ProLeftShoulderColor = true; response->switch2ProLeftShoulderColor = gamepadOptions.switch2ProLeftShoulderColor;
    response->has_switch2ProRightShoulderColor = true; response->switch2ProRightShoulderColor = gamepadOptions.switch2ProRightShoulderColor;
    response->has_switch2ProStickColor = true; response->switch2ProStickColor = gamepadOptions.switch2ProStickColor;
    response->has_switch2ProLeftRingColor = true; response->switch2ProLeftRingColor = gamepadOptions.switch2ProLeftRingColor;
    response->has_switch2ProRightRingColor = true; response->switch2ProRightRingColor = gamepadOptions.switch2ProRightRingColor;
    response->has_switch2ProJoyCon2ColorPreset = true; response->switch2ProJoyCon2ColorPreset = gamepadOptions.switch2ProJoyCon2ColorPreset;
    response->has_switch2ProJoyCon2LeftBodyColor = true; response->switch2ProJoyCon2LeftBodyColor = gamepadOptions.switch2ProJoyCon2LeftBodyColor;
    response->has_switch2ProJoyCon2LeftButtonsColor = true; response->switch2ProJoyCon2LeftButtonsColor = gamepadOptions.switch2ProJoyCon2LeftButtonsColor;
    response->has_switch2ProJoyCon2LeftAccentColor = true; response->switch2ProJoyCon2LeftAccentColor = gamepadOptions.switch2ProJoyCon2LeftAccentColor;
    response->has_switch2ProJoyCon2LeftStickColor = true; response->switch2ProJoyCon2LeftStickColor = gamepadOptions.switch2ProJoyCon2LeftStickColor;
    response->has_switch2ProJoyCon2RightBodyColor = true; response->switch2ProJoyCon2RightBodyColor = gamepadOptions.switch2ProJoyCon2RightBodyColor;
    response->has_switch2ProJoyCon2RightButtonsColor = true; response->switch2ProJoyCon2RightButtonsColor = gamepadOptions.switch2ProJoyCon2RightButtonsColor;
    response->has_switch2ProJoyCon2RightAccentColor = true; response->switch2ProJoyCon2RightAccentColor = gamepadOptions.switch2ProJoyCon2RightAccentColor;
    response->has_switch2ProJoyCon2RightStickColor = true; response->switch2ProJoyCon2RightStickColor = gamepadOptions.switch2ProJoyCon2RightStickColor;
    response->has_genericDpadMode = true; response->genericDpadMode = gamepadOptions.genericDpadMode;
    response->has_keyboardInterfaceEnabled = true; response->keyboardInterfaceEnabled = gamepadOptions.keyboardInterfaceEnabled;
    response->has_keyboardInterfaceXInputMode = true; response->keyboardInterfaceXInputMode = gamepadOptions.keyboardInterfaceXInputMode;
    response->has_usbDescOverride = true; response->usbDescOverride = gamepadOptions.usbDescOverride;
    response->has_miniMenuGamepadInput = true; response->miniMenuGamepadInput = gamepadOptions.miniMenuGamepadInput;
    response->has_usbOverrideID = true; response->usbOverrideID = gamepadOptions.usbOverrideID;

    const AdvancedSOCDSlot* socdSlots = gamepadOptions.advancedSOCDSlots;
    response->has_advancedSOCD1Enabled = true; response->advancedSOCD1Enabled = socdSlots[0].enabled;
    response->has_advancedSOCD1UpDown = true; response->advancedSOCD1UpDown = socdSlots[0].upDownMode;
    response->has_advancedSOCD1LeftRight = true; response->advancedSOCD1LeftRight = socdSlots[0].leftRightMode;
    response->has_advancedSOCD1Name = true; copyString(response->advancedSOCD1Name, socdSlots[0].name);
    response->has_advancedSOCD2Enabled = true; response->advancedSOCD2Enabled = socdSlots[1].enabled;
    response->has_advancedSOCD2UpDown = true; response->advancedSOCD2UpDown = socdSlots[1].upDownMode;
    response->has_advancedSOCD2LeftRight = true; response->advancedSOCD2LeftRight = socdSlots[1].leftRightMode;
    response->has_advancedSOCD2Name = true; copyString(response->advancedSOCD2Name, socdSlots[1].name);
    response->has_advancedSOCD3Enabled = true; response->advancedSOCD3Enabled = socdSlots[2].enabled;
    response->has_advancedSOCD3UpDown = true; response->advancedSOCD3UpDown = socdSlots[2].upDownMode;
    response->has_advancedSOCD3LeftRight = true; response->advancedSOCD3LeftRight = socdSlots[2].leftRightMode;
    response->has_advancedSOCD3Name = true; copyString(response->advancedSOCD3Name, socdSlots[2].name);
    response->has_advancedSOCD4Enabled = true; response->advancedSOCD4Enabled = socdSlots[3].enabled;
    response->has_advancedSOCD4UpDown = true; response->advancedSOCD4UpDown = socdSlots[3].upDownMode;
    response->has_advancedSOCD4LeftRight = true; response->advancedSOCD4LeftRight = socdSlots[3].leftRightMode;
    response->has_advancedSOCD4Name = true; copyString(response->advancedSOCD4Name, socdSlots[3].name);

    response->has_usbDescManufacturer = true; copyString(response->usbDescManufacturer, gamepadOptions.usbDescManufacturer);
    response->has_usbDescProduct = true; copyString(response->usbDescProduct, gamepadOptions.usbDescProduct);
    response->has_usbDescVersion = true; copyString(response->usbDescVersion, gamepadOptions.usbDescVersion);
    // Write USB Vendor ID and Product ID as 4 character hex strings with 0 padding
    response->has_usbVendorID = true;
    snprintf(response->usbVendorID, sizeof(response->usbVendorID), "%04X", (unsigned int)gamepadOptions.usbVendorID);
    response->has_usbProductID = true;
    snprintf(response->usbProductID, sizeof(response->usbProductID), "%04X", (unsigned int)gamepadOptions.usbProductID);

    response->has_fnButtonPin = true; response->fnButtonPin = -1;
    const GpioMappingInfo* gpioMappings = Storage::getInstance().getGpioMappings().pins;
    for (unsigned int pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
        if (gpioMappings[pin].action == GpioAction::BUTTON_PRESS_FN) {
            response->fnButtonPin = pin;
        }
    }

    const HotkeyOptions& hotkeyOptions = Storage::getInstance().getHotkeyOptions();
    response->has_hotkey01 = true; load_hotkey(response->hotkey01, hotkeyOptions.hotkey01);
    response->has_hotkey02 = true; load_hotkey(response->hotkey02, hotkeyOptions.hotkey02);
    response->has_hotkey03 = true; load_hotkey(response->hotkey03, hotkeyOptions.hotkey03);
    response->has_hotkey04 = true; load_hotkey(response->hotkey04, hotkeyOptions.hotkey04);
    response->has_hotkey05 = true; load_hotkey(response->hotkey05, hotkeyOptions.hotkey05);
    response->has_hotkey06 = true; load_hotkey(response->hotkey06, hotkeyOptions.hotkey06);
    response->has_hotkey07 = true; load_hotkey(response->hotkey07, hotkeyOptions.hotkey07);
    response->has_hotkey08 = true; load_hotkey(response->hotkey08, hotkeyOptions.hotkey08);
    response->has_hotkey09 = true; load_hotkey(response->hotkey09, hotkeyOptions.hotkey09);
    response->has_hotkey10 = true; load_hotkey(response->hotkey10, hotkeyOptions.hotkey10);
    response->has_hotkey11 = true; load_hotkey(response->hotkey11, hotkeyOptions.hotkey11);
    response->has_hotkey12 = true; load_hotkey(response->hotkey12, hotkeyOptions.hotkey12);
    response->has_hotkey13 = true; load_hotkey(response->hotkey13, hotkeyOptions.hotkey13);
    response->has_hotkey14 = true; load_hotkey(response->hotkey14, hotkeyOptions.hotkey14);
    response->has_hotkey15 = true; load_hotkey(response->hotkey15, hotkeyOptions.hotkey15);
    response->has_hotkey16 = true; load_hotkey(response->hotkey16, hotkeyOptions.hotkey16);

    response->has_forcedSetupMode = true; response->forcedSetupMode = Storage::getInstance().getForcedSetupOptions().mode;
    return WebApi::toJSON(*response);
}

DataAndStatusCode setLedOptions()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_LedOptions request = webapi_LedOptions_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    LEDOptions& ledOptions = Storage::getInstance().getLedOptions();

    if (request.has_dataPin) setAddonPin(ledOptions.dataPin, request.dataPin);
    if (request.has_ledFormat) ledOptions.ledFormat = request.ledFormat;
    if (request.has_turnOffWhenSuspended) ledOptions.turnOffWhenSuspended = request.turnOffWhenSuspended;
    if (request.has_brightnessMaximum)
    {
        const uint32_t percentage = std::min<uint32_t>(request.brightnessMaximum, 100);
        ledOptions.brightnessMaximum = std::min<uint32_t>((uint32_t)((float)percentage * 2.55f + 0.5f), 255); //+0.5 to cause it to round to nearest number
    }

    if (request.has_pledType) ledOptions.pledType = request.pledType;
    if (ledOptions.pledType == PLEDType::PLED_TYPE_PWM)
    {
        if (request.has_pledPin1) setAddonPin(ledOptions.pledPin1, request.pledPin1);
        if (request.has_pledPin2) setAddonPin(ledOptions.pledPin2, request.pledPin2);
        if (request.has_pledPin3) setAddonPin(ledOptions.pledPin3, request.pledPin3);
        if (request.has_pledPin4) setAddonPin(ledOptions.pledPin4, request.pledPin4);
    }
    else
    {
        setAddonPin(ledOptions.pledPin1, -1);
        setAddonPin(ledOptions.pledPin2, -1);
        setAddonPin(ledOptions.pledPin3, -1);
        setAddonPin(ledOptions.pledPin4, -1);
    }
    markAddonGpioMappings();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getLedOptions()
{
    const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();

    webapi_LedOptions response = webapi_LedOptions_init_zero;
    response.has_dataPin = true; response.dataPin = cleanPin(ledOptions.dataPin);
    response.has_ledFormat = true; response.ledFormat = ledOptions.ledFormat;
    response.has_turnOffWhenSuspended = true; response.turnOffWhenSuspended = ledOptions.turnOffWhenSuspended;
    response.has_brightnessMaximum = true; response.brightnessMaximum = std::min<uint32_t>((uint32_t)((float)ledOptions.brightnessMaximum / 2.55f + 0.5f), 100); //+0.5 to cause it to round to nearest number
    response.has_pledType = true; response.pledType = ledOptions.pledType;
    response.has_pledPin1 = true; response.pledPin1 = ledOptions.pledPin1;
    response.has_pledPin2 = true; response.pledPin2 = ledOptions.pledPin2;
    response.has_pledPin3 = true; response.pledPin3 = ledOptions.pledPin3;
    response.has_pledPin4 = true; response.pledPin4 = ledOptions.pledPin4;

    return WebApi::toJSON(response);
}

std::string getButtonLayoutDefs()
{
    const size_t capacity = JSON_OBJECT_SIZE(500);
    DynamicJsonDocument doc(capacity);
    uint16_t layoutCtr = 0;

    auto addLeft = [&](uint16_t id) {
        LayoutManager::LayoutList leftLayout = LayoutManager::getInstance().getLeftLayout((ButtonLayout)id);
        if ((leftLayout.size() > 0) || (id == ButtonLayout::BUTTON_LAYOUT_BLANKA) || (id == ButtonLayout::BUTTON_LAYOUT_CUSTOM_DEFINED_A)) writeDoc(doc, "buttonLayout", LayoutManager::getInstance().getButtonLayoutName((ButtonLayout)id), id);
    };
    for (layoutCtr = _ButtonLayout_MIN; layoutCtr < ButtonLayout::BUTTON_LAYOUT_BOARD_DEFINED_A; layoutCtr++) addLeft(layoutCtr);
    for (layoutCtr = ButtonLayout::BUTTON_LAYOUT_BOARD_DEFINED_A + 1; layoutCtr < ButtonLayout::BUTTON_LAYOUT_BOARD_DEFINED_ALT0_A; layoutCtr++) addLeft(layoutCtr);
    addLeft(ButtonLayout::BUTTON_LAYOUT_BOARD_DEFINED_A);
    for (layoutCtr = ButtonLayout::BUTTON_LAYOUT_BOARD_DEFINED_ALT0_A; layoutCtr <= ButtonLayout::BUTTON_LAYOUT_BOARD_DEFINED_ALT7_A; layoutCtr++) addLeft(layoutCtr);
    for (layoutCtr = ButtonLayout::BUTTON_LAYOUT_BOARD_DEFINED_ALT7_A + 1; layoutCtr < _ButtonLayout_ARRAYSIZE; layoutCtr++) addLeft(layoutCtr);

    auto addRight = [&](uint16_t id) {
        LayoutManager::LayoutList rightLayout = LayoutManager::getInstance().getRightLayout((ButtonLayoutRight)id);
        if ((rightLayout.size() > 0) || (id == ButtonLayoutRight::BUTTON_LAYOUT_BLANKB) || (id == ButtonLayoutRight::BUTTON_LAYOUT_CUSTOM_DEFINED_B)) writeDoc(doc, "buttonLayoutRight", LayoutManager::getInstance().getButtonLayoutRightName((ButtonLayoutRight)id), id);
    };
    for (layoutCtr = _ButtonLayoutRight_MIN; layoutCtr < ButtonLayoutRight::BUTTON_LAYOUT_BOARD_DEFINED_B; layoutCtr++) addRight(layoutCtr);
    for (layoutCtr = ButtonLayoutRight::BUTTON_LAYOUT_BOARD_DEFINED_B + 1; layoutCtr < ButtonLayoutRight::BUTTON_LAYOUT_BOARD_DEFINED_ALT0_B; layoutCtr++) addRight(layoutCtr);
    addRight(ButtonLayoutRight::BUTTON_LAYOUT_BOARD_DEFINED_B);
    for (layoutCtr = ButtonLayoutRight::BUTTON_LAYOUT_BOARD_DEFINED_ALT0_B; layoutCtr <= ButtonLayoutRight::BUTTON_LAYOUT_BOARD_DEFINED_ALT7_B; layoutCtr++) addRight(layoutCtr);
    for (layoutCtr = ButtonLayoutRight::BUTTON_LAYOUT_BOARD_DEFINED_ALT7_B + 1; layoutCtr < _ButtonLayoutRight_ARRAYSIZE; layoutCtr++) addRight(layoutCtr);

    return serialize_json(doc);
}

std::string getButtonLayouts()
{
    const DisplayOptions& displayOptions = Storage::getInstance().getDisplayOptions();
    uint16_t elementCtr = 0;

    LayoutManager::LayoutList layoutA = LayoutManager::getInstance().getLayoutA();
    LayoutManager::LayoutList layoutB = LayoutManager::getInstance().getLayoutB();

    const size_t capacity = JSON_OBJECT_SIZE(10) + (layoutA.size() + layoutB.size()) * (JSON_OBJECT_SIZE(14) + 8);
    DynamicJsonDocument doc(capacity);

    writeDoc(doc, "displayLayouts", "buttonLayoutId", displayOptions.buttonLayout);
    for (elementCtr = 0; elementCtr < layoutA.size(); elementCtr++) {
        const size_t elementSize = JSON_OBJECT_SIZE(2) + JSON_OBJECT_SIZE(11);
        DynamicJsonDocument ele(elementSize);

        writeDoc(ele, "elementType", layoutA[elementCtr].elementType);
        writeDoc(ele, "parameters", "x1", layoutA[elementCtr].parameters.x1);
        writeDoc(ele, "parameters", "y1", layoutA[elementCtr].parameters.y1);
        writeDoc(ele, "parameters", "x2", layoutA[elementCtr].parameters.x2);
        writeDoc(ele, "parameters", "y2", layoutA[elementCtr].parameters.y2);
        writeDoc(ele, "parameters", "stroke", layoutA[elementCtr].parameters.stroke);
        writeDoc(ele, "parameters", "fill", layoutA[elementCtr].parameters.fill);
        writeDoc(ele, "parameters", "value", layoutA[elementCtr].parameters.value);
        writeDoc(ele, "parameters", "shape", layoutA[elementCtr].parameters.shape);
        writeDoc(ele, "parameters", "angleStart", layoutA[elementCtr].parameters.angleStart);
        writeDoc(ele, "parameters", "angleEnd", layoutA[elementCtr].parameters.angleEnd);
        writeDoc(ele, "parameters", "closed", layoutA[elementCtr].parameters.closed);
        writeDoc(doc, "displayLayouts", "buttonLayout", std::to_string(elementCtr), ele);
    }

    writeDoc(doc, "displayLayouts", "buttonLayoutRightId", displayOptions.buttonLayoutRight);
    for (elementCtr = 0; elementCtr < layoutB.size(); elementCtr++) {
        const size_t elementSize = JSON_OBJECT_SIZE(2) + JSON_OBJECT_SIZE(11);
        DynamicJsonDocument ele(elementSize);

        writeDoc(ele, "elementType", layoutB[elementCtr].elementType);
        writeDoc(ele, "parameters", "x1", layoutB[elementCtr].parameters.x1);
        writeDoc(ele, "parameters", "y1", layoutB[elementCtr].parameters.y1);
        writeDoc(ele, "parameters", "x2", layoutB[elementCtr].parameters.x2);
        writeDoc(ele, "parameters", "y2", layoutB[elementCtr].parameters.y2);
        writeDoc(ele, "parameters", "stroke", layoutB[elementCtr].parameters.stroke);
        writeDoc(ele, "parameters", "fill", layoutB[elementCtr].parameters.fill);
        writeDoc(ele, "parameters", "value", layoutB[elementCtr].parameters.value);
        writeDoc(ele, "parameters", "shape", layoutB[elementCtr].parameters.shape);
        writeDoc(ele, "parameters", "angleStart", layoutB[elementCtr].parameters.angleStart);
        writeDoc(ele, "parameters", "angleEnd", layoutB[elementCtr].parameters.angleEnd);
        writeDoc(ele, "parameters", "closed", layoutB[elementCtr].parameters.closed);
        writeDoc(doc, "displayLayouts", "buttonLayoutRight", std::to_string(elementCtr), ele);
    }

    return serialize_json(doc);
}

// Missing or unknown sources default to GPIO
static LightInputSource getLightInputSource(uint32_t source)
{
    return source == LightInputSource::LightInputSource_HallEffect
        ? LightInputSource::LightInputSource_HallEffect
        : LightInputSource::LightInputSource_GPIO;
}

static_assert(std::extent_v<decltype(webapi_LightData::Lights)> == FRAME_MAX);
static_assert(std::extent_v<decltype(webapi_AnimationTestLights::Lights)> == FRAME_MAX);

// lightClusterData must have space for FRAME_MAX entries
static void setLights(LightCluster* lightClusterData, const webapi_Light* lights, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        const webapi_Light& light = lights[i];
        lightClusterData[i].lightLocationData = light.firstLedIndex | (light.numLedsOnLight << 8) | (light.xCoord << 16) | ((uint32_t)light.yCoord << 24);
        lightClusterData[i].lightTypeData = light.GPIOPinOrNonButtonIndex | (light.lightType << 8) | ((uint32_t)getLightInputSource(light.inputSource) << 16);
    }
}

DataAndStatusCode setLightsDataOptions()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_LightsDataOptions>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    LEDOptions& options = Storage::getInstance().getLedOptions();
    options.lightClusterDataInitialised = true;
    setLights(options.lightClusterData, request->LightData.Lights, request->LightData.Lights_count);
    options.lightClusterData_count = request->LightData.Lights_count;

    AnimationStation::getInstance().setRestartLeds(true);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getLightsDataOptions()
{
    const LEDOptions& options = Storage::getInstance().getLedOptions();
    const TurboOptions& turboOptions = Storage::getInstance().getAddonOptions().turboOptions;
    auto response = std::make_unique<webapi_LightsDataOptions>();

    response->has_LightData = true;
    webapi_LightData& lightData = response->LightData;
    for (int i = 0; i < options.lightClusterData_count; ++i)
    {
        webapi_Light& light = lightData.Lights[i];
        const LightCluster& cluster = options.lightClusterData[i];
        light.has_firstLedIndex = true; light.firstLedIndex = cluster.lightLocationData & 0xFF;
        light.has_numLedsOnLight = true; light.numLedsOnLight = (cluster.lightLocationData >> 8) & 0xFF;
        light.has_xCoord = true; light.xCoord = (cluster.lightLocationData >> 16) & 0xFF;
        light.has_yCoord = true; light.yCoord = (cluster.lightLocationData >> 24) & 0xFF;
        light.has_GPIOPinOrNonButtonIndex = true; light.GPIOPinOrNonButtonIndex = cluster.lightTypeData & 0xFF;
        light.has_lightType = true; light.lightType = (cluster.lightTypeData >> 8) & 0xFF;
        light.has_inputSource = true; light.inputSource = (cluster.lightTypeData >> 16) & 0xFF;
    }
    lightData.Lights_count = options.lightClusterData_count;
    lightData.has_TurboIsRGB = true; lightData.TurboIsRGB = turboOptions.turboLedType == PLED_TYPE_RGB ? 1 : 0;
    lightData.has_PLedIsRGB = true; lightData.PLedIsRGB = options.pledType == PLED_TYPE_RGB ? 1 : 0;

    return WebApi::toJSON(*response);
}

static const unsigned char LIGHTS_PRESET_DATA_DEFAULT[] = { LIGHT_DATA_DEFAULT };
static const unsigned char LIGHTS_PRESET_DATA_1[] = { LIGHT_DATA_1 };
static const unsigned char LIGHTS_PRESET_DATA_2[] = { LIGHT_DATA_2 };
static const unsigned char LIGHTS_PRESET_DATA_3[] = { LIGHT_DATA_3 };
static const unsigned char LIGHTS_PRESET_DATA_4[] = { LIGHT_DATA_4 };
static const unsigned char LIGHTS_PRESET_DATA_5[] = { LIGHT_DATA_5 };
static const unsigned char LIGHTS_PRESET_DATA_6[] = { LIGHT_DATA_6 };
static const unsigned char LIGHTS_PRESET_DATA_7[] = { LIGHT_DATA_7 };

// The name is empty if the board does not have the preset
static const struct {
    const char* name;
    const unsigned char* data;
    size_t dataSize;
} LIGHTS_PRESETS[] = {
    { LIGHT_DATA_NAME_DEFAULT, LIGHTS_PRESET_DATA_DEFAULT, sizeof(LIGHTS_PRESET_DATA_DEFAULT) },
    { LIGHT_DATA_NAME_1, LIGHTS_PRESET_DATA_1, sizeof(LIGHTS_PRESET_DATA_1) },
    { LIGHT_DATA_NAME_2, LIGHTS_PRESET_DATA_2, sizeof(LIGHTS_PRESET_DATA_2) },
    { LIGHT_DATA_NAME_3, LIGHTS_PRESET_DATA_3, sizeof(LIGHTS_PRESET_DATA_3) },
    { LIGHT_DATA_NAME_4, LIGHTS_PRESET_DATA_4, sizeof(LIGHTS_PRESET_DATA_4) },
    { LIGHT_DATA_NAME_5, LIGHTS_PRESET_DATA_5, sizeof(LIGHTS_PRESET_DATA_5) },
    { LIGHT_DATA_NAME_6, LIGHTS_PRESET_DATA_6, sizeof(LIGHTS_PRESET_DATA_6) },
    { LIGHT_DATA_NAME_7, LIGHTS_PRESET_DATA_7, sizeof(LIGHTS_PRESET_DATA_7) },
};

// An empty object if the board does not have the preset
static std::string getLightsPresetsByIndex(int presetIdx)
{
    const auto& preset = LIGHTS_PRESETS[presetIdx];
    if (preset.name[0] == '\0')
        return "{}";

    auto response = std::make_unique<webapi_LightsPreset>();
    response->has_name = true; copyString(response->name, preset.name);
    response->has_lightData = true;
    webapi_LightData& lightData = response->lightData;
    lightData.Lights_count = std::min<size_t>(preset.dataSize / LIGHT_DATA_ENTRY_SIZE, FRAME_MAX);
    for (int i = 0; i < lightData.Lights_count; ++i)
    {
        webapi_Light& light = lightData.Lights[i];
        const unsigned char* data = preset.data + i * LIGHT_DATA_ENTRY_SIZE;
        light.has_firstLedIndex = true; light.firstLedIndex = data[0];
        light.has_numLedsOnLight = true; light.numLedsOnLight = data[1];
        light.has_xCoord = true; light.xCoord = data[2];
        light.has_yCoord = true; light.yCoord = data[3];
        light.has_GPIOPinOrNonButtonIndex = true; light.GPIOPinOrNonButtonIndex = data[4];
        light.has_lightType = true; light.lightType = data[5];
        light.has_inputSource = true; light.inputSource = (uint8_t)LightDataInputSource(data[5], data[6]);
    }
    return WebApi::toJSON(*response);
}

std::string getLightsPresets0() { return getLightsPresetsByIndex(0); }
std::string getLightsPresets1() { return getLightsPresetsByIndex(1); }
std::string getLightsPresets2() { return getLightsPresetsByIndex(2); }
std::string getLightsPresets3() { return getLightsPresetsByIndex(3); }
std::string getLightsPresets4() { return getLightsPresetsByIndex(4); }
std::string getLightsPresets5() { return getLightsPresetsByIndex(5); }
std::string getLightsPresets6() { return getLightsPresetsByIndex(6); }
std::string getLightsPresets7() { return getLightsPresetsByIndex(7); }

std::string getLightsDataPresets()
{
    std::string presets = "[";
    for (size_t i = 0; i < std::size(LIGHTS_PRESETS); i++)
    {
        if (LIGHTS_PRESETS[i].name[0] == '\0')
            continue;
        if (presets.length() > 1)
            presets.push_back(',');
        presets.append(getLightsPresetsByIndex(i));
    }
    presets.push_back(']');
    return presets;
}

DataAndStatusCode setLightsToDefault()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_LightsToDefaultRequest request = webapi_LightsToDefaultRequest_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()) || request.ResetName[0] == '\0')
        return invalidRequest();

    for (const auto& preset : LIGHTS_PRESETS)
    {
        if (strcmp(request.ResetName, preset.name) == 0)
        {
            AnimationStation::getInstance().AssignLedPreset(preset.data, preset.dataSize);
            break;
        }
    }

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

static_assert(std::extent_v<decltype(webapi_AnimationSettings::profiles)> == MAX_ANIMATION_PROFILES);
static_assert(std::extent_v<decltype(webapi_AnimationSettings::customColors)> == MAX_CUSTOM_COLORS);
static_assert(std::extent_v<decltype(webapi_AnimationProfile::notPressedStaticColors)> >= NUM_BANK0_GPIOS);
static_assert(std::extent_v<decltype(webapi_AnimationProfile::nonButtonStaticColors)> == MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);
static_assert(std::extent_v<decltype(webapi_AnimationProfile::extNotPressedStaticColors)> == MAX_EXT_INPUT_LIGHT_COLOR_INDEXES);

static void setAnimationProfile(AnimationProfile& profile, const webapi_AnimationProfile& request)
{
    profile.bEnabled = request.bEnabled;
    profile.baseNonPressedEffect = request.baseNonPressedEffect;
    profile.basePressedEffect = request.basePressedEffect;
    profile.baseCaseEffect = request.baseCaseEffect;
    profile.buttonPressHoldTimeInMs = request.buttonPressHoldTimeInMs;
    profile.buttonPressFadeOutTimeInMs = request.buttonPressFadeOutTimeInMs;
    profile.nonPressedSpecialColor = request.nonPressedSpecialColor;
    profile.pressedSpecialColor = request.pressedSpecialColor;
    profile.caseSpecialColor = request.caseSpecialColor;
    profile.bNonPressedSpecialColorIsRainbow = request.bNonPressedSpecialColorIsRainbow;
    profile.bPressedSpecialColorIsRainbow = request.bPressedSpecialColorIsRainbow;
    profile.bCaseSpecialColorIsRainbow = request.bCaseSpecialColorIsRainbow;
    profile.bUseCaseLightsInPressedAnimations = request.bUseCaseLightsInPressedAnimations;
    profile.baseCycleTime = request.baseCycleTime - 1;
    profile.basePressedCycleTime = request.basePressedCycleTime - 1;
    profile.baseCaseCycleTime = request.baseCaseCycleTime - 1;
    profile.effectContextParam = (request.nonPressedContextParam & 0xFF)
        | ((request.pressedContextParam & 0xFF) << 8)
        | ((request.caseContextParam & 0xFF) << 16);

    // The request is zero after the colors it has
    memcpy(profile.notPressedStaticColors.bytes, request.notPressedStaticColors, NUM_BANK0_GPIOS);
    profile.notPressedStaticColors.size = NUM_BANK0_GPIOS;
    memcpy(profile.pressedStaticColors.bytes, request.pressedStaticColors, NUM_BANK0_GPIOS);
    profile.pressedStaticColors.size = NUM_BANK0_GPIOS;
    memcpy(profile.nonButtonStaticColors.bytes, request.nonButtonStaticColors, MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);
    profile.nonButtonStaticColors.size = MAX_NON_BUTTON_LIGHT_COLOR_INDEXES;

    // Older UIs and exports omit these
    if (request.extNotPressedStaticColors_count && request.extPressedStaticColors_count) {
        memcpy(profile.extNotPressedStaticColors.bytes, request.extNotPressedStaticColors, MAX_EXT_INPUT_LIGHT_COLOR_INDEXES);
        profile.extNotPressedStaticColors.size = MAX_EXT_INPUT_LIGHT_COLOR_INDEXES;
        memcpy(profile.extPressedStaticColors.bytes, request.extPressedStaticColors, MAX_EXT_INPUT_LIGHT_COLOR_INDEXES);
        profile.extPressedStaticColors.size = MAX_EXT_INPUT_LIGHT_COLOR_INDEXES;
        profile.has_extNotPressedStaticColors = true;
        profile.has_extPressedStaticColors = true;
    }
}

static void getAnimationProfile(webapi_AnimationProfile& response, const AnimationProfile& profile)
{
    response.has_bEnabled = true; response.bEnabled = profile.bEnabled;
    response.has_baseNonPressedEffect = true; response.baseNonPressedEffect = profile.baseNonPressedEffect;
    response.has_basePressedEffect = true; response.basePressedEffect = profile.basePressedEffect;
    response.has_baseCaseEffect = true; response.baseCaseEffect = profile.baseCaseEffect;
    response.has_buttonPressHoldTimeInMs = true; response.buttonPressHoldTimeInMs = profile.buttonPressHoldTimeInMs;
    response.has_buttonPressFadeOutTimeInMs = true; response.buttonPressFadeOutTimeInMs = profile.buttonPressFadeOutTimeInMs;
    response.has_nonPressedSpecialColor = true; response.nonPressedSpecialColor = profile.nonPressedSpecialColor;
    response.has_pressedSpecialColor = true; response.pressedSpecialColor = profile.pressedSpecialColor;
    response.has_caseSpecialColor = true; response.caseSpecialColor = profile.caseSpecialColor;
    response.has_bNonPressedSpecialColorIsRainbow = true; response.bNonPressedSpecialColorIsRainbow = profile.bNonPressedSpecialColorIsRainbow;
    response.has_bPressedSpecialColorIsRainbow = true; response.bPressedSpecialColorIsRainbow = profile.bPressedSpecialColorIsRainbow;
    response.has_bCaseSpecialColorIsRainbow = true; response.bCaseSpecialColorIsRainbow = profile.bCaseSpecialColorIsRainbow;
    response.has_bUseCaseLightsInPressedAnimations = true; response.bUseCaseLightsInPressedAnimations = profile.bUseCaseLightsInPressedAnimations;
    response.has_baseCycleTime = true; response.baseCycleTime = profile.baseCycleTime + 1;
    response.has_basePressedCycleTime = true; response.basePressedCycleTime = profile.basePressedCycleTime + 1;
    response.has_baseCaseCycleTime = true; response.baseCaseCycleTime = profile.baseCaseCycleTime + 1;
    response.has_nonPressedContextParam = true; response.nonPressedContextParam = profile.effectContextParam & 0xFF;
    response.has_pressedContextParam = true; response.pressedContextParam = (profile.effectContextParam >> 8) & 0xFF;
    response.has_caseContextParam = true; response.caseContextParam = (profile.effectContextParam >> 16) & 0xFF;

    memcpy(response.notPressedStaticColors, profile.notPressedStaticColors.bytes, NUM_BANK0_GPIOS);
    response.notPressedStaticColors_count = NUM_BANK0_GPIOS;
    memcpy(response.pressedStaticColors, profile.pressedStaticColors.bytes, NUM_BANK0_GPIOS);
    response.pressedStaticColors_count = NUM_BANK0_GPIOS;
    memcpy(response.nonButtonStaticColors, profile.nonButtonStaticColors.bytes, MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);
    response.nonButtonStaticColors_count = MAX_NON_BUTTON_LIGHT_COLOR_INDEXES;
    memcpy(response.extNotPressedStaticColors, profile.extNotPressedStaticColors.bytes, MAX_EXT_INPUT_LIGHT_COLOR_INDEXES);
    response.extNotPressedStaticColors_count = MAX_EXT_INPUT_LIGHT_COLOR_INDEXES;
    memcpy(response.extPressedStaticColors, profile.extPressedStaticColors.bytes, MAX_EXT_INPUT_LIGHT_COLOR_INDEXES);
    response.extPressedStaticColors_count = MAX_EXT_INPUT_LIGHT_COLOR_INDEXES;
}

DataAndStatusCode setAnimationButtonTestMode()
{
    AnimationStation & AnimStation = AnimationStation::getInstance();
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_AnimationTestModeRequest>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    const webapi_AnimationTestMode& testOptions = request->TestData;
    AnimationStationTestMode testMode = (AnimationStationTestMode)testOptions.testMode;

    //Get current max brightness
    const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
    uint32_t overrideMaxBrightness = ledOptions.brightnessMaximum;
    AnimationOptions& animOptions = Storage::getInstance().getAnimationOptions();
    uint32_t overrideBrightness = animOptions.brightness;

    AnimationProfile testAnimProfile = AnimationProfile_init_zero;
    if(testMode == AnimationStationTestMode::AnimationStation_TestModeProfilePreview)
    {
        setAnimationProfile(testAnimProfile, testOptions.testProfile);

        //Allow instant testing of max brightness or brightness changes without saving
        uint32_t checkedBrightnessMax = std::clamp<uint32_t>(testOptions.overrideMaxBrightness, 0, 100);
        overrideMaxBrightness = int(((float)checkedBrightnessMax * 2.55f) + 0.5f); //+0.5 to cause it to round to nearest number
        overrideMaxBrightness = std::clamp<uint32_t>(overrideMaxBrightness, 0, 255);
        overrideBrightness = std::clamp<uint32_t>(testOptions.overrideBrightness, 0, AnimStation.getBrightnessSteps());

        //Allow instant testing of custom colors without saving
        for(unsigned int customColorsIndex = 0; customColorsIndex < testOptions.overrideCustomColors_count; ++customColorsIndex) {
            AnimStation.SetTestCustomColor(customColorsIndex, testOptions.overrideCustomColors[customColorsIndex]);
        }
    }

    AnimStation.SetTestMode(testMode, &testAnimProfile, overrideBrightness, overrideMaxBrightness);

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

DataAndStatusCode setAnimationButtonTestState()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_AnimationTestStateRequest request = webapi_AnimationTestStateRequest_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    const webapi_AnimationTestLight& testLight = request.TestLight;
    AnimationStation::getInstance().SetTestPinState(testLight.testID, testLight.testIsNonButtonLight, getLightInputSource(testLight.inputSource));

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

// Preview the lights and color format without saving them
DataAndStatusCode setAnimationButtonTestLights()
{
    AnimationStation & AnimStation = AnimationStation::getInstance();
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_AnimationTestLightsRequest>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    const webapi_AnimationTestLights& testLights = request->TestLights;
    setLights(AnimStation.GetTestLights(), testLights.Lights, testLights.Lights_count);
    AnimStation.SetTestLights(testLights.Lights_count, static_cast<LEDFormat>(testLights.ledFormat));

    // Returning the lights as well could use up the board's memory
    return DataAndStatusCode(successResponse(), HttpStatusCode::_200);
}

std::string clearAnimationButtonTestMode()
{
    AnimationStation & AnimStation = AnimationStation::getInstance();
    DynamicJsonDocument doc = get_post_data();

    AnimStation.ClearTestMode();

    return serialize_json(doc);
}

DataAndStatusCode setAnimationProtoOptions()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_AnimationOptions>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    const webapi_AnimationSettings& settings = request->AnimationOptions;
    AnimationOptions& options = Storage::getInstance().getAnimationOptions();
    AnimationStation& AnimStation = AnimationStation::getInstance();

    options.brightness = std::clamp<uint32_t>(settings.brightness, 0, AnimStation.getBrightnessSteps());
    options.autoDisableTime = settings.idletimeout * 1000;
    const bool hasBaseProfile = settings.has_baseProfileIndex && settings.baseProfileIndex >= -1 && settings.baseProfileIndex < MAX_ANIMATION_PROFILES;
    options.baseProfileIndex = hasBaseProfile ? settings.baseProfileIndex : -1;
    AnimStation.SetSavedMode(options.baseProfileIndex);
    memcpy(options.customColors, settings.customColors, settings.customColors_count * sizeof(settings.customColors[0]));
    options.customColors_count = settings.customColors_count;
    for (pb_size_t i = 0; i < settings.profiles_count; i++)
        setAnimationProfile(options.profiles[i], settings.profiles[i]);

    AnimStation.setRestartLeds(true);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getAnimationProtoOptions()
{
    const AnimationOptions& options = Storage::getInstance().getAnimationOptions();
    AnimationStation& AnimStation = AnimationStation::getInstance();
    auto response = std::make_unique<webapi_AnimationOptions>();

    response->has_AnimationOptions = true;
    webapi_AnimationSettings& settings = response->AnimationOptions;
    settings.has_brightness = true; settings.brightness = std::clamp<uint32_t>(options.brightness, 0, AnimStation.getBrightnessSteps());
    settings.has_baseProfileIndex = true; settings.baseProfileIndex = AnimStation.GetSavedMode();
    settings.has_idletimeout = true; settings.idletimeout = options.autoDisableTime / 1000;
    memcpy(settings.customColors, options.customColors, options.customColors_count * sizeof(settings.customColors[0]));
    settings.customColors_count = options.customColors_count;
    for (int i = 0; i < MAX_ANIMATION_PROFILES; i++)
        getAnimationProfile(settings.profiles[i], options.profiles[i]);
    settings.profiles_count = MAX_ANIMATION_PROFILES;

    return WebApi::toJSON(*response);
}

static void setCorePin(GpioMappingInfo& mapping, const webapi_PinMapping& request)
{
    // setting a pin shouldn't change a new existing addon/reserved pin
    if (!isAddonOrReserved(mapping.action) && !isAddonOrReserved(request.action))
        setPinMapping(mapping, request);
}

DataAndStatusCode setPinMappings()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_PinMappings>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    GpioMappings& gpioMappings = Storage::getInstance().getGpioMappings();
    setCorePin(gpioMappings.pins[0], request->pin00);
    setCorePin(gpioMappings.pins[1], request->pin01);
    setCorePin(gpioMappings.pins[2], request->pin02);
    setCorePin(gpioMappings.pins[3], request->pin03);
    setCorePin(gpioMappings.pins[4], request->pin04);
    setCorePin(gpioMappings.pins[5], request->pin05);
    setCorePin(gpioMappings.pins[6], request->pin06);
    setCorePin(gpioMappings.pins[7], request->pin07);
    setCorePin(gpioMappings.pins[8], request->pin08);
    setCorePin(gpioMappings.pins[9], request->pin09);
    setCorePin(gpioMappings.pins[10], request->pin10);
    setCorePin(gpioMappings.pins[11], request->pin11);
    setCorePin(gpioMappings.pins[12], request->pin12);
    setCorePin(gpioMappings.pins[13], request->pin13);
    setCorePin(gpioMappings.pins[14], request->pin14);
    setCorePin(gpioMappings.pins[15], request->pin15);
    setCorePin(gpioMappings.pins[16], request->pin16);
    setCorePin(gpioMappings.pins[17], request->pin17);
    setCorePin(gpioMappings.pins[18], request->pin18);
    setCorePin(gpioMappings.pins[19], request->pin19);
    setCorePin(gpioMappings.pins[20], request->pin20);
    setCorePin(gpioMappings.pins[21], request->pin21);
    setCorePin(gpioMappings.pins[22], request->pin22);
    setCorePin(gpioMappings.pins[23], request->pin23);
    setCorePin(gpioMappings.pins[24], request->pin24);
    setCorePin(gpioMappings.pins[25], request->pin25);
    setCorePin(gpioMappings.pins[26], request->pin26);
    setCorePin(gpioMappings.pins[27], request->pin27);
    setCorePin(gpioMappings.pins[28], request->pin28);
    setCorePin(gpioMappings.pins[29], request->pin29);
#if NUM_BANK0_GPIOS > 32
    setCorePin(gpioMappings.pins[30], request->pin30);
    setCorePin(gpioMappings.pins[31], request->pin31);
    setCorePin(gpioMappings.pins[32], request->pin32);
    setCorePin(gpioMappings.pins[33], request->pin33);
    setCorePin(gpioMappings.pins[34], request->pin34);
    setCorePin(gpioMappings.pins[35], request->pin35);
    setCorePin(gpioMappings.pins[36], request->pin36);
    setCorePin(gpioMappings.pins[37], request->pin37);
    setCorePin(gpioMappings.pins[38], request->pin38);
    setCorePin(gpioMappings.pins[39], request->pin39);
    setCorePin(gpioMappings.pins[40], request->pin40);
    setCorePin(gpioMappings.pins[41], request->pin41);
    setCorePin(gpioMappings.pins[42], request->pin42);
    setCorePin(gpioMappings.pins[43], request->pin43);
    setCorePin(gpioMappings.pins[44], request->pin44);
    setCorePin(gpioMappings.pins[45], request->pin45);
    setCorePin(gpioMappings.pins[46], request->pin46);
    setCorePin(gpioMappings.pins[47], request->pin47);
#endif
    setProfileFields(gpioMappings, *request);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getPinMappings()
{
    auto response = std::make_unique<webapi_PinMappings>();
    getProfile(*response, Storage::getInstance().getGpioMappings());
    return WebApi::toJSON(*response);
}

std::string getBootModeOptions()
{
    const BootModeOptions& bootModeOptions = Storage::getInstance().getBootModeOptions();

    webapi_BootModeOptions response = webapi_BootModeOptions_init_zero;
    static_assert(std::size(response.inputModeMappings) == std::size(bootModeOptions.inputModeMappings));

    response.has_enabled = true; response.enabled = bootModeOptions.enabled;
    response.has_webConfigPinMask = true; response.webConfigPinMask = bootModeOptions.webConfigPinMask;
    response.has_usbModePinMask = true; response.usbModePinMask = bootModeOptions.usbModePinMask;
    response.inputModeMappings_count = bootModeOptions.inputModeMappings_count;
    for (size_t i = 0; i < bootModeOptions.inputModeMappings_count; i++)
    {
        response.inputModeMappings[i].has_pinMask = true; response.inputModeMappings[i].pinMask = bootModeOptions.inputModeMappings[i].pinMask;
        response.inputModeMappings[i].has_inputMode = true; response.inputModeMappings[i].inputMode = bootModeOptions.inputModeMappings[i].inputMode;
        response.inputModeMappings[i].has_profileNumber = true; response.inputModeMappings[i].profileNumber = bootModeOptions.inputModeMappings[i].profileNumber;
    }

    return WebApi::toJSON(response);
}

DataAndStatusCode setBootModeOptions()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_BootModeOptions request = webapi_BootModeOptions_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    BootModeOptions& bootModeOptions = Storage::getInstance().getBootModeOptions();

    if (request.has_enabled) bootModeOptions.enabled = request.enabled;
    if (request.has_webConfigPinMask) bootModeOptions.webConfigPinMask = std::max<int64_t>(request.webConfigPinMask, 0);
    if (request.has_usbModePinMask) bootModeOptions.usbModePinMask = std::max<int64_t>(request.usbModePinMask, 0);

    // A list has no has_XXX flag
    if (doc.containsKey("inputModeMappings"))
    {
        bootModeOptions.inputModeMappings_count = request.inputModeMappings_count;
        for (size_t i = 0; i < request.inputModeMappings_count; i++)
        {
            const webapi_InputModeMapping& mapping = request.inputModeMappings[i];
            bootModeOptions.inputModeMappings[i].pinMask = mapping.has_pinMask ? mapping.pinMask : -1;
            bootModeOptions.inputModeMappings[i].inputMode = mapping.inputMode;
            bootModeOptions.inputModeMappings[i].profileNumber = mapping.profileNumber;
        }
    }

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

static void setKeyboardMapping(KeyboardMapping& mapping, uint32_t& buttonMask, const webapi_KeyMappings& request)
{
    if (request.has_Up) mapping.keyDpadUp = request.Up;
    if (request.has_Down) mapping.keyDpadDown = request.Down;
    if (request.has_Left) mapping.keyDpadLeft = request.Left;
    if (request.has_Right) mapping.keyDpadRight = request.Right;
    if (request.has_B1) mapping.keyButtonB1 = request.B1;
    if (request.has_B2) mapping.keyButtonB2 = request.B2;
    if (request.has_B3) mapping.keyButtonB3 = request.B3;
    if (request.has_B4) mapping.keyButtonB4 = request.B4;
    if (request.has_L1) mapping.keyButtonL1 = request.L1;
    if (request.has_R1) mapping.keyButtonR1 = request.R1;
    if (request.has_L2) mapping.keyButtonL2 = request.L2;
    if (request.has_R2) mapping.keyButtonR2 = request.R2;
    if (request.has_S1) mapping.keyButtonS1 = request.S1;
    if (request.has_S2) mapping.keyButtonS2 = request.S2;
    if (request.has_L3) mapping.keyButtonL3 = request.L3;
    if (request.has_R3) mapping.keyButtonR3 = request.R3;
    if (request.has_A1) mapping.keyButtonA1 = request.A1;
    if (request.has_A2) mapping.keyButtonA2 = request.A2;
    if (request.has_A3) mapping.keyButtonA3 = request.A3;
    if (request.has_A4) mapping.keyButtonA4 = request.A4;
    if (request.has_E1) mapping.keyButtonE1 = request.E1;
    if (request.has_E2) mapping.keyButtonE2 = request.E2;
    if (request.has_E3) mapping.keyButtonE3 = request.E3;
    if (request.has_E4) mapping.keyButtonE4 = request.E4;
    if (request.has_E5) mapping.keyButtonE5 = request.E5;
    if (request.has_E6) mapping.keyButtonE6 = request.E6;
    if (request.has_E7) mapping.keyButtonE7 = request.E7;
    if (request.has_E8) mapping.keyButtonE8 = request.E8;
    if (request.has_E9) mapping.keyButtonE9 = request.E9;
    if (request.has_E10) mapping.keyButtonE10 = request.E10;
    if (request.has_E11) mapping.keyButtonE11 = request.E11;
    if (request.has_E12) mapping.keyButtonE12 = request.E12;
    if (request.has_keyboardButtonMask) buttonMask = request.keyboardButtonMask;
}

static void getKeyboardMapping(webapi_KeyMappings& response, const KeyboardMapping& mapping, uint32_t buttonMask)
{
    response.has_Up = true; response.Up = mapping.keyDpadUp;
    response.has_Down = true; response.Down = mapping.keyDpadDown;
    response.has_Left = true; response.Left = mapping.keyDpadLeft;
    response.has_Right = true; response.Right = mapping.keyDpadRight;
    response.has_B1 = true; response.B1 = mapping.keyButtonB1;
    response.has_B2 = true; response.B2 = mapping.keyButtonB2;
    response.has_B3 = true; response.B3 = mapping.keyButtonB3;
    response.has_B4 = true; response.B4 = mapping.keyButtonB4;
    response.has_L1 = true; response.L1 = mapping.keyButtonL1;
    response.has_R1 = true; response.R1 = mapping.keyButtonR1;
    response.has_L2 = true; response.L2 = mapping.keyButtonL2;
    response.has_R2 = true; response.R2 = mapping.keyButtonR2;
    response.has_S1 = true; response.S1 = mapping.keyButtonS1;
    response.has_S2 = true; response.S2 = mapping.keyButtonS2;
    response.has_L3 = true; response.L3 = mapping.keyButtonL3;
    response.has_R3 = true; response.R3 = mapping.keyButtonR3;
    response.has_A1 = true; response.A1 = mapping.keyButtonA1;
    response.has_A2 = true; response.A2 = mapping.keyButtonA2;
    response.has_A3 = true; response.A3 = mapping.keyButtonA3;
    response.has_A4 = true; response.A4 = mapping.keyButtonA4;
    response.has_E1 = true; response.E1 = mapping.keyButtonE1;
    response.has_E2 = true; response.E2 = mapping.keyButtonE2;
    response.has_E3 = true; response.E3 = mapping.keyButtonE3;
    response.has_E4 = true; response.E4 = mapping.keyButtonE4;
    response.has_E5 = true; response.E5 = mapping.keyButtonE5;
    response.has_E6 = true; response.E6 = mapping.keyButtonE6;
    response.has_E7 = true; response.E7 = mapping.keyButtonE7;
    response.has_E8 = true; response.E8 = mapping.keyButtonE8;
    response.has_E9 = true; response.E9 = mapping.keyButtonE9;
    response.has_E10 = true; response.E10 = mapping.keyButtonE10;
    response.has_E11 = true; response.E11 = mapping.keyButtonE11;
    response.has_E12 = true; response.E12 = mapping.keyButtonE12;
    response.has_keyboardButtonMask = true; response.keyboardButtonMask = buttonMask;
}

DataAndStatusCode setKeyMappings()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_KeyMappings request = webapi_KeyMappings_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    setKeyboardMapping(Storage::getInstance().getKeyboardMapping(),
        Storage::getInstance().getGpioMappings().keyboardButtonMask, request);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getKeyMappings()
{
    webapi_KeyMappings response = webapi_KeyMappings_init_zero;
    getKeyboardMapping(response, Storage::getInstance().getKeyboardMapping(),
        Storage::getInstance().getGpioMappings().keyboardButtonMask);

    return WebApi::toJSON(response);
}

DataAndStatusCode setProfileKeyMappings()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_ProfileKeyMappings request = webapi_ProfileKeyMappings_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();
    const pb_size_t count = std::min(request.profiles_count, profileOptions.gpioMappingsSets_count);
    for (pb_size_t i = 0; i < count; i++)
    {
        GpioMappings& profile = profileOptions.gpioMappingsSets[i];
        setKeyboardMapping(profile.keyboardMapping, profile.keyboardButtonMask, request.profiles[i]);
    }

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getProfileKeyMappings()
{
    const ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();

    webapi_ProfileKeyMappings response = webapi_ProfileKeyMappings_init_zero;
    static_assert(std::size(response.profiles) == std::size(profileOptions.gpioMappingsSets));

    response.profiles_count = profileOptions.gpioMappingsSets_count;
    for (pb_size_t i = 0; i < response.profiles_count; i++)
    {
        const GpioMappings& profile = profileOptions.gpioMappingsSets[i];
        getKeyboardMapping(response.profiles[i], profile.keyboardMapping, profile.keyboardButtonMask);
    }

    return WebApi::toJSON(response);
}

std::string getPeripheralOptions()
{
    const size_t capacity = JSON_OBJECT_SIZE(100);
    DynamicJsonDocument doc(capacity);
    const PeripheralOptions& peripheralOptions = Storage::getInstance().getPeripheralOptions();

    writeDoc(doc, "peripheral", "i2c0", "enabled", peripheralOptions.blockI2C0.enabled);
    writeDoc(doc, "peripheral", "i2c0", "sda",     peripheralOptions.blockI2C0.sda);
    writeDoc(doc, "peripheral", "i2c0", "scl",     peripheralOptions.blockI2C0.scl);
    writeDoc(doc, "peripheral", "i2c0", "speed",   peripheralOptions.blockI2C0.speed);

    writeDoc(doc, "peripheral", "i2c1", "enabled", peripheralOptions.blockI2C1.enabled);
    writeDoc(doc, "peripheral", "i2c1", "sda",     peripheralOptions.blockI2C1.sda);
    writeDoc(doc, "peripheral", "i2c1", "scl",     peripheralOptions.blockI2C1.scl);
    writeDoc(doc, "peripheral", "i2c1", "speed",   peripheralOptions.blockI2C1.speed);

    writeDoc(doc, "peripheral", "spi0", "enabled", peripheralOptions.blockSPI0.enabled);
    writeDoc(doc, "peripheral", "spi0", "rx",      peripheralOptions.blockSPI0.rx);
    writeDoc(doc, "peripheral", "spi0", "cs",      peripheralOptions.blockSPI0.cs);
    writeDoc(doc, "peripheral", "spi0", "sck",     peripheralOptions.blockSPI0.sck);
    writeDoc(doc, "peripheral", "spi0", "tx",      peripheralOptions.blockSPI0.tx);

    writeDoc(doc, "peripheral", "spi1", "enabled", peripheralOptions.blockSPI1.enabled);
    writeDoc(doc, "peripheral", "spi1", "rx",      peripheralOptions.blockSPI1.rx);
    writeDoc(doc, "peripheral", "spi1", "cs",      peripheralOptions.blockSPI1.cs);
    writeDoc(doc, "peripheral", "spi1", "sck",     peripheralOptions.blockSPI1.sck);
    writeDoc(doc, "peripheral", "spi1", "tx",      peripheralOptions.blockSPI1.tx);

    writeDoc(doc, "peripheral", "usb0", "enabled", peripheralOptions.blockUSB0.enabled);
    writeDoc(doc, "peripheral", "usb0", "dp",      peripheralOptions.blockUSB0.dp);
    writeDoc(doc, "peripheral", "usb0", "enable5v",peripheralOptions.blockUSB0.enable5v);
    writeDoc(doc, "peripheral", "usb0", "order",   peripheralOptions.blockUSB0.order);
    writeDoc(doc, "peripheral", "usb0", "disablePulldowns", peripheralOptions.blockUSB0.disablePulldowns);

    return serialize_json(doc);
}

std::string getI2CPeripheralMap() {
    const size_t capacity = JSON_OBJECT_SIZE(500);
    DynamicJsonDocument doc(capacity);

    PeripheralOptions& peripheralOptions = Storage::getInstance().getPeripheralOptions();

    if (peripheralOptions.blockI2C0.enabled && PeripheralManager::getInstance().isI2CEnabled(0)) {
        std::map<uint8_t,bool> result = PeripheralManager::getInstance().getI2C(0)->scan();
        for (std::map<uint8_t,bool>::iterator it = result.begin(); it != result.end(); ++it) {
            writeDoc(doc, "i2c0", std::to_string(it->first), it->second);
        }
    }

    if (peripheralOptions.blockI2C1.enabled && PeripheralManager::getInstance().isI2CEnabled(1)) {
        std::map<uint8_t,bool> result = PeripheralManager::getInstance().getI2C(1)->scan();
        for (std::map<uint8_t,bool>::iterator it = result.begin(); it != result.end(); ++it) {
            writeDoc(doc, "i2c1", std::to_string(it->first), it->second);
        }
    }

    return serialize_json(doc);
}

std::string setPeripheralOptions()
{
    DynamicJsonDocument doc = get_post_data();

    PeripheralOptions& peripheralOptions = Storage::getInstance().getPeripheralOptions();
    Pin_t pinDplus = peripheralOptions.blockUSB0.dp;
    uint32_t pinOrder = peripheralOptions.blockUSB0.order;
    docToValue(pinDplus, doc, "peripheral", "usb0", "dp");
    docToValue(pinOrder, doc, "peripheral", "usb0", "order");
    if (pinDplus != -1 && (!isValidPin(pinDplus) ||
        !isValidPin(pinDplus + (pinOrder ? -1 : 1)))) {
        return "{ \"error\": \"USB D+ and D- must use valid consecutive GPIO pins\" }";
    }

    Pin_t pinDminus = pinDplus == -1 ? -1 : pinDplus + (pinOrder ? -1 : 1);
    Pin_t oldPinDplus = peripheralOptions.blockUSB0.dp;
    Pin_t oldPinDminus = isValidPin(oldPinDplus)
        ? oldPinDplus + (peripheralOptions.blockUSB0.order ? -1 : 1) : -1;
    // Release both old pins before reserving the new pair, including a pin swap.
    Pin_t unsetPin = -1;
    cleanAddonGpioMappings(unsetPin, oldPinDplus);
    cleanAddonGpioMappings(unsetPin, oldPinDminus);

    docToValue(peripheralOptions.blockI2C0.enabled, doc, "peripheral", "i2c0", "enabled");
    docToPin(peripheralOptions.blockI2C0.sda, doc, "peripheral", "i2c0", "sda");
    docToPin(peripheralOptions.blockI2C0.scl, doc, "peripheral", "i2c0", "scl");
    docToValue(peripheralOptions.blockI2C0.speed, doc, "peripheral", "i2c0", "speed");

    docToValue(peripheralOptions.blockI2C1.enabled, doc, "peripheral", "i2c1", "enabled");
    docToPin(peripheralOptions.blockI2C1.sda, doc, "peripheral", "i2c1", "sda");
    docToPin(peripheralOptions.blockI2C1.scl, doc, "peripheral", "i2c1", "scl");
    docToValue(peripheralOptions.blockI2C1.speed, doc, "peripheral", "i2c1", "speed");

    docToValue(peripheralOptions.blockSPI0.enabled, doc,  "peripheral", "spi0", "enabled");
    docToPin(peripheralOptions.blockSPI0.rx, doc,  "peripheral", "spi0", "rx");
    docToPin(peripheralOptions.blockSPI0.cs, doc,  "peripheral", "spi0", "cs");
    docToPin(peripheralOptions.blockSPI0.sck, doc, "peripheral", "spi0", "sck");
    docToPin(peripheralOptions.blockSPI0.tx, doc,  "peripheral", "spi0", "tx");

    docToValue(peripheralOptions.blockSPI1.enabled, doc,  "peripheral", "spi1", "enabled");
    docToPin(peripheralOptions.blockSPI1.rx, doc,  "peripheral", "spi1", "rx");
    docToPin(peripheralOptions.blockSPI1.cs, doc,  "peripheral", "spi1", "cs");
    docToPin(peripheralOptions.blockSPI1.sck, doc, "peripheral", "spi1", "sck");
    docToPin(peripheralOptions.blockSPI1.tx, doc,  "peripheral", "spi1", "tx");

    docToValue(peripheralOptions.blockUSB0.enabled, doc, "peripheral", "usb0", "enabled");
    docToValue(peripheralOptions.blockUSB0.enable5v, doc, "peripheral", "usb0", "enable5v");
    docToValue(peripheralOptions.blockUSB0.disablePulldowns, doc, "peripheral", "usb0", "disablePulldowns");
    peripheralOptions.blockUSB0.dp = pinDplus;
    peripheralOptions.blockUSB0.order = pinOrder;
    cleanAddonGpioMappings(peripheralOptions.blockUSB0.dp, -1);
    cleanAddonGpioMappings(pinDminus, -1);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

static_assert(PCF8575_PIN_COUNT == 16);

static void getExpansionPin(webapi_ExpansionPin& response, const GpioMappingInfo& mapping)
{
    response.has_option = true; response.option = mapping.action;
    response.has_direction = true; response.direction = mapping.direction;
}

std::string getExpansionPins()
{
    const GpioMappingInfo* gpioMappings = Storage::getInstance().getAddonOptions().pcf8575Options.pins;

    webapi_ExpansionPins response = webapi_ExpansionPins_init_zero;
    response.has_pins = true;
    response.pins.pcf8575_count = 1;
    webapi_PCF8575Pins& pins = response.pins.pcf8575[0];
    pins.has_pin00 = true; getExpansionPin(pins.pin00, gpioMappings[0]);
    pins.has_pin01 = true; getExpansionPin(pins.pin01, gpioMappings[1]);
    pins.has_pin02 = true; getExpansionPin(pins.pin02, gpioMappings[2]);
    pins.has_pin03 = true; getExpansionPin(pins.pin03, gpioMappings[3]);
    pins.has_pin04 = true; getExpansionPin(pins.pin04, gpioMappings[4]);
    pins.has_pin05 = true; getExpansionPin(pins.pin05, gpioMappings[5]);
    pins.has_pin06 = true; getExpansionPin(pins.pin06, gpioMappings[6]);
    pins.has_pin07 = true; getExpansionPin(pins.pin07, gpioMappings[7]);
    pins.has_pin08 = true; getExpansionPin(pins.pin08, gpioMappings[8]);
    pins.has_pin09 = true; getExpansionPin(pins.pin09, gpioMappings[9]);
    pins.has_pin10 = true; getExpansionPin(pins.pin10, gpioMappings[10]);
    pins.has_pin11 = true; getExpansionPin(pins.pin11, gpioMappings[11]);
    pins.has_pin12 = true; getExpansionPin(pins.pin12, gpioMappings[12]);
    pins.has_pin13 = true; getExpansionPin(pins.pin13, gpioMappings[13]);
    pins.has_pin14 = true; getExpansionPin(pins.pin14, gpioMappings[14]);
    pins.has_pin15 = true; getExpansionPin(pins.pin15, gpioMappings[15]);

    return WebApi::toJSON(response);
}

static void setExpansionPin(GpioMappingInfo& mapping, const webapi_ExpansionPin& request)
{
    // setting a pin shouldn't change a new existing addon/reserved pin
    if (request.has_option && !isAddonOrReserved(mapping.action) && !isAddonOrReserved(request.option))
    {
        mapping.action = request.option;
        if (request.has_direction) mapping.direction = request.direction;
    }
}

DataAndStatusCode setExpansionPins()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_ExpansionPins request = webapi_ExpansionPins_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    PCF8575Options& pcf8575Options = Storage::getInstance().getAddonOptions().pcf8575Options;
    const webapi_PCF8575Pins& pins = request.pins.pcf8575[0];
    setExpansionPin(pcf8575Options.pins[0], pins.pin00);
    setExpansionPin(pcf8575Options.pins[1], pins.pin01);
    setExpansionPin(pcf8575Options.pins[2], pins.pin02);
    setExpansionPin(pcf8575Options.pins[3], pins.pin03);
    setExpansionPin(pcf8575Options.pins[4], pins.pin04);
    setExpansionPin(pcf8575Options.pins[5], pins.pin05);
    setExpansionPin(pcf8575Options.pins[6], pins.pin06);
    setExpansionPin(pcf8575Options.pins[7], pins.pin07);
    setExpansionPin(pcf8575Options.pins[8], pins.pin08);
    setExpansionPin(pcf8575Options.pins[9], pins.pin09);
    setExpansionPin(pcf8575Options.pins[10], pins.pin10);
    setExpansionPin(pcf8575Options.pins[11], pins.pin11);
    setExpansionPin(pcf8575Options.pins[12], pins.pin12);
    setExpansionPin(pcf8575Options.pins[13], pins.pin13);
    setExpansionPin(pcf8575Options.pins[14], pins.pin14);
    setExpansionPin(pcf8575Options.pins[15], pins.pin15);
    pcf8575Options.pins_count = PCF8575_PIN_COUNT;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

static uint32_t calibrationMuxChannels = 0;
static Pin_t calibrationSelectPins[4][4];
static bool calibrationSeparateSelectPins = false;
static Pin_t calibrationADCPins[4];
static bool calibrationSmoothing = false;
static uint32_t calibrationSmoothingFactor = 0;
static float ema_smoothing;
static uint32_t smoothingRead = 0;

// Get the HE Trigger Options using our manual GPIO input and everything
DataAndStatusCode setHETriggerOptions()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_HETriggerOptions request = webapi_HETriggerOptions_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    calibrationMuxChannels = request.muxChannels;
    calibrationSeparateSelectPins = request.separateSelectPins;
    for (int mux = 0; mux < 4; mux++) {
        // Shared select lines: every mux mirrors mux 0.
        const webapi_HETriggerMux& selectPins = request.muxes[calibrationSeparateSelectPins ? mux : 0];
        calibrationSelectPins[mux][0] = selectPins.has_selectPin0 ? selectPins.selectPin0 : -1;
        calibrationSelectPins[mux][1] = selectPins.has_selectPin1 ? selectPins.selectPin1 : -1;
        calibrationSelectPins[mux][2] = selectPins.has_selectPin2 ? selectPins.selectPin2 : -1;
        calibrationSelectPins[mux][3] = selectPins.has_selectPin3 ? selectPins.selectPin3 : -1;
    }

    calibrationADCPins[0] = request.has_muxADCPin0 ? request.muxADCPin0 : -1;
    calibrationADCPins[1] = request.has_muxADCPin1 ? request.muxADCPin1 : -1;
    calibrationADCPins[2] = request.has_muxADCPin2 ? request.muxADCPin2 : -1;
    calibrationADCPins[3] = request.has_muxADCPin3 ? request.muxADCPin3 : -1;

    calibrationSmoothing = request.heTriggerSmoothing;
    calibrationSmoothingFactor = request.heTriggerSmoothingFactor;
    ema_smoothing = (float)calibrationSmoothingFactor / 100.f; // 99 = max smoothing factor

    uint8_t pinStart, pinEnd;
#if NUM_BANK0_GPIOS <= 32
    pinStart = 26;
    pinEnd = 29;
#elif NUM_BANK0_GPIOS > 32
    pinStart = 40;
    pinEnd = 47;
#endif
    for (int i = 0; i < 4; i++) {
        for (int mux = 0; mux < 4; mux++) {
            Pin_t selectPin = calibrationSelectPins[mux][i];
            if ( selectPin != -1 &&
                    selectPin >= 0 &&
                    selectPin <= pinEnd ) {
                gpio_init(selectPin);
                gpio_set_dir(selectPin, GPIO_OUT);
                gpio_put(selectPin, 0);
            }
        }
        if ( calibrationADCPins[i] != -1 &&
                calibrationADCPins[i] >= pinStart &&
                calibrationADCPins[i] <= pinEnd ) {
            adc_gpio_init(calibrationADCPins[i]);
        }
    }

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

#define ADC_MAX ((1 << 12) - 1) // 4095
uint16_t emaCalculation(uint16_t value, uint16_t previous) {
    float ema_value = (float)value / ADC_MAX;
    float ema_previous = (float)previous / ADC_MAX;
    return ((ema_smoothing*ema_value) + ((1.0f-ema_smoothing) * ema_previous)) * ADC_MAX;
}

// Get the HE Trigger Calibration using our manual GPIO input and everything
DataAndStatusCode getHETriggerVoltage()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_HETriggerVoltageRequest request = webapi_HETriggerVoltageRequest_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    const uint32_t id = request.targetId;
    uint32_t adcSelectPin = 0;

    // Mux Channels determines how many select pins we use
    if (calibrationMuxChannels == 1) {
        if ( id >= (uint32_t)HETriggerAddon::getMuxCount(1) ) {
            return DataAndStatusCode(errorResponse("id out of range"), HttpStatusCode::_200);
        }
        adcSelectPin = calibrationADCPins[id];
    } else if ( calibrationMuxChannels == 4) {
        uint32_t adcNum = id / 4;
        uint32_t channel = (id % 4);
        if ( adcNum >= (uint32_t)HETriggerAddon::getMuxCount(4) ) {
            return DataAndStatusCode(errorResponse("id out of 4-channel mux range"), HttpStatusCode::_200);
        }
        adcSelectPin = calibrationADCPins[adcNum];
        gpio_put(calibrationSelectPins[adcNum][0], channel & 0x01);
        gpio_put(calibrationSelectPins[adcNum][1], (channel >> 1) & 0x01);
    } else if (calibrationMuxChannels == 8) {
        uint32_t adcNum = id / 8;
        uint32_t channel = (id % 8);
        if ( adcNum >= (uint32_t)HETriggerAddon::getMuxCount(8) ) {
            return DataAndStatusCode(errorResponse("id out of 8-channel mux range"), HttpStatusCode::_200);
        }
        adcSelectPin = calibrationADCPins[adcNum];
        gpio_put(calibrationSelectPins[adcNum][0], channel & 0x01);
        gpio_put(calibrationSelectPins[adcNum][1], (channel >> 1) & 0x01);
        gpio_put(calibrationSelectPins[adcNum][2], (channel >> 2) & 0x01);
    } else if (calibrationMuxChannels == 16) {
        uint32_t adcNum = id / 16;
        uint32_t channel = (id % 16);
        if ( adcNum >= (uint32_t)HETriggerAddon::getMuxCount(16) ) {
            return DataAndStatusCode(errorResponse("id out of 16-channel mux range"), HttpStatusCode::_200);
        }
        adcSelectPin = calibrationADCPins[adcNum];
        gpio_put(calibrationSelectPins[adcNum][0], channel & 0x01);
        gpio_put(calibrationSelectPins[adcNum][1], (channel >> 1) & 0x01);
        gpio_put(calibrationSelectPins[adcNum][2], (channel >> 2) & 0x01);
        gpio_put(calibrationSelectPins[adcNum][3], (channel >> 3) & 0x01);
    } else {
        return DataAndStatusCode(errorResponse("mux channels incorrect"), HttpStatusCode::_200);
    }

    if (adcSelectPin < ADC_BASE_PIN || adcSelectPin >= ADC_BASE_PIN + NUM_ADC_CHANNELS - 1) {
        return DataAndStatusCode(errorResponse("adc pin out of range"), HttpStatusCode::_200);
    }
    adc_select_input(adcSelectPin - ADC_BASE_PIN);
    // Web-Config triggers getHECalibration every 50ms, game controller triggers <1ms
    webapi_HETriggerVoltage response = webapi_HETriggerVoltage_init_zero;
    if ( calibrationSmoothing ) {
        uint16_t read;
        for(int i = 0; i < 50; i++) {
            read = adc_read();
            read = emaCalculation(read, smoothingRead);
            smoothingRead = read;
        }
        response.has_voltage = true; response.voltage = read;
    } else {
        response.has_voltage = true; response.voltage = adc_read();
    }
    return DataAndStatusCode(WebApi::toJSON(response), HttpStatusCode::_200);
}

// Reads every scanned trigger in one request for Quick Calibrate; unscanned triggers report -1.
std::string getHETriggerVoltages()
{
    const uint32_t muxChannels = calibrationMuxChannels;
    uint32_t selectBits;
    switch (muxChannels) {
        case 1:  selectBits = 0; break;
        case 4:  selectBits = 2; break;
        case 8:  selectBits = 3; break;
        case 16: selectBits = 4; break;
        default:
            return errorResponse("mux channels incorrect");
    }

    const uint32_t muxCount = HETriggerAddon::getMuxCount(muxChannels);
    webapi_HETriggerVoltages response = webapi_HETriggerVoltages_init_zero;
    static_assert(std::size(response.voltages) == HETRIGGER_COUNT);
    response.voltages_count = HETRIGGER_COUNT;
    for (uint32_t id = 0; id < HETRIGGER_COUNT; id++) {
        const uint32_t mux = id / muxChannels;
        const uint32_t channel = id % muxChannels;
        const Pin_t adcPin = mux < muxCount ? calibrationADCPins[mux] : -1;
        if (!AnalogInput::isAdcPin(adcPin)) {
            response.voltages[id] = -1;
            continue;
        }
        for (uint32_t b = 0; b < selectBits; b++) {
            if (calibrationSelectPins[mux][b] != -1) {
                gpio_put(calibrationSelectPins[mux][b], (channel >> b) & 0x01);
            }
        }
        adc_select_input(adcPin - ADC_BASE_PIN);
        // First sample after a channel switch can carry the previous channel
        adc_read();
        uint16_t read = adc_read();
        if (calibrationSmoothing) {
            uint16_t smoothed = read;
            for (int i = 0; i < 50; i++) {
                smoothed = emaCalculation(adc_read(), smoothed);
            }
            read = smoothed;
        }
        response.voltages[id] = read;
    }
    return WebApi::toJSON(response);
}

std::string getHETriggerCalibrations()
{
    const HETriggerInfo* heTriggers = Storage::getInstance().getAddonOptions().heTriggerOptions.triggers;

    // Store the message on the heap to avoid stack overflow
    const auto response = std::make_unique<webapi_HETriggerCalibrations>();
    static_assert(std::extent_v<decltype(webapi_HETriggerCalibrations::triggers)> == HETRIGGER_COUNT);

    response->triggers_count = HETRIGGER_COUNT;
    for (size_t i = 0; i < HETRIGGER_COUNT; i++)
    {
        response->triggers[i].has_action = true; response->triggers[i].action = heTriggers[i].action;
        response->triggers[i].has_idle = true; response->triggers[i].idle = heTriggers[i].idle;
        response->triggers[i].has_active = true; response->triggers[i].active = heTriggers[i].active;
        response->triggers[i].has_pressed = true; response->triggers[i].pressed = heTriggers[i].pressed;
        response->triggers[i].has_is_polarized = true; response->triggers[i].is_polarized = heTriggers[i].is_polarized;
        response->triggers[i].has_noise = true; response->triggers[i].noise = heTriggers[i].noise;
        response->triggers[i].has_rapidTrigger = true; response->triggers[i].rapidTrigger = heTriggers[i].rapidTrigger;
        response->triggers[i].has_rtPressSensitivity = true; response->triggers[i].rtPressSensitivity = heTriggers[i].rtPressSensitivity;
        response->triggers[i].has_rtReleaseSensitivity = true; response->triggers[i].rtReleaseSensitivity = heTriggers[i].rtReleaseSensitivity;
        response->triggers[i].has_rtSeparateSensitivity = true; response->triggers[i].rtSeparateSensitivity = heTriggers[i].rtSeparateSensitivity;
        response->triggers[i].has_rtContinuous = true; response->triggers[i].rtContinuous = heTriggers[i].rtContinuous;
    }

    return WebApi::toJSON(*response);
}

static float clampSwitchTravel(float travel)
{
    return std::min(std::max(travel, 0.0f), 20.0f);
}

// Set Hall Effect Trigger Calibrations
DataAndStatusCode setHETriggerCalibrations()
{
    DynamicJsonDocument doc = get_post_data();
    // Store the message on the heap to avoid stack overflow
    const auto message = std::make_unique<webapi_HETriggerCalibrationsRequest>();
    webapi_HETriggerCalibrationsRequest& request = *message;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    HETriggerOptions& heTriggerOptions = Storage::getInstance().getAddonOptions().heTriggerOptions;
    for (size_t i = 0; i < request.triggers_count; i++)
    {
        const webapi_HETrigger& trigger = request.triggers[i];
        HETriggerInfo& heTrigger = heTriggerOptions.triggers[i];
        if (trigger.has_action) heTrigger.action = trigger.action;
        if (trigger.has_idle) heTrigger.idle = trigger.idle;
        if (trigger.has_active) heTrigger.active = trigger.active;
        if (trigger.has_pressed) heTrigger.pressed = trigger.pressed;
        if (trigger.has_is_polarized) heTrigger.is_polarized = trigger.is_polarized;
        if (trigger.has_noise) heTrigger.noise = trigger.noise;
        if (trigger.has_rapidTrigger) heTrigger.rapidTrigger = trigger.rapidTrigger;
        if (trigger.has_rtSeparateSensitivity) heTrigger.rtSeparateSensitivity = trigger.rtSeparateSensitivity;
        if (trigger.has_rtContinuous) heTrigger.rtContinuous = trigger.rtContinuous;
        // Older backups have no sensitivities; derive them like the config migration does.
        const int32_t legacySensitivity = heTrigger.noise + 1;
        heTrigger.rtPressSensitivity = trigger.has_rtPressSensitivity ? trigger.rtPressSensitivity : legacySensitivity;
        heTrigger.rtReleaseSensitivity = trigger.has_rtReleaseSensitivity ? trigger.rtReleaseSensitivity : legacySensitivity;
    }

    if (request.has_heTriggerSwitchTravel) heTriggerOptions.switchTravel = request.heTriggerSwitchTravel;
    heTriggerOptions.switchTravel = clampSwitchTravel(heTriggerOptions.switchTravel);
    heTriggerOptions.triggers_count = HETRIGGER_COUNT;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}


std::string getReactiveLEDs()
{
    const ReactiveLEDInfo* ledInfo = Storage::getInstance().getAddonOptions().reactiveLEDOptions.leds;

    webapi_ReactiveLEDs response = webapi_ReactiveLEDs_init_zero;
    static_assert(std::size(response.leds) == REACTIVE_LED_COUNT);

    response.leds_count = REACTIVE_LED_COUNT;
    for (size_t led = 0; led < REACTIVE_LED_COUNT; led++)
    {
        response.leds[led].has_pin = true; response.leds[led].pin = ledInfo[led].pin;
        response.leds[led].has_action = true; response.leds[led].action = ledInfo[led].action;
        response.leds[led].has_modeDown = true; response.leds[led].modeDown = ledInfo[led].modeDown;
        response.leds[led].has_modeUp = true; response.leds[led].modeUp = ledInfo[led].modeUp;
    }

    return WebApi::toJSON(response);
}

DataAndStatusCode setReactiveLEDs()
{
    DynamicJsonDocument doc = get_post_data();
    webapi_ReactiveLEDs request = webapi_ReactiveLEDs_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    ReactiveLEDOptions& reactiveLEDOptions = Storage::getInstance().getAddonOptions().reactiveLEDOptions;
    for (size_t led = 0; led < request.leds_count; led++)
    {
        if (request.leds[led].has_pin) setAddonPin(reactiveLEDOptions.leds[led].pin, request.leds[led].pin);
        if (request.leds[led].has_action) reactiveLEDOptions.leds[led].action = request.leds[led].action;
        if (request.leds[led].has_modeDown) reactiveLEDOptions.leds[led].modeDown = request.leds[led].modeDown;
        if (request.leds[led].has_modeUp) reactiveLEDOptions.leds[led].modeUp = request.leds[led].modeUp;
    }
    reactiveLEDOptions.leds_count = REACTIVE_LED_COUNT;
    markAddonGpioMappings();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

static_assert(TURBO_TOGGLE_SLOT_COUNT == 8);
static_assert(ABSOLUTE_ANALOG_COUNT == 9);

DataAndStatusCode setAddonOptions()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_AddonsOptions>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    AddonOptions& addonOptions = Storage::getInstance().getAddonOptions();

    AnalogOptions& analogOptions = addonOptions.analogOptions;
    if (request->has_analogAdc1PinX) setAddonPin(analogOptions.analogAdc1PinX, request->analogAdc1PinX);
    if (request->has_analogAdc1PinY) setAddonPin(analogOptions.analogAdc1PinY, request->analogAdc1PinY);
    if (request->has_analogAdc1Mode) analogOptions.analogAdc1Mode = request->analogAdc1Mode;
    if (request->has_analogAdc1Invert) analogOptions.analogAdc1Invert = request->analogAdc1Invert;
    if (request->has_analogAdc2PinX) setAddonPin(analogOptions.analogAdc2PinX, request->analogAdc2PinX);
    if (request->has_analogAdc2PinY) setAddonPin(analogOptions.analogAdc2PinY, request->analogAdc2PinY);
    if (request->has_analogAdc2Mode) analogOptions.analogAdc2Mode = request->analogAdc2Mode;
    if (request->has_analogAdc2Invert) analogOptions.analogAdc2Invert = request->analogAdc2Invert;
    if (request->has_forced_circularity) analogOptions.forced_circularity = request->forced_circularity;
    if (request->has_forced_circularity2) analogOptions.forced_circularity2 = request->forced_circularity2;
    if (request->has_inner_deadzone) analogOptions.inner_deadzone = request->inner_deadzone;
    if (request->has_inner_deadzone2) analogOptions.inner_deadzone2 = request->inner_deadzone2;
    if (request->has_outer_deadzone) analogOptions.outer_deadzone = request->outer_deadzone;
    if (request->has_outer_deadzone2) analogOptions.outer_deadzone2 = request->outer_deadzone2;
    if (request->has_auto_calibrate) analogOptions.auto_calibrate = request->auto_calibrate;
    if (request->has_auto_calibrate2) analogOptions.auto_calibrate2 = request->auto_calibrate2;
    if (request->has_joystickCenterX) analogOptions.joystick_center_x = request->joystickCenterX;
    if (request->has_joystickCenterY) analogOptions.joystick_center_y = request->joystickCenterY;
    if (request->has_joystickCenterX2) analogOptions.joystick_center_x2 = request->joystickCenterX2;
    if (request->has_joystickCenterY2) analogOptions.joystick_center_y2 = request->joystickCenterY2;
    if (request->has_joystickMinX) analogOptions.joystick_min_x = request->joystickMinX;
    if (request->has_joystickMaxX) analogOptions.joystick_max_x = request->joystickMaxX;
    if (request->has_joystickMinY) analogOptions.joystick_min_y = request->joystickMinY;
    if (request->has_joystickMaxY) analogOptions.joystick_max_y = request->joystickMaxY;
    if (request->has_joystickMinX2) analogOptions.joystick_min_x2 = request->joystickMinX2;
    if (request->has_joystickMaxX2) analogOptions.joystick_max_x2 = request->joystickMaxX2;
    if (request->has_joystickMinY2) analogOptions.joystick_min_y2 = request->joystickMinY2;
    if (request->has_joystickMaxY2) analogOptions.joystick_max_y2 = request->joystickMaxY2;
    if (request->has_analog_smoothing) analogOptions.analog_smoothing = request->analog_smoothing;
    if (request->has_analog_smoothing2) analogOptions.analog_smoothing2 = request->analog_smoothing2;
    if (request->has_smoothing_factor) analogOptions.smoothing_factor = request->smoothing_factor;
    if (request->has_smoothing_factor2) analogOptions.smoothing_factor2 = request->smoothing_factor2;
    if (request->has_analog_error) analogOptions.analog_error = request->analog_error;
    if (request->has_analog_error2) analogOptions.analog_error2 = request->analog_error2;
    if (request->has_AnalogInputEnabled) analogOptions.enabled = request->AnalogInputEnabled;

    BootselButtonOptions& bootselButtonOptions = addonOptions.bootselButtonOptions;
    if (request->has_bootselButtonMap) bootselButtonOptions.buttonMap = request->bootselButtonMap;
    if (request->has_BootselButtonAddonEnabled) bootselButtonOptions.enabled = request->BootselButtonAddonEnabled;

    BuzzerOptions& buzzerOptions = addonOptions.buzzerOptions;
    if (request->has_buzzerPin) setAddonPin(buzzerOptions.pin, request->buzzerPin);
    if (request->has_buzzerVolume) buzzerOptions.volume = request->buzzerVolume;
    if (request->has_buzzerEnablePin) buzzerOptions.enablePin = request->buzzerEnablePin;
    if (request->has_BuzzerSpeakerAddonEnabled) buzzerOptions.enabled = request->BuzzerSpeakerAddonEnabled;
    if (request->has_songPattern) copyString(buzzerOptions.songPattern, request->songPattern);

    DualDirectionalOptions& dualDirectionalOptions = addonOptions.dualDirectionalOptions;
    if (request->has_dualDirDpadMode) dualDirectionalOptions.dpadMode = request->dualDirDpadMode;
    if (request->has_dualDirCombineMode) dualDirectionalOptions.combineMode = request->dualDirCombineMode;
    if (request->has_dualDirFourWayMode) dualDirectionalOptions.fourWayMode = request->dualDirFourWayMode;
    if (request->has_DualDirectionalInputEnabled) dualDirectionalOptions.enabled = request->DualDirectionalInputEnabled;

    TiltOptions& tiltOptions = addonOptions.tiltOptions;
    if (request->has_factorTilt1LeftX) tiltOptions.factorTilt1LeftX = request->factorTilt1LeftX;
    if (request->has_factorTilt1LeftY) tiltOptions.factorTilt1LeftY = request->factorTilt1LeftY;
    if (request->has_factorTilt1RightX) tiltOptions.factorTilt1RightX = request->factorTilt1RightX;
    if (request->has_factorTilt1RightY) tiltOptions.factorTilt1RightY = request->factorTilt1RightY;
    if (request->has_factorTilt2LeftX) tiltOptions.factorTilt2LeftX = request->factorTilt2LeftX;
    if (request->has_factorTilt2LeftY) tiltOptions.factorTilt2LeftY = request->factorTilt2LeftY;
    if (request->has_factorTilt2RightX) tiltOptions.factorTilt2RightX = request->factorTilt2RightX;
    if (request->has_factorTilt2RightY) tiltOptions.factorTilt2RightY = request->factorTilt2RightY;
    if (request->has_tiltSOCDMode) tiltOptions.tiltSOCDMode = request->tiltSOCDMode;
    if (request->has_TiltInputEnabled) tiltOptions.enabled = request->TiltInputEnabled;

    FocusModeOptions& focusModeOptions = addonOptions.focusModeOptions;
    if (request->has_focusModeButtonLockMask) focusModeOptions.buttonLockMask = request->focusModeButtonLockMask;
    if (request->has_focusModeButtonLockEnabled) focusModeOptions.buttonLockEnabled = request->focusModeButtonLockEnabled;
    if (request->has_focusModeMacroLockEnabled) focusModeOptions.macroLockEnabled = request->focusModeMacroLockEnabled;
    if (request->has_FocusModeAddonEnabled) focusModeOptions.enabled = request->FocusModeAddonEnabled;

    AnalogADS1115Options& analogADS1115Options = addonOptions.analogADS1115Options;
    if (request->has_I2CAnalog1115InputEnabled) analogADS1115Options.enabled = request->I2CAnalog1115InputEnabled;
    if (request->has_lxChannel) analogADS1115Options.lxChannel = request->lxChannel;
    if (request->has_lyChannel) analogADS1115Options.lyChannel = request->lyChannel;
    if (request->has_rxChannel) analogADS1115Options.rxChannel = request->rxChannel;
    if (request->has_ryChannel) analogADS1115Options.ryChannel = request->ryChannel;
    if (request->has_channel0InnerDeadzone) analogADS1115Options.channel0InnerDeadzone = request->channel0InnerDeadzone;
    if (request->has_channel1InnerDeadzone) analogADS1115Options.channel1InnerDeadzone = request->channel1InnerDeadzone;
    if (request->has_channel2InnerDeadzone) analogADS1115Options.channel2InnerDeadzone = request->channel2InnerDeadzone;
    if (request->has_channel3InnerDeadzone) analogADS1115Options.channel3InnerDeadzone = request->channel3InnerDeadzone;
    if (request->has_channel0OuterDeadzone) analogADS1115Options.channel0OuterDeadzone = request->channel0OuterDeadzone;
    if (request->has_channel1OuterDeadzone) analogADS1115Options.channel1OuterDeadzone = request->channel1OuterDeadzone;
    if (request->has_channel2OuterDeadzone) analogADS1115Options.channel2OuterDeadzone = request->channel2OuterDeadzone;
    if (request->has_channel3OuterDeadzone) analogADS1115Options.channel3OuterDeadzone = request->channel3OuterDeadzone;
    if (request->has_leftStickDeadzoneEnable) analogADS1115Options.left_stick_deadzone_enabled = request->leftStickDeadzoneEnable;
    if (request->has_rightStickDeadzoneEnable) analogADS1115Options.right_stick_deadzone_enabled = request->rightStickDeadzoneEnable;
    if (request->has_leftStickDeadzone) analogADS1115Options.leftStickDeadzone = request->leftStickDeadzone;
    if (request->has_rightStickDeadzone) analogADS1115Options.rightStickDeadzone = request->rightStickDeadzone;

    HostLightingOptions& hostLightingOptions = addonOptions.hostLightingOptions;
    if (request->has_HostLightingAddonEnabled) hostLightingOptions.enabled = request->HostLightingAddonEnabled;
    if (request->has_hostLightingXInputMode) hostLightingOptions.xinputMode = request->hostLightingXInputMode;
    if (request->has_hostLightingAllowKeyboardMappingChanges) hostLightingOptions.allowKeyboardMappingChanges = request->hostLightingAllowKeyboardMappingChanges;

    LightingReportOptions& lightingReportOptions = addonOptions.lightingReportOptions;
    if (request->has_LightingReportAddonEnabled) lightingReportOptions.enabled = request->LightingReportAddonEnabled;
    if (request->has_lightingReportXInputMode) lightingReportOptions.xinputMode = request->lightingReportXInputMode;

    AnalogADS1219Options& analogADS1219Options = addonOptions.analogADS1219Options;
    if (request->has_I2CAnalog1219InputEnabled) analogADS1219Options.enabled = request->I2CAnalog1219InputEnabled;

    ReverseOptions& reverseOptions = addonOptions.reverseOptions;
    if (request->has_ReverseInputEnabled) reverseOptions.enabled = request->ReverseInputEnabled;
    if (request->has_reversePinLED) setAddonPin(reverseOptions.ledPin, request->reversePinLED);
    if (request->has_reverseActionUp) reverseOptions.actionUp = request->reverseActionUp;
    if (request->has_reverseActionDown) reverseOptions.actionDown = request->reverseActionDown;
    if (request->has_reverseActionLeft) reverseOptions.actionLeft = request->reverseActionLeft;
    if (request->has_reverseActionRight) reverseOptions.actionRight = request->reverseActionRight;

    ProfileSliderOptions& profileSliderOptions = addonOptions.profileSliderOptions;
    if (request->has_SliderProfileInputEnabled) profileSliderOptions.enabled = request->SliderProfileInputEnabled;
    if (request->has_sliderProfileNumPositions) profileSliderOptions.numPositions = request->sliderProfileNumPositions;
    if (request->has_sliderProfileDefaultProfile) profileSliderOptions.defaultProfile = request->sliderProfileDefaultProfile;
    if (doc.containsKey("sliderProfileAssignments")) {
        profileSliderOptions.profileAssignments_count = request->sliderProfileAssignments_count;
        for (size_t i = 0; i < profileSliderOptions.profileAssignments_count; i++) {
            profileSliderOptions.profileAssignments[i] = request->sliderProfileAssignments[i];
        }
    }

    OnBoardLedOptions& onBoardLedOptions = addonOptions.onBoardLedOptions;
    if (request->has_onBoardLedMode) onBoardLedOptions.mode = request->onBoardLedMode;
    if (request->has_BoardLedAddonEnabled) onBoardLedOptions.enabled = request->BoardLedAddonEnabled;

    TurboOptions& turboOptions = addonOptions.turboOptions;
    if (request->has_turboPinLED) setAddonPin(turboOptions.ledPin, request->turboPinLED);
    if (request->has_turboShotCount) turboOptions.shotCount = request->turboShotCount;
    if (request->has_shmupMode) turboOptions.shmupModeEnabled = request->shmupMode;
    if (request->has_shmupMixMode) turboOptions.shmupMixMode = request->shmupMixMode;
    if (request->has_shmupAlwaysOn1) turboOptions.shmupAlwaysOn1 = request->shmupAlwaysOn1;
    if (request->has_shmupAlwaysOn2) turboOptions.shmupAlwaysOn2 = request->shmupAlwaysOn2;
    if (request->has_shmupAlwaysOn3) turboOptions.shmupAlwaysOn3 = request->shmupAlwaysOn3;
    if (request->has_shmupAlwaysOn4) turboOptions.shmupAlwaysOn4 = request->shmupAlwaysOn4;
    if (request->has_pinShmupBtn1) setAddonPin(turboOptions.shmupBtn1Pin, request->pinShmupBtn1);
    if (request->has_pinShmupBtn2) setAddonPin(turboOptions.shmupBtn2Pin, request->pinShmupBtn2);
    if (request->has_pinShmupBtn3) setAddonPin(turboOptions.shmupBtn3Pin, request->pinShmupBtn3);
    if (request->has_pinShmupBtn4) setAddonPin(turboOptions.shmupBtn4Pin, request->pinShmupBtn4);
    if (request->has_shmupBtnMask1) turboOptions.shmupBtnMask1 = request->shmupBtnMask1;
    if (request->has_shmupBtnMask2) turboOptions.shmupBtnMask2 = request->shmupBtnMask2;
    if (request->has_shmupBtnMask3) turboOptions.shmupBtnMask3 = request->shmupBtnMask3;
    if (request->has_shmupBtnMask4) turboOptions.shmupBtnMask4 = request->shmupBtnMask4;
    if (request->has_pinShmupDial) setAddonPin(turboOptions.shmupDialPin, request->pinShmupDial);
    if (request->has_turboLedType) turboOptions.turboLedType = request->turboLedType;
    if (request->has_turboHoldToClear) turboOptions.holdToClear = request->turboHoldToClear;
    if (request->has_turboHoldToClearTime) turboOptions.holdToClearTime = request->turboHoldToClearTime;
    if (request->has_TurboInputEnabled) turboOptions.enabled = request->TurboInputEnabled;
    if (request->has_turboToggle1Pin) setAddonPin(turboOptions.toggleSlots[0].pin, request->turboToggle1Pin);
    if (request->has_turboToggle1ButtonMask) turboOptions.toggleSlots[0].buttonMask = request->turboToggle1ButtonMask;
    if (request->has_turboToggle2Pin) setAddonPin(turboOptions.toggleSlots[1].pin, request->turboToggle2Pin);
    if (request->has_turboToggle2ButtonMask) turboOptions.toggleSlots[1].buttonMask = request->turboToggle2ButtonMask;
    if (request->has_turboToggle3Pin) setAddonPin(turboOptions.toggleSlots[2].pin, request->turboToggle3Pin);
    if (request->has_turboToggle3ButtonMask) turboOptions.toggleSlots[2].buttonMask = request->turboToggle3ButtonMask;
    if (request->has_turboToggle4Pin) setAddonPin(turboOptions.toggleSlots[3].pin, request->turboToggle4Pin);
    if (request->has_turboToggle4ButtonMask) turboOptions.toggleSlots[3].buttonMask = request->turboToggle4ButtonMask;
    if (request->has_turboToggle5Pin) setAddonPin(turboOptions.toggleSlots[4].pin, request->turboToggle5Pin);
    if (request->has_turboToggle5ButtonMask) turboOptions.toggleSlots[4].buttonMask = request->turboToggle5ButtonMask;
    if (request->has_turboToggle6Pin) setAddonPin(turboOptions.toggleSlots[5].pin, request->turboToggle6Pin);
    if (request->has_turboToggle6ButtonMask) turboOptions.toggleSlots[5].buttonMask = request->turboToggle6ButtonMask;
    if (request->has_turboToggle7Pin) setAddonPin(turboOptions.toggleSlots[6].pin, request->turboToggle7Pin);
    if (request->has_turboToggle7ButtonMask) turboOptions.toggleSlots[6].buttonMask = request->turboToggle7ButtonMask;
    if (request->has_turboToggle8Pin) setAddonPin(turboOptions.toggleSlots[7].pin, request->turboToggle8Pin);
    if (request->has_turboToggle8ButtonMask) turboOptions.toggleSlots[7].buttonMask = request->turboToggle8ButtonMask;
    turboOptions.toggleSlots_count = TURBO_TOGGLE_SLOT_COUNT;
    // A turbo LED pin only applies in PWM mode. Clear it otherwise, or the
    // boot migration sees NONE + a valid pin and flips the type back to PWM.
    if (turboOptions.turboLedType != PLED_TYPE_PWM)
        turboOptions.ledPin = -1;

    WiiOptions& wiiOptions = addonOptions.wiiOptions;
    if (request->has_WiiExtensionAddonEnabled) wiiOptions.enabled = request->WiiExtensionAddonEnabled;

    SNESOptions& snesOptions = addonOptions.snesOptions;
    if (request->has_SNESpadAddonEnabled) snesOptions.enabled = request->SNESpadAddonEnabled;
    if (request->has_snesPadClockPin) setAddonPin(snesOptions.clockPin, request->snesPadClockPin);
    if (request->has_snesPadLatchPin) setAddonPin(snesOptions.latchPin, request->snesPadLatchPin);
    if (request->has_snesPadDataPin) setAddonPin(snesOptions.dataPin, request->snesPadDataPin);

    KeyboardHostOptions& keyboardHostOptions = addonOptions.keyboardHostOptions;
    if (request->has_KeyboardHostAddonEnabled) keyboardHostOptions.enabled = request->KeyboardHostAddonEnabled;
    if (request->has_keyboardHostMouseLeft) keyboardHostOptions.mouseLeft = request->keyboardHostMouseLeft;
    if (request->has_keyboardHostMouseMiddle) keyboardHostOptions.mouseMiddle = request->keyboardHostMouseMiddle;
    if (request->has_keyboardHostMouseRight) keyboardHostOptions.mouseRight = request->keyboardHostMouseRight;
    if (request->has_keyboardHostMouseSensitivity) keyboardHostOptions.mouseSensitivity = request->keyboardHostMouseSensitivity;
    if (request->has_keyboardHostMouseMovement) keyboardHostOptions.movementMode = request->keyboardHostMouseMovement;
    if (request->has_keyboardHostBootDelayEnabled) keyboardHostOptions.bootDelayEnabled = request->keyboardHostBootDelayEnabled;
    if (request->has_keyboardHostBootDelayMs) keyboardHostOptions.bootDelayMs = request->keyboardHostBootDelayMs;

    KeyboardMapping& keyboardHostMapping = keyboardHostOptions.mapping;
    const webapi_KeyboardHostMap& keyboardHostMap = request->keyboardHostMap;
    if (keyboardHostMap.has_Up) keyboardHostMapping.keyDpadUp = keyboardHostMap.Up;
    if (keyboardHostMap.has_Down) keyboardHostMapping.keyDpadDown = keyboardHostMap.Down;
    if (keyboardHostMap.has_Left) keyboardHostMapping.keyDpadLeft = keyboardHostMap.Left;
    if (keyboardHostMap.has_Right) keyboardHostMapping.keyDpadRight = keyboardHostMap.Right;
    if (keyboardHostMap.has_B1) keyboardHostMapping.keyButtonB1 = keyboardHostMap.B1;
    if (keyboardHostMap.has_B2) keyboardHostMapping.keyButtonB2 = keyboardHostMap.B2;
    if (keyboardHostMap.has_B3) keyboardHostMapping.keyButtonB3 = keyboardHostMap.B3;
    if (keyboardHostMap.has_B4) keyboardHostMapping.keyButtonB4 = keyboardHostMap.B4;
    if (keyboardHostMap.has_L1) keyboardHostMapping.keyButtonL1 = keyboardHostMap.L1;
    if (keyboardHostMap.has_R1) keyboardHostMapping.keyButtonR1 = keyboardHostMap.R1;
    if (keyboardHostMap.has_L2) keyboardHostMapping.keyButtonL2 = keyboardHostMap.L2;
    if (keyboardHostMap.has_R2) keyboardHostMapping.keyButtonR2 = keyboardHostMap.R2;
    if (keyboardHostMap.has_S1) keyboardHostMapping.keyButtonS1 = keyboardHostMap.S1;
    if (keyboardHostMap.has_S2) keyboardHostMapping.keyButtonS2 = keyboardHostMap.S2;
    if (keyboardHostMap.has_L3) keyboardHostMapping.keyButtonL3 = keyboardHostMap.L3;
    if (keyboardHostMap.has_R3) keyboardHostMapping.keyButtonR3 = keyboardHostMap.R3;
    if (keyboardHostMap.has_A1) keyboardHostMapping.keyButtonA1 = keyboardHostMap.A1;
    if (keyboardHostMap.has_A2) keyboardHostMapping.keyButtonA2 = keyboardHostMap.A2;
    if (keyboardHostMap.has_A3) keyboardHostMapping.keyButtonA3 = keyboardHostMap.A3;
    if (keyboardHostMap.has_A4) keyboardHostMapping.keyButtonA4 = keyboardHostMap.A4;

    GamepadUSBHostOptions& gamepadUSBHostOptions = addonOptions.gamepadUSBHostOptions;
    if (request->has_GamepadUSBHostAddonEnabled) gamepadUSBHostOptions.enabled = request->GamepadUSBHostAddonEnabled;

    AnalogADS1256Options& analogADS1256Options = addonOptions.analogADS1256Options;
    if (request->has_Analog1256Enabled) analogADS1256Options.enabled = request->Analog1256Enabled;
    if (request->has_analog1256Block) analogADS1256Options.spiBlock = request->analog1256Block;
    if (request->has_analog1256CsPin) setAddonPin(analogADS1256Options.csPin, request->analog1256CsPin);
    if (request->has_analog1256DrdyPin) setAddonPin(analogADS1256Options.drdyPin, request->analog1256DrdyPin);
    if (request->has_analog1256AnalogMax) analogADS1256Options.avdd = request->analog1256AnalogMax;
    if (request->has_analog1256EnableTriggers) analogADS1256Options.enableTriggers = request->analog1256EnableTriggers;

    RotaryOptions& rotaryOptions = addonOptions.rotaryOptions;
    if (request->has_RotaryAddonEnabled) rotaryOptions.enabled = request->RotaryAddonEnabled;
    if (request->has_encoderOneEnabled) rotaryOptions.encoderOne.enabled = request->encoderOneEnabled;
    if (request->has_encoderOnePinA) setAddonPin(rotaryOptions.encoderOne.pinA, request->encoderOnePinA);
    if (request->has_encoderOnePinB) setAddonPin(rotaryOptions.encoderOne.pinB, request->encoderOnePinB);
    if (request->has_encoderOneMode) rotaryOptions.encoderOne.mode = request->encoderOneMode;
    if (request->has_encoderOnePPR) rotaryOptions.encoderOne.pulsesPerRevolution = request->encoderOnePPR;
    if (request->has_encoderOneResetAfter) rotaryOptions.encoderOne.resetAfter = request->encoderOneResetAfter;
    if (request->has_encoderOneAllowWrapAround) rotaryOptions.encoderOne.allowWrapAround = request->encoderOneAllowWrapAround;
    if (request->has_encoderOneMultiplier) rotaryOptions.encoderOne.multiplier = request->encoderOneMultiplier;
    if (request->has_encoderTwoEnabled) rotaryOptions.encoderTwo.enabled = request->encoderTwoEnabled;
    if (request->has_encoderTwoPinA) setAddonPin(rotaryOptions.encoderTwo.pinA, request->encoderTwoPinA);
    if (request->has_encoderTwoPinB) setAddonPin(rotaryOptions.encoderTwo.pinB, request->encoderTwoPinB);
    if (request->has_encoderTwoMode) rotaryOptions.encoderTwo.mode = request->encoderTwoMode;
    if (request->has_encoderTwoPPR) rotaryOptions.encoderTwo.pulsesPerRevolution = request->encoderTwoPPR;
    if (request->has_encoderTwoResetAfter) rotaryOptions.encoderTwo.resetAfter = request->encoderTwoResetAfter;
    if (request->has_encoderTwoAllowWrapAround) rotaryOptions.encoderTwo.allowWrapAround = request->encoderTwoAllowWrapAround;
    if (request->has_encoderTwoMultiplier) rotaryOptions.encoderTwo.multiplier = request->encoderTwoMultiplier;

    PCF8575Options& pcf8575Options = addonOptions.pcf8575Options;
    if (request->has_PCF8575AddonEnabled) pcf8575Options.enabled = request->PCF8575AddonEnabled;

    ReactiveLEDOptions& reactiveLEDOptions = addonOptions.reactiveLEDOptions;
    if (request->has_ReactiveLEDAddonEnabled) reactiveLEDOptions.enabled = request->ReactiveLEDAddonEnabled;

    DRV8833RumbleOptions& drv8833RumbleOptions = addonOptions.drv8833RumbleOptions;
    if (request->has_DRV8833RumbleAddonEnabled) drv8833RumbleOptions.enabled = request->DRV8833RumbleAddonEnabled;
    if (request->has_drv8833RumbleLeftMotorPin) setAddonPin(drv8833RumbleOptions.leftMotorPin, request->drv8833RumbleLeftMotorPin);
    if (request->has_drv8833RumbleRightMotorPin) setAddonPin(drv8833RumbleOptions.rightMotorPin, request->drv8833RumbleRightMotorPin);
    if (request->has_drv8833RumbleMotorSleepPin) setAddonPin(drv8833RumbleOptions.motorSleepPin, request->drv8833RumbleMotorSleepPin);
    if (request->has_drv8833RumblePWMFrequency) drv8833RumbleOptions.pwmFrequency = request->drv8833RumblePWMFrequency;
    if (request->has_drv8833RumbleDutyMin) drv8833RumbleOptions.dutyMin = request->drv8833RumbleDutyMin;
    if (request->has_drv8833RumbleDutyMax) drv8833RumbleOptions.dutyMax = request->drv8833RumbleDutyMax;

    TG16Options& tg16Options = addonOptions.tg16Options;
    if (request->has_TG16padAddonEnabled) tg16Options.enabled = request->TG16padAddonEnabled;
    if (request->has_tg16PadOePin) setAddonPin(tg16Options.oePin, request->tg16PadOePin);
    if (request->has_tg16PadSelectPin) setAddonPin(tg16Options.selectPin, request->tg16PadSelectPin);
    if (request->has_tg16PadDataPin0) setAddonPin(tg16Options.dataPin0, request->tg16PadDataPin0);
    if (request->has_tg16PadDataPin1) setAddonPin(tg16Options.dataPin1, request->tg16PadDataPin1);
    if (request->has_tg16PadDataPin2) setAddonPin(tg16Options.dataPin2, request->tg16PadDataPin2);
    if (request->has_tg16PadDataPin3) setAddonPin(tg16Options.dataPin3, request->tg16PadDataPin3);

    HETriggerOptions& heTriggerOptions = addonOptions.heTriggerOptions;
    if (request->has_HETriggerEnabled) heTriggerOptions.enabled = request->HETriggerEnabled;
    if (request->has_muxChannels) heTriggerOptions.muxChannels = request->muxChannels;
    if (request->has_muxADCPin0) setAddonPin(heTriggerOptions.muxADCPin0, request->muxADCPin0);
    if (request->has_muxADCPin1) setAddonPin(heTriggerOptions.muxADCPin1, request->muxADCPin1);
    if (request->has_muxADCPin2) setAddonPin(heTriggerOptions.muxADCPin2, request->muxADCPin2);
    if (request->has_muxADCPin3) setAddonPin(heTriggerOptions.muxADCPin3, request->muxADCPin3);
    if (request->has_heTriggerSmoothing) heTriggerOptions.emaSmoothing = request->heTriggerSmoothing;
    if (request->has_heTriggerSmoothingFactor) heTriggerOptions.smoothingFactor = request->heTriggerSmoothingFactor;
    if (request->has_separateSelectPins) heTriggerOptions.separateSelectPins = request->separateSelectPins;
    if (!HETriggerAddon::isValidMuxChannels(heTriggerOptions.muxChannels))
        heTriggerOptions.muxChannels = HETRIGGER_MUX_CHANNELS;
    if (request->has_heTriggerSwitchTravel) heTriggerOptions.switchTravel = request->heTriggerSwitchTravel;
    heTriggerOptions.switchTravel = clampSwitchTravel(heTriggerOptions.switchTravel);
    for (pb_size_t i = 0; i < request->muxes_count; i++) {
        if (request->muxes[i].has_selectPin0) setAddonPin(heTriggerOptions.muxes[i].selectPin0, request->muxes[i].selectPin0);
        if (request->muxes[i].has_selectPin1) setAddonPin(heTriggerOptions.muxes[i].selectPin1, request->muxes[i].selectPin1);
        if (request->muxes[i].has_selectPin2) setAddonPin(heTriggerOptions.muxes[i].selectPin2, request->muxes[i].selectPin2);
        if (request->muxes[i].has_selectPin3) setAddonPin(heTriggerOptions.muxes[i].selectPin3, request->muxes[i].selectPin3);
    }
    heTriggerOptions.muxes_count = 4;

    AbsoluteAnalogOptions& absoluteAnalogOptions = addonOptions.absoluteAnalogOptions;
    if (request->has_AbsoluteAnalogAddonEnabled) absoluteAnalogOptions.enabled = request->AbsoluteAnalogAddonEnabled;
    if (request->has_absoluteAnalog1Enabled) absoluteAnalogOptions.entries[0].enabled = request->absoluteAnalog1Enabled;
    if (request->has_absoluteAnalog1Stick) absoluteAnalogOptions.entries[0].stick = request->absoluteAnalog1Stick;
    if (request->has_absoluteAnalog1X) absoluteAnalogOptions.entries[0].x = request->absoluteAnalog1X;
    if (request->has_absoluteAnalog1Y) absoluteAnalogOptions.entries[0].y = request->absoluteAnalog1Y;
    if (request->has_absoluteAnalog2Enabled) absoluteAnalogOptions.entries[1].enabled = request->absoluteAnalog2Enabled;
    if (request->has_absoluteAnalog2Stick) absoluteAnalogOptions.entries[1].stick = request->absoluteAnalog2Stick;
    if (request->has_absoluteAnalog2X) absoluteAnalogOptions.entries[1].x = request->absoluteAnalog2X;
    if (request->has_absoluteAnalog2Y) absoluteAnalogOptions.entries[1].y = request->absoluteAnalog2Y;
    if (request->has_absoluteAnalog3Enabled) absoluteAnalogOptions.entries[2].enabled = request->absoluteAnalog3Enabled;
    if (request->has_absoluteAnalog3Stick) absoluteAnalogOptions.entries[2].stick = request->absoluteAnalog3Stick;
    if (request->has_absoluteAnalog3X) absoluteAnalogOptions.entries[2].x = request->absoluteAnalog3X;
    if (request->has_absoluteAnalog3Y) absoluteAnalogOptions.entries[2].y = request->absoluteAnalog3Y;
    if (request->has_absoluteAnalog4Enabled) absoluteAnalogOptions.entries[3].enabled = request->absoluteAnalog4Enabled;
    if (request->has_absoluteAnalog4Stick) absoluteAnalogOptions.entries[3].stick = request->absoluteAnalog4Stick;
    if (request->has_absoluteAnalog4X) absoluteAnalogOptions.entries[3].x = request->absoluteAnalog4X;
    if (request->has_absoluteAnalog4Y) absoluteAnalogOptions.entries[3].y = request->absoluteAnalog4Y;
    if (request->has_absoluteAnalog5Enabled) absoluteAnalogOptions.entries[4].enabled = request->absoluteAnalog5Enabled;
    if (request->has_absoluteAnalog5Stick) absoluteAnalogOptions.entries[4].stick = request->absoluteAnalog5Stick;
    if (request->has_absoluteAnalog5X) absoluteAnalogOptions.entries[4].x = request->absoluteAnalog5X;
    if (request->has_absoluteAnalog5Y) absoluteAnalogOptions.entries[4].y = request->absoluteAnalog5Y;
    if (request->has_absoluteAnalog6Enabled) absoluteAnalogOptions.entries[5].enabled = request->absoluteAnalog6Enabled;
    if (request->has_absoluteAnalog6Stick) absoluteAnalogOptions.entries[5].stick = request->absoluteAnalog6Stick;
    if (request->has_absoluteAnalog6X) absoluteAnalogOptions.entries[5].x = request->absoluteAnalog6X;
    if (request->has_absoluteAnalog6Y) absoluteAnalogOptions.entries[5].y = request->absoluteAnalog6Y;
    if (request->has_absoluteAnalog7Enabled) absoluteAnalogOptions.entries[6].enabled = request->absoluteAnalog7Enabled;
    if (request->has_absoluteAnalog7Stick) absoluteAnalogOptions.entries[6].stick = request->absoluteAnalog7Stick;
    if (request->has_absoluteAnalog7X) absoluteAnalogOptions.entries[6].x = request->absoluteAnalog7X;
    if (request->has_absoluteAnalog7Y) absoluteAnalogOptions.entries[6].y = request->absoluteAnalog7Y;
    if (request->has_absoluteAnalog8Enabled) absoluteAnalogOptions.entries[7].enabled = request->absoluteAnalog8Enabled;
    if (request->has_absoluteAnalog8Stick) absoluteAnalogOptions.entries[7].stick = request->absoluteAnalog8Stick;
    if (request->has_absoluteAnalog8X) absoluteAnalogOptions.entries[7].x = request->absoluteAnalog8X;
    if (request->has_absoluteAnalog8Y) absoluteAnalogOptions.entries[7].y = request->absoluteAnalog8Y;
    if (request->has_absoluteAnalog9Enabled) absoluteAnalogOptions.entries[8].enabled = request->absoluteAnalog9Enabled;
    if (request->has_absoluteAnalog9Stick) absoluteAnalogOptions.entries[8].stick = request->absoluteAnalog9Stick;
    if (request->has_absoluteAnalog9X) absoluteAnalogOptions.entries[8].x = request->absoluteAnalog9X;
    if (request->has_absoluteAnalog9Y) absoluteAnalogOptions.entries[8].y = request->absoluteAnalog9Y;
    absoluteAnalogOptions.entries_count = ABSOLUTE_ANALOG_COUNT;

    markAddonGpioMappings();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

// Ignores a value that is missing or has the wrong size
template <typename T>
static void setPS4Bytes(T& target, const char* base64)
{
    std::string decoded;
    if (Base64::Decode(base64, decoded) && decoded.length() == sizeof(target.bytes)) {
        memcpy(target.bytes, decoded.data(), decoded.length());
        target.size = decoded.length();
    }
}

DataAndStatusCode setPS4Options()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_PS4Options>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    PS4Options& ps4Options = Storage::getInstance().getAddonOptions().ps4Options;
    // RSA Context
    setPS4Bytes(ps4Options.rsaN, request->N);
    setPS4Bytes(ps4Options.rsaE, request->E);
    setPS4Bytes(ps4Options.rsaP, request->P);
    setPS4Bytes(ps4Options.rsaQ, request->Q);
    // Serial & Signature
    setPS4Bytes(ps4Options.serial, request->serial);
    setPS4Bytes(ps4Options.signature, request->signature);

    // Zap deprecated fields
    if (ps4Options.rsaD.size != 0) ps4Options.rsaD.size = 0;
    if (ps4Options.rsaDP.size != 0) ps4Options.rsaDP.size = 0;
    if (ps4Options.rsaDQ.size != 0) ps4Options.rsaDQ.size = 0;
    if (ps4Options.rsaQP.size != 0) ps4Options.rsaQP.size = 0;
    if (ps4Options.rsaRN.size != 0) ps4Options.rsaRN.size = 0;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(successResponse(), HttpStatusCode::_200);
}

DataAndStatusCode setWiiControls()
{
    DynamicJsonDocument doc(LWIP_HTTPD_POST_MAX_PAYLOAD_LEN);
    if (deserializeJson(doc, http_post_payload, http_post_payload_len) || !doc.is<JsonObject>())
        return invalidRequest();

    WiiOptions& wiiOptions = Storage::getInstance().getAddonOptions().wiiOptions;

    readDoc(wiiOptions.controllers.nunchuk.buttonC, doc, "nunchuk.buttonC");
    readDoc(wiiOptions.controllers.nunchuk.buttonZ, doc, "nunchuk.buttonZ");
    readDoc(wiiOptions.controllers.nunchuk.stick.x.axisType, doc, "nunchuk.analogStick.x.axisType");
    readDoc(wiiOptions.controllers.nunchuk.stick.y.axisType, doc, "nunchuk.analogStick.y.axisType");

    readDoc(wiiOptions.controllers.classic.buttonA, doc, "classic.buttonA");
    readDoc(wiiOptions.controllers.classic.buttonB, doc, "classic.buttonB");
    readDoc(wiiOptions.controllers.classic.buttonX, doc, "classic.buttonX");
    readDoc(wiiOptions.controllers.classic.buttonY, doc, "classic.buttonY");
    readDoc(wiiOptions.controllers.classic.buttonL, doc, "classic.buttonL");
    readDoc(wiiOptions.controllers.classic.buttonZL, doc, "classic.buttonZL");
    readDoc(wiiOptions.controllers.classic.buttonR, doc, "classic.buttonR");
    readDoc(wiiOptions.controllers.classic.buttonZR, doc, "classic.buttonZR");
    readDoc(wiiOptions.controllers.classic.buttonMinus, doc, "classic.buttonMinus");
    readDoc(wiiOptions.controllers.classic.buttonPlus, doc, "classic.buttonPlus");
    readDoc(wiiOptions.controllers.classic.buttonHome, doc, "classic.buttonHome");
    readDoc(wiiOptions.controllers.classic.buttonUp, doc, "classic.buttonUp");
    readDoc(wiiOptions.controllers.classic.buttonDown, doc, "classic.buttonDown");
    readDoc(wiiOptions.controllers.classic.buttonLeft, doc, "classic.buttonLeft");
    readDoc(wiiOptions.controllers.classic.buttonRight, doc, "classic.buttonRight");
    readDoc(wiiOptions.controllers.classic.leftStick.x.axisType, doc, "classic.analogLeftStick.x.axisType");
    readDoc(wiiOptions.controllers.classic.leftStick.y.axisType, doc, "classic.analogLeftStick.y.axisType");
    readDoc(wiiOptions.controllers.classic.rightStick.x.axisType, doc, "classic.analogRightStick.x.axisType");
    readDoc(wiiOptions.controllers.classic.rightStick.y.axisType, doc, "classic.analogRightStick.y.axisType");
    readDoc(wiiOptions.controllers.classic.leftTrigger.axisType, doc, "classic.analogLeftTrigger.axisType");
    readDoc(wiiOptions.controllers.classic.rightTrigger.axisType, doc, "classic.analogRightTrigger.axisType");

    readDoc(wiiOptions.controllers.taiko.buttonKatLeft, doc, "taiko.buttonKatLeft");
    readDoc(wiiOptions.controllers.taiko.buttonKatRight, doc, "taiko.buttonKatRight");
    readDoc(wiiOptions.controllers.taiko.buttonDonLeft, doc, "taiko.buttonDonLeft");
    readDoc(wiiOptions.controllers.taiko.buttonDonRight, doc, "taiko.buttonDonRight");

    readDoc(wiiOptions.controllers.guitar.buttonRed, doc, "guitar.buttonRed");
    readDoc(wiiOptions.controllers.guitar.buttonGreen, doc, "guitar.buttonGreen");
    readDoc(wiiOptions.controllers.guitar.buttonYellow, doc, "guitar.buttonYellow");
    readDoc(wiiOptions.controllers.guitar.buttonBlue, doc, "guitar.buttonBlue");
    readDoc(wiiOptions.controllers.guitar.buttonOrange, doc, "guitar.buttonOrange");
    readDoc(wiiOptions.controllers.guitar.buttonPedal, doc, "guitar.buttonPedal");
    readDoc(wiiOptions.controllers.guitar.buttonMinus, doc, "guitar.buttonMinus");
    readDoc(wiiOptions.controllers.guitar.buttonPlus, doc, "guitar.buttonPlus");
    readDoc(wiiOptions.controllers.guitar.strumUp, doc, "guitar.buttonStrumUp");
    readDoc(wiiOptions.controllers.guitar.strumDown, doc, "guitar.buttonStrumDown");
    readDoc(wiiOptions.controllers.guitar.stick.x.axisType, doc, "guitar.analogStick.x.axisType");
    readDoc(wiiOptions.controllers.guitar.stick.y.axisType, doc, "guitar.analogStick.y.axisType");
    readDoc(wiiOptions.controllers.guitar.whammyBar.axisType, doc, "guitar.analogWhammyBar.axisType");

    readDoc(wiiOptions.controllers.drum.buttonRed, doc, "drum.buttonRed");
    readDoc(wiiOptions.controllers.drum.buttonGreen, doc, "drum.buttonGreen");
    readDoc(wiiOptions.controllers.drum.buttonYellow, doc, "drum.buttonYellow");
    readDoc(wiiOptions.controllers.drum.buttonBlue, doc, "drum.buttonBlue");
    readDoc(wiiOptions.controllers.drum.buttonOrange, doc, "drum.buttonOrange");
    readDoc(wiiOptions.controllers.drum.buttonPedal, doc, "drum.buttonPedal");
    readDoc(wiiOptions.controllers.drum.buttonMinus, doc, "drum.buttonMinus");
    readDoc(wiiOptions.controllers.drum.buttonPlus, doc, "drum.buttonPlus");
    readDoc(wiiOptions.controllers.drum.stick.x.axisType, doc, "drum.analogStick.x.axisType");
    readDoc(wiiOptions.controllers.drum.stick.y.axisType, doc, "drum.analogStick.y.axisType");

    readDoc(wiiOptions.controllers.turntable.buttonLeftRed, doc, "turntable.buttonLeftRed");
    readDoc(wiiOptions.controllers.turntable.buttonLeftGreen, doc, "turntable.buttonLeftGreen");
    readDoc(wiiOptions.controllers.turntable.buttonLeftBlue, doc, "turntable.buttonLeftBlue");
    readDoc(wiiOptions.controllers.turntable.buttonRightRed, doc, "turntable.buttonRightRed");
    readDoc(wiiOptions.controllers.turntable.buttonRightGreen, doc, "turntable.buttonRightGreen");
    readDoc(wiiOptions.controllers.turntable.buttonRightBlue, doc, "turntable.buttonRightBlue");
    readDoc(wiiOptions.controllers.turntable.buttonMinus, doc, "turntable.buttonMinus");
    readDoc(wiiOptions.controllers.turntable.buttonPlus, doc, "turntable.buttonPlus");
    readDoc(wiiOptions.controllers.turntable.buttonEuphoria, doc, "turntable.buttonEuphoria");
    readDoc(wiiOptions.controllers.turntable.stick.x.axisType, doc, "turntable.analogStick.x.axisType");
    readDoc(wiiOptions.controllers.turntable.stick.y.axisType, doc, "turntable.analogStick.y.axisType");
    readDoc(wiiOptions.controllers.turntable.leftTurntable.axisType, doc, "turntable.analogLeftTurntable.axisType");
    readDoc(wiiOptions.controllers.turntable.rightTurntable.axisType, doc, "turntable.analogRightTurntable.axisType");
    readDoc(wiiOptions.controllers.turntable.effects.axisType, doc, "turntable.analogEffects.axisType");
    readDoc(wiiOptions.controllers.turntable.fader.axisType, doc, "turntable.analogFader.axisType");

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return DataAndStatusCode(successResponse(), HttpStatusCode::_200);
}

std::string getWiiControls()
{
    const size_t capacity = JSON_OBJECT_SIZE(100);
    DynamicJsonDocument doc(capacity);
    WiiOptions& wiiOptions = Storage::getInstance().getAddonOptions().wiiOptions;

    writeDoc(doc, "nunchuk.buttonC", wiiOptions.controllers.nunchuk.buttonC);
    writeDoc(doc, "nunchuk.buttonZ", wiiOptions.controllers.nunchuk.buttonZ);
    writeDoc(doc, "nunchuk.analogStick.x.axisType", wiiOptions.controllers.nunchuk.stick.x.axisType);
    writeDoc(doc, "nunchuk.analogStick.y.axisType", wiiOptions.controllers.nunchuk.stick.y.axisType);

    writeDoc(doc, "classic.buttonA", wiiOptions.controllers.classic.buttonA);
    writeDoc(doc, "classic.buttonB", wiiOptions.controllers.classic.buttonB);
    writeDoc(doc, "classic.buttonX", wiiOptions.controllers.classic.buttonX);
    writeDoc(doc, "classic.buttonY", wiiOptions.controllers.classic.buttonY);
    writeDoc(doc, "classic.buttonL", wiiOptions.controllers.classic.buttonL);
    writeDoc(doc, "classic.buttonZL", wiiOptions.controllers.classic.buttonZL);
    writeDoc(doc, "classic.buttonR", wiiOptions.controllers.classic.buttonR);
    writeDoc(doc, "classic.buttonZR", wiiOptions.controllers.classic.buttonZR);
    writeDoc(doc, "classic.buttonMinus", wiiOptions.controllers.classic.buttonMinus);
    writeDoc(doc, "classic.buttonPlus", wiiOptions.controllers.classic.buttonPlus);
    writeDoc(doc, "classic.buttonHome", wiiOptions.controllers.classic.buttonHome);
    writeDoc(doc, "classic.buttonUp", wiiOptions.controllers.classic.buttonUp);
    writeDoc(doc, "classic.buttonDown", wiiOptions.controllers.classic.buttonDown);
    writeDoc(doc, "classic.buttonLeft", wiiOptions.controllers.classic.buttonLeft);
    writeDoc(doc, "classic.buttonRight", wiiOptions.controllers.classic.buttonRight);
    writeDoc(doc, "classic.analogLeftStick.x.axisType", wiiOptions.controllers.classic.leftStick.x.axisType);
    writeDoc(doc, "classic.analogLeftStick.y.axisType", wiiOptions.controllers.classic.leftStick.y.axisType);
    writeDoc(doc, "classic.analogRightStick.x.axisType", wiiOptions.controllers.classic.rightStick.x.axisType);
    writeDoc(doc, "classic.analogRightStick.y.axisType", wiiOptions.controllers.classic.rightStick.y.axisType);
    writeDoc(doc, "classic.analogLeftTrigger.axisType", wiiOptions.controllers.classic.leftTrigger.axisType);
    writeDoc(doc, "classic.analogRightTrigger.axisType", wiiOptions.controllers.classic.rightTrigger.axisType);

    writeDoc(doc, "taiko.buttonKatLeft", wiiOptions.controllers.taiko.buttonKatLeft);
    writeDoc(doc, "taiko.buttonKatRight", wiiOptions.controllers.taiko.buttonKatRight);
    writeDoc(doc, "taiko.buttonDonLeft", wiiOptions.controllers.taiko.buttonDonLeft);
    writeDoc(doc, "taiko.buttonDonRight", wiiOptions.controllers.taiko.buttonDonRight);

    writeDoc(doc, "guitar.buttonRed", wiiOptions.controllers.guitar.buttonRed);
    writeDoc(doc, "guitar.buttonGreen", wiiOptions.controllers.guitar.buttonGreen);
    writeDoc(doc, "guitar.buttonYellow", wiiOptions.controllers.guitar.buttonYellow);
    writeDoc(doc, "guitar.buttonBlue", wiiOptions.controllers.guitar.buttonBlue);
    writeDoc(doc, "guitar.buttonOrange", wiiOptions.controllers.guitar.buttonOrange);
    writeDoc(doc, "guitar.buttonPedal", wiiOptions.controllers.guitar.buttonPedal);
    writeDoc(doc, "guitar.buttonMinus", wiiOptions.controllers.guitar.buttonMinus);
    writeDoc(doc, "guitar.buttonPlus", wiiOptions.controllers.guitar.buttonPlus);
    writeDoc(doc, "guitar.buttonStrumUp", wiiOptions.controllers.guitar.strumUp);
    writeDoc(doc, "guitar.buttonStrumDown", wiiOptions.controllers.guitar.strumDown);
    writeDoc(doc, "guitar.analogStick.x.axisType", wiiOptions.controllers.guitar.stick.x.axisType);
    writeDoc(doc, "guitar.analogStick.y.axisType", wiiOptions.controllers.guitar.stick.y.axisType);
    writeDoc(doc, "guitar.analogWhammyBar.axisType", wiiOptions.controllers.guitar.whammyBar.axisType);

    writeDoc(doc, "drum.buttonRed", wiiOptions.controllers.drum.buttonRed);
    writeDoc(doc, "drum.buttonGreen", wiiOptions.controllers.drum.buttonGreen);
    writeDoc(doc, "drum.buttonYellow", wiiOptions.controllers.drum.buttonYellow);
    writeDoc(doc, "drum.buttonBlue", wiiOptions.controllers.drum.buttonBlue);
    writeDoc(doc, "drum.buttonOrange", wiiOptions.controllers.drum.buttonOrange);
    writeDoc(doc, "drum.buttonPedal", wiiOptions.controllers.drum.buttonPedal);
    writeDoc(doc, "drum.buttonMinus", wiiOptions.controllers.drum.buttonMinus);
    writeDoc(doc, "drum.buttonPlus", wiiOptions.controllers.drum.buttonPlus);
    writeDoc(doc, "drum.analogStick.x.axisType", wiiOptions.controllers.drum.stick.x.axisType);
    writeDoc(doc, "drum.analogStick.y.axisType", wiiOptions.controllers.drum.stick.y.axisType);

    writeDoc(doc, "turntable.buttonLeftRed", wiiOptions.controllers.turntable.buttonLeftRed);
    writeDoc(doc, "turntable.buttonLeftGreen", wiiOptions.controllers.turntable.buttonLeftGreen);
    writeDoc(doc, "turntable.buttonLeftBlue", wiiOptions.controllers.turntable.buttonLeftBlue);
    writeDoc(doc, "turntable.buttonRightRed", wiiOptions.controllers.turntable.buttonRightRed);
    writeDoc(doc, "turntable.buttonRightGreen", wiiOptions.controllers.turntable.buttonRightGreen);
    writeDoc(doc, "turntable.buttonRightBlue", wiiOptions.controllers.turntable.buttonRightBlue);
    writeDoc(doc, "turntable.buttonMinus", wiiOptions.controllers.turntable.buttonMinus);
    writeDoc(doc, "turntable.buttonPlus", wiiOptions.controllers.turntable.buttonPlus);
    writeDoc(doc, "turntable.buttonEuphoria", wiiOptions.controllers.turntable.buttonEuphoria);
    writeDoc(doc, "turntable.analogStick.x.axisType", wiiOptions.controllers.turntable.stick.x.axisType);
    writeDoc(doc, "turntable.analogStick.y.axisType", wiiOptions.controllers.turntable.stick.y.axisType);
    writeDoc(doc, "turntable.analogLeftTurntable.axisType", wiiOptions.controllers.turntable.leftTurntable.axisType);
    writeDoc(doc, "turntable.analogRightTurntable.axisType", wiiOptions.controllers.turntable.rightTurntable.axisType);
    writeDoc(doc, "turntable.analogEffects.axisType", wiiOptions.controllers.turntable.effects.axisType);
    writeDoc(doc, "turntable.analogFader.axisType", wiiOptions.controllers.turntable.fader.axisType);

    return serialize_json(doc);
}

std::string getAddonOptions()
{
    const AddonOptions& addonOptions = Storage::getInstance().getAddonOptions();
    auto response = std::make_unique<webapi_AddonsOptions>();

    const AnalogOptions& analogOptions = addonOptions.analogOptions;
    response->has_analogAdc1PinX = true; response->analogAdc1PinX = cleanPin(analogOptions.analogAdc1PinX);
    response->has_analogAdc1PinY = true; response->analogAdc1PinY = cleanPin(analogOptions.analogAdc1PinY);
    response->has_analogAdc1Mode = true; response->analogAdc1Mode = analogOptions.analogAdc1Mode;
    response->has_analogAdc1Invert = true; response->analogAdc1Invert = analogOptions.analogAdc1Invert;
    response->has_analogAdc2PinX = true; response->analogAdc2PinX = cleanPin(analogOptions.analogAdc2PinX);
    response->has_analogAdc2PinY = true; response->analogAdc2PinY = cleanPin(analogOptions.analogAdc2PinY);
    response->has_analogAdc2Mode = true; response->analogAdc2Mode = analogOptions.analogAdc2Mode;
    response->has_analogAdc2Invert = true; response->analogAdc2Invert = analogOptions.analogAdc2Invert;
    response->has_forced_circularity = true; response->forced_circularity = analogOptions.forced_circularity;
    response->has_forced_circularity2 = true; response->forced_circularity2 = analogOptions.forced_circularity2;
    response->has_inner_deadzone = true; response->inner_deadzone = analogOptions.inner_deadzone;
    response->has_inner_deadzone2 = true; response->inner_deadzone2 = analogOptions.inner_deadzone2;
    response->has_outer_deadzone = true; response->outer_deadzone = analogOptions.outer_deadzone;
    response->has_outer_deadzone2 = true; response->outer_deadzone2 = analogOptions.outer_deadzone2;
    response->has_auto_calibrate = true; response->auto_calibrate = analogOptions.auto_calibrate;
    response->has_auto_calibrate2 = true; response->auto_calibrate2 = analogOptions.auto_calibrate2;
    response->has_joystickCenterX = true; response->joystickCenterX = analogOptions.joystick_center_x;
    response->has_joystickCenterY = true; response->joystickCenterY = analogOptions.joystick_center_y;
    response->has_joystickCenterX2 = true; response->joystickCenterX2 = analogOptions.joystick_center_x2;
    response->has_joystickCenterY2 = true; response->joystickCenterY2 = analogOptions.joystick_center_y2;
    response->has_joystickMinX = true; response->joystickMinX = analogOptions.joystick_min_x;
    response->has_joystickMaxX = true; response->joystickMaxX = analogOptions.joystick_max_x;
    response->has_joystickMinY = true; response->joystickMinY = analogOptions.joystick_min_y;
    response->has_joystickMaxY = true; response->joystickMaxY = analogOptions.joystick_max_y;
    response->has_joystickMinX2 = true; response->joystickMinX2 = analogOptions.joystick_min_x2;
    response->has_joystickMaxX2 = true; response->joystickMaxX2 = analogOptions.joystick_max_x2;
    response->has_joystickMinY2 = true; response->joystickMinY2 = analogOptions.joystick_min_y2;
    response->has_joystickMaxY2 = true; response->joystickMaxY2 = analogOptions.joystick_max_y2;
    response->has_analog_smoothing = true; response->analog_smoothing = analogOptions.analog_smoothing;
    response->has_analog_smoothing2 = true; response->analog_smoothing2 = analogOptions.analog_smoothing2;
    response->has_smoothing_factor = true; response->smoothing_factor = analogOptions.smoothing_factor;
    response->has_smoothing_factor2 = true; response->smoothing_factor2 = analogOptions.smoothing_factor2;
    response->has_analog_error = true; response->analog_error = analogOptions.analog_error;
    response->has_analog_error2 = true; response->analog_error2 = analogOptions.analog_error2;
    response->has_AnalogInputEnabled = true; response->AnalogInputEnabled = analogOptions.enabled;

    const BootselButtonOptions& bootselButtonOptions = addonOptions.bootselButtonOptions;
    response->has_bootselButtonMap = true; response->bootselButtonMap = bootselButtonOptions.buttonMap;
    response->has_BootselButtonAddonEnabled = true; response->BootselButtonAddonEnabled = bootselButtonOptions.enabled;

    const BuzzerOptions& buzzerOptions = addonOptions.buzzerOptions;
    response->has_buzzerPin = true; response->buzzerPin = cleanPin(buzzerOptions.pin);
    response->has_buzzerVolume = true; response->buzzerVolume = buzzerOptions.volume;
    response->has_buzzerEnablePin = true; response->buzzerEnablePin = buzzerOptions.enablePin;
    response->has_BuzzerSpeakerAddonEnabled = true; response->BuzzerSpeakerAddonEnabled = buzzerOptions.enabled;
    response->has_songPattern = true; copyString(response->songPattern, buzzerOptions.songPattern);

    const DualDirectionalOptions& dualDirectionalOptions = addonOptions.dualDirectionalOptions;
    response->has_dualDirDpadMode = true; response->dualDirDpadMode = dualDirectionalOptions.dpadMode;
    response->has_dualDirCombineMode = true; response->dualDirCombineMode = dualDirectionalOptions.combineMode;
    response->has_dualDirFourWayMode = true; response->dualDirFourWayMode = dualDirectionalOptions.fourWayMode;
    response->has_DualDirectionalInputEnabled = true; response->DualDirectionalInputEnabled = dualDirectionalOptions.enabled;

    const TiltOptions& tiltOptions = addonOptions.tiltOptions;
    response->has_factorTilt1LeftX = true; response->factorTilt1LeftX = tiltOptions.factorTilt1LeftX;
    response->has_factorTilt1LeftY = true; response->factorTilt1LeftY = tiltOptions.factorTilt1LeftY;
    response->has_factorTilt1RightX = true; response->factorTilt1RightX = tiltOptions.factorTilt1RightX;
    response->has_factorTilt1RightY = true; response->factorTilt1RightY = tiltOptions.factorTilt1RightY;
    response->has_factorTilt2LeftX = true; response->factorTilt2LeftX = tiltOptions.factorTilt2LeftX;
    response->has_factorTilt2LeftY = true; response->factorTilt2LeftY = tiltOptions.factorTilt2LeftY;
    response->has_factorTilt2RightX = true; response->factorTilt2RightX = tiltOptions.factorTilt2RightX;
    response->has_factorTilt2RightY = true; response->factorTilt2RightY = tiltOptions.factorTilt2RightY;
    response->has_tiltSOCDMode = true; response->tiltSOCDMode = tiltOptions.tiltSOCDMode;
    response->has_TiltInputEnabled = true; response->TiltInputEnabled = tiltOptions.enabled;

    const FocusModeOptions& focusModeOptions = addonOptions.focusModeOptions;
    response->has_focusModeButtonLockMask = true; response->focusModeButtonLockMask = focusModeOptions.buttonLockMask;
    response->has_focusModeButtonLockEnabled = true; response->focusModeButtonLockEnabled = focusModeOptions.buttonLockEnabled;
    response->has_focusModeMacroLockEnabled = true; response->focusModeMacroLockEnabled = focusModeOptions.macroLockEnabled;
    response->has_FocusModeAddonEnabled = true; response->FocusModeAddonEnabled = focusModeOptions.enabled;

    const AnalogADS1115Options& analogADS1115Options = addonOptions.analogADS1115Options;
    response->has_I2CAnalog1115InputEnabled = true; response->I2CAnalog1115InputEnabled = analogADS1115Options.enabled;
    response->has_lxChannel = true; response->lxChannel = analogADS1115Options.lxChannel;
    response->has_lyChannel = true; response->lyChannel = analogADS1115Options.lyChannel;
    response->has_rxChannel = true; response->rxChannel = analogADS1115Options.rxChannel;
    response->has_ryChannel = true; response->ryChannel = analogADS1115Options.ryChannel;
    response->has_channel0InnerDeadzone = true; response->channel0InnerDeadzone = analogADS1115Options.channel0InnerDeadzone;
    response->has_channel1InnerDeadzone = true; response->channel1InnerDeadzone = analogADS1115Options.channel1InnerDeadzone;
    response->has_channel2InnerDeadzone = true; response->channel2InnerDeadzone = analogADS1115Options.channel2InnerDeadzone;
    response->has_channel3InnerDeadzone = true; response->channel3InnerDeadzone = analogADS1115Options.channel3InnerDeadzone;
    response->has_channel0OuterDeadzone = true; response->channel0OuterDeadzone = analogADS1115Options.channel0OuterDeadzone;
    response->has_channel1OuterDeadzone = true; response->channel1OuterDeadzone = analogADS1115Options.channel1OuterDeadzone;
    response->has_channel2OuterDeadzone = true; response->channel2OuterDeadzone = analogADS1115Options.channel2OuterDeadzone;
    response->has_channel3OuterDeadzone = true; response->channel3OuterDeadzone = analogADS1115Options.channel3OuterDeadzone;
    response->has_leftStickDeadzoneEnable = true; response->leftStickDeadzoneEnable = analogADS1115Options.left_stick_deadzone_enabled;
    response->has_rightStickDeadzoneEnable = true; response->rightStickDeadzoneEnable = analogADS1115Options.right_stick_deadzone_enabled;
    response->has_leftStickDeadzone = true; response->leftStickDeadzone = analogADS1115Options.leftStickDeadzone;
    response->has_rightStickDeadzone = true; response->rightStickDeadzone = analogADS1115Options.rightStickDeadzone;

    const HostLightingOptions& hostLightingOptions = addonOptions.hostLightingOptions;
    response->has_HostLightingAddonEnabled = true; response->HostLightingAddonEnabled = hostLightingOptions.enabled;
    response->has_hostLightingXInputMode = true; response->hostLightingXInputMode = hostLightingOptions.xinputMode;
    response->has_hostLightingAllowKeyboardMappingChanges = true; response->hostLightingAllowKeyboardMappingChanges = hostLightingOptions.allowKeyboardMappingChanges;

    const LightingReportOptions& lightingReportOptions = addonOptions.lightingReportOptions;
    response->has_LightingReportAddonEnabled = true; response->LightingReportAddonEnabled = lightingReportOptions.enabled;
    response->has_lightingReportXInputMode = true; response->lightingReportXInputMode = lightingReportOptions.xinputMode;

    const AnalogADS1219Options& analogADS1219Options = addonOptions.analogADS1219Options;
    response->has_I2CAnalog1219InputEnabled = true; response->I2CAnalog1219InputEnabled = analogADS1219Options.enabled;

    const ReverseOptions& reverseOptions = addonOptions.reverseOptions;
    response->has_ReverseInputEnabled = true; response->ReverseInputEnabled = reverseOptions.enabled;
    response->has_reversePinLED = true; response->reversePinLED = cleanPin(reverseOptions.ledPin);
    response->has_reverseActionUp = true; response->reverseActionUp = reverseOptions.actionUp;
    response->has_reverseActionDown = true; response->reverseActionDown = reverseOptions.actionDown;
    response->has_reverseActionLeft = true; response->reverseActionLeft = reverseOptions.actionLeft;
    response->has_reverseActionRight = true; response->reverseActionRight = reverseOptions.actionRight;

    const ProfileSliderOptions& profileSliderOptions = addonOptions.profileSliderOptions;
    response->has_SliderProfileInputEnabled = true; response->SliderProfileInputEnabled = profileSliderOptions.enabled;
    response->has_sliderProfileNumPositions = true; response->sliderProfileNumPositions = profileSliderOptions.numPositions;
    response->has_sliderProfileDefaultProfile = true; response->sliderProfileDefaultProfile = profileSliderOptions.defaultProfile;
    response->sliderProfileAssignments_count = profileSliderOptions.profileAssignments_count;
    for (size_t i = 0; i < profileSliderOptions.profileAssignments_count; i++) {
        response->sliderProfileAssignments[i] = profileSliderOptions.profileAssignments[i];
    }

    const OnBoardLedOptions& onBoardLedOptions = addonOptions.onBoardLedOptions;
    response->has_onBoardLedMode = true; response->onBoardLedMode = onBoardLedOptions.mode;
    response->has_BoardLedAddonEnabled = true; response->BoardLedAddonEnabled = onBoardLedOptions.enabled;

    const TurboOptions& turboOptions = addonOptions.turboOptions;
    response->has_turboPinLED = true; response->turboPinLED = cleanPin(turboOptions.ledPin);
    response->has_turboShotCount = true; response->turboShotCount = turboOptions.shotCount;
    response->has_shmupMode = true; response->shmupMode = turboOptions.shmupModeEnabled;
    response->has_shmupMixMode = true; response->shmupMixMode = turboOptions.shmupMixMode;
    response->has_shmupAlwaysOn1 = true; response->shmupAlwaysOn1 = turboOptions.shmupAlwaysOn1;
    response->has_shmupAlwaysOn2 = true; response->shmupAlwaysOn2 = turboOptions.shmupAlwaysOn2;
    response->has_shmupAlwaysOn3 = true; response->shmupAlwaysOn3 = turboOptions.shmupAlwaysOn3;
    response->has_shmupAlwaysOn4 = true; response->shmupAlwaysOn4 = turboOptions.shmupAlwaysOn4;
    response->has_pinShmupBtn1 = true; response->pinShmupBtn1 = cleanPin(turboOptions.shmupBtn1Pin);
    response->has_pinShmupBtn2 = true; response->pinShmupBtn2 = cleanPin(turboOptions.shmupBtn2Pin);
    response->has_pinShmupBtn3 = true; response->pinShmupBtn3 = cleanPin(turboOptions.shmupBtn3Pin);
    response->has_pinShmupBtn4 = true; response->pinShmupBtn4 = cleanPin(turboOptions.shmupBtn4Pin);
    response->has_shmupBtnMask1 = true; response->shmupBtnMask1 = turboOptions.shmupBtnMask1;
    response->has_shmupBtnMask2 = true; response->shmupBtnMask2 = turboOptions.shmupBtnMask2;
    response->has_shmupBtnMask3 = true; response->shmupBtnMask3 = turboOptions.shmupBtnMask3;
    response->has_shmupBtnMask4 = true; response->shmupBtnMask4 = turboOptions.shmupBtnMask4;
    response->has_pinShmupDial = true; response->pinShmupDial = cleanPin(turboOptions.shmupDialPin);
    response->has_turboLedType = true; response->turboLedType = turboOptions.turboLedType;
    response->has_turboHoldToClear = true; response->turboHoldToClear = turboOptions.holdToClear;
    response->has_turboHoldToClearTime = true; response->turboHoldToClearTime = turboOptions.holdToClearTime;
    response->has_TurboInputEnabled = true; response->TurboInputEnabled = turboOptions.enabled;
    response->has_turboToggle1Pin = true; response->turboToggle1Pin = cleanPin(turboOptions.toggleSlots[0].pin);
    response->has_turboToggle1ButtonMask = true; response->turboToggle1ButtonMask = turboOptions.toggleSlots[0].buttonMask;
    response->has_turboToggle2Pin = true; response->turboToggle2Pin = cleanPin(turboOptions.toggleSlots[1].pin);
    response->has_turboToggle2ButtonMask = true; response->turboToggle2ButtonMask = turboOptions.toggleSlots[1].buttonMask;
    response->has_turboToggle3Pin = true; response->turboToggle3Pin = cleanPin(turboOptions.toggleSlots[2].pin);
    response->has_turboToggle3ButtonMask = true; response->turboToggle3ButtonMask = turboOptions.toggleSlots[2].buttonMask;
    response->has_turboToggle4Pin = true; response->turboToggle4Pin = cleanPin(turboOptions.toggleSlots[3].pin);
    response->has_turboToggle4ButtonMask = true; response->turboToggle4ButtonMask = turboOptions.toggleSlots[3].buttonMask;
    response->has_turboToggle5Pin = true; response->turboToggle5Pin = cleanPin(turboOptions.toggleSlots[4].pin);
    response->has_turboToggle5ButtonMask = true; response->turboToggle5ButtonMask = turboOptions.toggleSlots[4].buttonMask;
    response->has_turboToggle6Pin = true; response->turboToggle6Pin = cleanPin(turboOptions.toggleSlots[5].pin);
    response->has_turboToggle6ButtonMask = true; response->turboToggle6ButtonMask = turboOptions.toggleSlots[5].buttonMask;
    response->has_turboToggle7Pin = true; response->turboToggle7Pin = cleanPin(turboOptions.toggleSlots[6].pin);
    response->has_turboToggle7ButtonMask = true; response->turboToggle7ButtonMask = turboOptions.toggleSlots[6].buttonMask;
    response->has_turboToggle8Pin = true; response->turboToggle8Pin = cleanPin(turboOptions.toggleSlots[7].pin);
    response->has_turboToggle8ButtonMask = true; response->turboToggle8ButtonMask = turboOptions.toggleSlots[7].buttonMask;

    const WiiOptions& wiiOptions = addonOptions.wiiOptions;
    response->has_WiiExtensionAddonEnabled = true; response->WiiExtensionAddonEnabled = wiiOptions.enabled;

    const SNESOptions& snesOptions = addonOptions.snesOptions;
    response->has_SNESpadAddonEnabled = true; response->SNESpadAddonEnabled = snesOptions.enabled;
    response->has_snesPadClockPin = true; response->snesPadClockPin = cleanPin(snesOptions.clockPin);
    response->has_snesPadLatchPin = true; response->snesPadLatchPin = cleanPin(snesOptions.latchPin);
    response->has_snesPadDataPin = true; response->snesPadDataPin = cleanPin(snesOptions.dataPin);

    const KeyboardHostOptions& keyboardHostOptions = addonOptions.keyboardHostOptions;
    response->has_KeyboardHostAddonEnabled = true; response->KeyboardHostAddonEnabled = keyboardHostOptions.enabled;
    response->has_keyboardHostMouseLeft = true; response->keyboardHostMouseLeft = keyboardHostOptions.mouseLeft;
    response->has_keyboardHostMouseMiddle = true; response->keyboardHostMouseMiddle = keyboardHostOptions.mouseMiddle;
    response->has_keyboardHostMouseRight = true; response->keyboardHostMouseRight = keyboardHostOptions.mouseRight;
    response->has_keyboardHostMouseSensitivity = true; response->keyboardHostMouseSensitivity = keyboardHostOptions.mouseSensitivity;
    response->has_keyboardHostMouseMovement = true; response->keyboardHostMouseMovement = keyboardHostOptions.movementMode;
    response->has_keyboardHostBootDelayEnabled = true; response->keyboardHostBootDelayEnabled = keyboardHostOptions.bootDelayEnabled;
    response->has_keyboardHostBootDelayMs = true; response->keyboardHostBootDelayMs = keyboardHostOptions.bootDelayMs;

    const KeyboardMapping& keyboardHostMapping = keyboardHostOptions.mapping;
    response->has_keyboardHostMap = true;
    response->keyboardHostMap.has_Up = true; response->keyboardHostMap.Up = keyboardHostMapping.keyDpadUp;
    response->keyboardHostMap.has_Down = true; response->keyboardHostMap.Down = keyboardHostMapping.keyDpadDown;
    response->keyboardHostMap.has_Left = true; response->keyboardHostMap.Left = keyboardHostMapping.keyDpadLeft;
    response->keyboardHostMap.has_Right = true; response->keyboardHostMap.Right = keyboardHostMapping.keyDpadRight;
    response->keyboardHostMap.has_B1 = true; response->keyboardHostMap.B1 = keyboardHostMapping.keyButtonB1;
    response->keyboardHostMap.has_B2 = true; response->keyboardHostMap.B2 = keyboardHostMapping.keyButtonB2;
    response->keyboardHostMap.has_B3 = true; response->keyboardHostMap.B3 = keyboardHostMapping.keyButtonB3;
    response->keyboardHostMap.has_B4 = true; response->keyboardHostMap.B4 = keyboardHostMapping.keyButtonB4;
    response->keyboardHostMap.has_L1 = true; response->keyboardHostMap.L1 = keyboardHostMapping.keyButtonL1;
    response->keyboardHostMap.has_R1 = true; response->keyboardHostMap.R1 = keyboardHostMapping.keyButtonR1;
    response->keyboardHostMap.has_L2 = true; response->keyboardHostMap.L2 = keyboardHostMapping.keyButtonL2;
    response->keyboardHostMap.has_R2 = true; response->keyboardHostMap.R2 = keyboardHostMapping.keyButtonR2;
    response->keyboardHostMap.has_S1 = true; response->keyboardHostMap.S1 = keyboardHostMapping.keyButtonS1;
    response->keyboardHostMap.has_S2 = true; response->keyboardHostMap.S2 = keyboardHostMapping.keyButtonS2;
    response->keyboardHostMap.has_L3 = true; response->keyboardHostMap.L3 = keyboardHostMapping.keyButtonL3;
    response->keyboardHostMap.has_R3 = true; response->keyboardHostMap.R3 = keyboardHostMapping.keyButtonR3;
    response->keyboardHostMap.has_A1 = true; response->keyboardHostMap.A1 = keyboardHostMapping.keyButtonA1;
    response->keyboardHostMap.has_A2 = true; response->keyboardHostMap.A2 = keyboardHostMapping.keyButtonA2;
    response->keyboardHostMap.has_A3 = true; response->keyboardHostMap.A3 = keyboardHostMapping.keyButtonA3;
    response->keyboardHostMap.has_A4 = true; response->keyboardHostMap.A4 = keyboardHostMapping.keyButtonA4;

    const GamepadUSBHostOptions& gamepadUSBHostOptions = addonOptions.gamepadUSBHostOptions;
    response->has_GamepadUSBHostAddonEnabled = true; response->GamepadUSBHostAddonEnabled = gamepadUSBHostOptions.enabled;

    const AnalogADS1256Options& analogADS1256Options = addonOptions.analogADS1256Options;
    response->has_Analog1256Enabled = true; response->Analog1256Enabled = analogADS1256Options.enabled;
    response->has_analog1256Block = true; response->analog1256Block = analogADS1256Options.spiBlock;
    response->has_analog1256CsPin = true; response->analog1256CsPin = cleanPin(analogADS1256Options.csPin);
    response->has_analog1256DrdyPin = true; response->analog1256DrdyPin = cleanPin(analogADS1256Options.drdyPin);
    response->has_analog1256AnalogMax = true; response->analog1256AnalogMax = analogADS1256Options.avdd;
    response->has_analog1256EnableTriggers = true; response->analog1256EnableTriggers = analogADS1256Options.enableTriggers;

    const RotaryOptions& rotaryOptions = addonOptions.rotaryOptions;
    response->has_RotaryAddonEnabled = true; response->RotaryAddonEnabled = rotaryOptions.enabled;
    response->has_encoderOneEnabled = true; response->encoderOneEnabled = rotaryOptions.encoderOne.enabled;
    response->has_encoderOnePinA = true; response->encoderOnePinA = cleanPin(rotaryOptions.encoderOne.pinA);
    response->has_encoderOnePinB = true; response->encoderOnePinB = cleanPin(rotaryOptions.encoderOne.pinB);
    response->has_encoderOneMode = true; response->encoderOneMode = rotaryOptions.encoderOne.mode;
    response->has_encoderOnePPR = true; response->encoderOnePPR = rotaryOptions.encoderOne.pulsesPerRevolution;
    response->has_encoderOneResetAfter = true; response->encoderOneResetAfter = rotaryOptions.encoderOne.resetAfter;
    response->has_encoderOneAllowWrapAround = true; response->encoderOneAllowWrapAround = rotaryOptions.encoderOne.allowWrapAround;
    response->has_encoderOneMultiplier = true; response->encoderOneMultiplier = rotaryOptions.encoderOne.multiplier;
    response->has_encoderTwoEnabled = true; response->encoderTwoEnabled = rotaryOptions.encoderTwo.enabled;
    response->has_encoderTwoPinA = true; response->encoderTwoPinA = cleanPin(rotaryOptions.encoderTwo.pinA);
    response->has_encoderTwoPinB = true; response->encoderTwoPinB = cleanPin(rotaryOptions.encoderTwo.pinB);
    response->has_encoderTwoMode = true; response->encoderTwoMode = rotaryOptions.encoderTwo.mode;
    response->has_encoderTwoPPR = true; response->encoderTwoPPR = rotaryOptions.encoderTwo.pulsesPerRevolution;
    response->has_encoderTwoResetAfter = true; response->encoderTwoResetAfter = rotaryOptions.encoderTwo.resetAfter;
    response->has_encoderTwoAllowWrapAround = true; response->encoderTwoAllowWrapAround = rotaryOptions.encoderTwo.allowWrapAround;
    response->has_encoderTwoMultiplier = true; response->encoderTwoMultiplier = rotaryOptions.encoderTwo.multiplier;

    const PCF8575Options& pcf8575Options = addonOptions.pcf8575Options;
    response->has_PCF8575AddonEnabled = true; response->PCF8575AddonEnabled = pcf8575Options.enabled;

    const ReactiveLEDOptions& reactiveLEDOptions = addonOptions.reactiveLEDOptions;
    response->has_ReactiveLEDAddonEnabled = true; response->ReactiveLEDAddonEnabled = reactiveLEDOptions.enabled;

    const DRV8833RumbleOptions& drv8833RumbleOptions = addonOptions.drv8833RumbleOptions;
    response->has_DRV8833RumbleAddonEnabled = true; response->DRV8833RumbleAddonEnabled = drv8833RumbleOptions.enabled;
    response->has_drv8833RumbleLeftMotorPin = true; response->drv8833RumbleLeftMotorPin = cleanPin(drv8833RumbleOptions.leftMotorPin);
    response->has_drv8833RumbleRightMotorPin = true; response->drv8833RumbleRightMotorPin = cleanPin(drv8833RumbleOptions.rightMotorPin);
    response->has_drv8833RumbleMotorSleepPin = true; response->drv8833RumbleMotorSleepPin = cleanPin(drv8833RumbleOptions.motorSleepPin);
    response->has_drv8833RumblePWMFrequency = true; response->drv8833RumblePWMFrequency = drv8833RumbleOptions.pwmFrequency;
    response->has_drv8833RumbleDutyMin = true; response->drv8833RumbleDutyMin = drv8833RumbleOptions.dutyMin;
    response->has_drv8833RumbleDutyMax = true; response->drv8833RumbleDutyMax = drv8833RumbleOptions.dutyMax;

    const TG16Options& tg16Options = addonOptions.tg16Options;
    response->has_TG16padAddonEnabled = true; response->TG16padAddonEnabled = tg16Options.enabled;
    response->has_tg16PadOePin = true; response->tg16PadOePin = cleanPin(tg16Options.oePin);
    response->has_tg16PadSelectPin = true; response->tg16PadSelectPin = cleanPin(tg16Options.selectPin);
    response->has_tg16PadDataPin0 = true; response->tg16PadDataPin0 = cleanPin(tg16Options.dataPin0);
    response->has_tg16PadDataPin1 = true; response->tg16PadDataPin1 = cleanPin(tg16Options.dataPin1);
    response->has_tg16PadDataPin2 = true; response->tg16PadDataPin2 = cleanPin(tg16Options.dataPin2);
    response->has_tg16PadDataPin3 = true; response->tg16PadDataPin3 = cleanPin(tg16Options.dataPin3);

    const HETriggerOptions& heTriggerOptions = addonOptions.heTriggerOptions;
    response->has_HETriggerEnabled = true; response->HETriggerEnabled = heTriggerOptions.enabled;
    response->has_muxChannels = true; response->muxChannels = heTriggerOptions.muxChannels;
    response->has_muxADCPin0 = true; response->muxADCPin0 = cleanPin(heTriggerOptions.muxADCPin0);
    response->has_muxADCPin1 = true; response->muxADCPin1 = cleanPin(heTriggerOptions.muxADCPin1);
    response->has_muxADCPin2 = true; response->muxADCPin2 = cleanPin(heTriggerOptions.muxADCPin2);
    response->has_muxADCPin3 = true; response->muxADCPin3 = cleanPin(heTriggerOptions.muxADCPin3);
    response->has_heTriggerSmoothing = true; response->heTriggerSmoothing = heTriggerOptions.emaSmoothing;
    response->has_heTriggerSmoothingFactor = true; response->heTriggerSmoothingFactor = heTriggerOptions.smoothingFactor;
    response->has_separateSelectPins = true; response->separateSelectPins = heTriggerOptions.separateSelectPins;
    response->has_heTriggerSwitchTravel = true; response->heTriggerSwitchTravel = heTriggerOptions.switchTravel;
    response->muxes_count = 4;
    for (int i = 0; i < 4; i++) {
        response->muxes[i].has_selectPin0 = true; response->muxes[i].selectPin0 = cleanPin(heTriggerOptions.muxes[i].selectPin0);
        response->muxes[i].has_selectPin1 = true; response->muxes[i].selectPin1 = cleanPin(heTriggerOptions.muxes[i].selectPin1);
        response->muxes[i].has_selectPin2 = true; response->muxes[i].selectPin2 = cleanPin(heTriggerOptions.muxes[i].selectPin2);
        response->muxes[i].has_selectPin3 = true; response->muxes[i].selectPin3 = cleanPin(heTriggerOptions.muxes[i].selectPin3);
    }

    const AbsoluteAnalogOptions& absoluteAnalogOptions = addonOptions.absoluteAnalogOptions;
    response->has_AbsoluteAnalogAddonEnabled = true; response->AbsoluteAnalogAddonEnabled = absoluteAnalogOptions.enabled;
    response->has_absoluteAnalog1Enabled = true; response->absoluteAnalog1Enabled = absoluteAnalogOptions.entries[0].enabled;
    response->has_absoluteAnalog1Stick = true; response->absoluteAnalog1Stick = absoluteAnalogOptions.entries[0].stick;
    response->has_absoluteAnalog1X = true; response->absoluteAnalog1X = absoluteAnalogOptions.entries[0].x;
    response->has_absoluteAnalog1Y = true; response->absoluteAnalog1Y = absoluteAnalogOptions.entries[0].y;
    response->has_absoluteAnalog2Enabled = true; response->absoluteAnalog2Enabled = absoluteAnalogOptions.entries[1].enabled;
    response->has_absoluteAnalog2Stick = true; response->absoluteAnalog2Stick = absoluteAnalogOptions.entries[1].stick;
    response->has_absoluteAnalog2X = true; response->absoluteAnalog2X = absoluteAnalogOptions.entries[1].x;
    response->has_absoluteAnalog2Y = true; response->absoluteAnalog2Y = absoluteAnalogOptions.entries[1].y;
    response->has_absoluteAnalog3Enabled = true; response->absoluteAnalog3Enabled = absoluteAnalogOptions.entries[2].enabled;
    response->has_absoluteAnalog3Stick = true; response->absoluteAnalog3Stick = absoluteAnalogOptions.entries[2].stick;
    response->has_absoluteAnalog3X = true; response->absoluteAnalog3X = absoluteAnalogOptions.entries[2].x;
    response->has_absoluteAnalog3Y = true; response->absoluteAnalog3Y = absoluteAnalogOptions.entries[2].y;
    response->has_absoluteAnalog4Enabled = true; response->absoluteAnalog4Enabled = absoluteAnalogOptions.entries[3].enabled;
    response->has_absoluteAnalog4Stick = true; response->absoluteAnalog4Stick = absoluteAnalogOptions.entries[3].stick;
    response->has_absoluteAnalog4X = true; response->absoluteAnalog4X = absoluteAnalogOptions.entries[3].x;
    response->has_absoluteAnalog4Y = true; response->absoluteAnalog4Y = absoluteAnalogOptions.entries[3].y;
    response->has_absoluteAnalog5Enabled = true; response->absoluteAnalog5Enabled = absoluteAnalogOptions.entries[4].enabled;
    response->has_absoluteAnalog5Stick = true; response->absoluteAnalog5Stick = absoluteAnalogOptions.entries[4].stick;
    response->has_absoluteAnalog5X = true; response->absoluteAnalog5X = absoluteAnalogOptions.entries[4].x;
    response->has_absoluteAnalog5Y = true; response->absoluteAnalog5Y = absoluteAnalogOptions.entries[4].y;
    response->has_absoluteAnalog6Enabled = true; response->absoluteAnalog6Enabled = absoluteAnalogOptions.entries[5].enabled;
    response->has_absoluteAnalog6Stick = true; response->absoluteAnalog6Stick = absoluteAnalogOptions.entries[5].stick;
    response->has_absoluteAnalog6X = true; response->absoluteAnalog6X = absoluteAnalogOptions.entries[5].x;
    response->has_absoluteAnalog6Y = true; response->absoluteAnalog6Y = absoluteAnalogOptions.entries[5].y;
    response->has_absoluteAnalog7Enabled = true; response->absoluteAnalog7Enabled = absoluteAnalogOptions.entries[6].enabled;
    response->has_absoluteAnalog7Stick = true; response->absoluteAnalog7Stick = absoluteAnalogOptions.entries[6].stick;
    response->has_absoluteAnalog7X = true; response->absoluteAnalog7X = absoluteAnalogOptions.entries[6].x;
    response->has_absoluteAnalog7Y = true; response->absoluteAnalog7Y = absoluteAnalogOptions.entries[6].y;
    response->has_absoluteAnalog8Enabled = true; response->absoluteAnalog8Enabled = absoluteAnalogOptions.entries[7].enabled;
    response->has_absoluteAnalog8Stick = true; response->absoluteAnalog8Stick = absoluteAnalogOptions.entries[7].stick;
    response->has_absoluteAnalog8X = true; response->absoluteAnalog8X = absoluteAnalogOptions.entries[7].x;
    response->has_absoluteAnalog8Y = true; response->absoluteAnalog8Y = absoluteAnalogOptions.entries[7].y;
    response->has_absoluteAnalog9Enabled = true; response->absoluteAnalog9Enabled = absoluteAnalogOptions.entries[8].enabled;
    response->has_absoluteAnalog9Stick = true; response->absoluteAnalog9Stick = absoluteAnalogOptions.entries[8].stick;
    response->has_absoluteAnalog9X = true; response->absoluteAnalog9X = absoluteAnalogOptions.entries[8].x;
    response->has_absoluteAnalog9Y = true; response->absoluteAnalog9Y = absoluteAnalogOptions.entries[8].y;

    return WebApi::toJSON(*response);
}

static_assert(std::extent_v<decltype(webapi_MacroAddonOptions::macroList)> == MAX_MACRO_LIMIT);
static_assert(std::extent_v<decltype(webapi_Macro::macroInputs)> == MAX_MACRO_INPUT_LIMIT);

DataAndStatusCode setMacroAddonOptions()
{
    DynamicJsonDocument doc = get_post_data();
    auto request = std::make_unique<webapi_MacroAddonOptions>();
    if (!WebApi::fromJSON(*request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    MacroOptions& macroOptions = Storage::getInstance().getAddonOptions().macroOptions;
    if (request->has_macroBoardLedEnabled) macroOptions.macroBoardLedEnabled = request->macroBoardLedEnabled;
    for (pb_size_t i = 0; i < request->macroList_count; i++) {
        const webapi_Macro& macroRequest = request->macroList[i];
        Macro& macro = macroOptions.macroList[i];
        copyString(macro.macroLabel, macroRequest.macroLabel);
        macro.macroType = macroRequest.macroType;
        macro.enabled = macroRequest.enabled;
        macro.useMacroTriggerButton = macroRequest.useMacroTriggerButton;
        macro.macroTriggerButton = macroRequest.macroTriggerButton;
        macro.exclusive = macroRequest.exclusive;
        macro.interruptible = macroRequest.interruptible;
        macro.showFrames = macroRequest.showFrames;
        for (pb_size_t j = 0; j < macroRequest.macroInputs_count; j++) {
            macro.macroInputs[j].buttonMask = macroRequest.macroInputs[j].buttonMask;
            macro.macroInputs[j].duration = macroRequest.macroInputs[j].duration;
            macro.macroInputs[j].waitDuration = macroRequest.macroInputs[j].waitDuration;
        }
        macro.macroInputs_count = macroRequest.macroInputs_count;
    }
    macroOptions.macroList_count = MAX_MACRO_LIMIT;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

std::string getMacroAddonOptions()
{
    const MacroOptions& macroOptions = Storage::getInstance().getAddonOptions().macroOptions;
    auto response = std::make_unique<webapi_MacroAddonOptions>();
    response->has_macroBoardLedEnabled = true; response->macroBoardLedEnabled = macroOptions.macroBoardLedEnabled;
    for (int i = 0; i < MAX_MACRO_LIMIT; i++) {
        webapi_Macro& macroResponse = response->macroList[i];
        const Macro& macro = macroOptions.macroList[i];
        macroResponse.has_macroLabel = true; copyString(macroResponse.macroLabel, macro.macroLabel);
        macroResponse.has_macroType = true; macroResponse.macroType = macro.macroType;
        macroResponse.has_enabled = true; macroResponse.enabled = macro.enabled;
        macroResponse.has_useMacroTriggerButton = true; macroResponse.useMacroTriggerButton = macro.useMacroTriggerButton;
        macroResponse.has_macroTriggerButton = true; macroResponse.macroTriggerButton = macro.macroTriggerButton;
        macroResponse.has_exclusive = true; macroResponse.exclusive = macro.exclusive;
        macroResponse.has_interruptible = true; macroResponse.interruptible = macro.interruptible;
        macroResponse.has_showFrames = true; macroResponse.showFrames = macro.showFrames;
        for (pb_size_t j = 0; j < macro.macroInputs_count; j++) {
            macroResponse.macroInputs[j].has_buttonMask = true; macroResponse.macroInputs[j].buttonMask = macro.macroInputs[j].buttonMask;
            macroResponse.macroInputs[j].has_duration = true; macroResponse.macroInputs[j].duration = macro.macroInputs[j].duration;
            macroResponse.macroInputs[j].has_waitDuration = true; macroResponse.macroInputs[j].waitDuration = macro.macroInputs[j].waitDuration;
        }
        macroResponse.macroInputs_count = macro.macroInputs_count;
    }
    response->macroList_count = MAX_MACRO_LIMIT;
    return WebApi::toJSON(*response);
}

std::string getFirmwareVersion()
{
    auto response = std::make_unique<webapi_FirmwareVersion>();
    response->has_version = true; copyString(response->version, GP2040VERSION);
    response->has_boardArchitecture = true; copyString(response->boardArchitecture, GP2040PLATFORM);
    response->has_boardBuild = true; copyString(response->boardBuild, GP2040BUILD);
    response->has_boardBuildType = true; copyString(response->boardBuildType, GP2040CONFIG);
    response->has_boardConfigLabel = true; copyString(response->boardConfigLabel, BOARD_CONFIG_LABEL);
    response->has_boardConfigFileName = true; copyString(response->boardConfigFileName, BOARD_CONFIG_FILE_NAME);
    response->has_boardConfig = true; copyString(response->boardConfig, GP2040_BOARDCONFIG);
    return WebApi::toJSON(*response);
}

std::string getMemoryReport()
{
    webapi_MemoryReport response = webapi_MemoryReport_init_zero;
    response.has_totalFlash = true; response.totalFlash = System::getTotalFlash();
    response.has_usedFlash = true; response.usedFlash = System::getUsedFlash();
    response.has_physicalFlash = true; response.physicalFlash = Storage::getInstance().GetFlashSize();
    response.has_staticAllocs = true; response.staticAllocs = System::getStaticAllocs();
    response.has_totalHeap = true; response.totalHeap = System::getTotalHeap();
    response.has_usedHeap = true; response.usedHeap = System::getUsedHeap();

    return WebApi::toJSON(response);
}

static bool _abortGetHeldPins = false;

std::string getHeldPins()
{
    _abortGetHeldPins = false;

    // Initialize unassigned pins for reading
    GpioMappings& gpioMappings = Storage::getInstance().getGpioMappings();
    std::vector<uint> uninitPins;
    for (uint32_t pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
        if (gpioMappings.pins[pin].action == GpioAction::NONE &&
            gpio_get_function(pin) == GPIO_FUNC_NULL) {
            uninitPins.push_back(pin);
            gpio_init(pin);
            gpio_set_dir(pin, GPIO_IN);
            gpio_pull_up(pin);
        }
    }

    std::set<uint> heldPinsSet;
    uint32_t startTime = getMillis();
    uint64_t oldState = Storage::getInstance().getPressedGpios() & ((uint64_t{1} << NUM_BANK0_GPIOS) - 1);
    uint32_t debounceTime = 0;
    bool isAnyPinHeld = false;

    // Monitor pins for 5 seconds
    while (!_abortGetHeldPins && (getMillis() - startTime) < 5000) {
        uint64_t newState = Storage::getInstance().getPressedGpios() & ((uint64_t{1} << NUM_BANK0_GPIOS) - 1);

        uint64_t changedPins = newState & ~oldState;
        if (isAnyPinHeld && changedPins == 0) break; // Pins released
        if (changedPins == 0) debounceTime = 0;
        uint32_t currentTime = getMillis();

        for (uint32_t pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
            if ((changedPins & (uint64_t{1} << pin)) &&
                gpio_get_function(pin) == GPIO_FUNC_SIO &&
                !gpio_is_dir_out(pin)) {

                if (debounceTime == 0) debounceTime = currentTime;
                if ((currentTime - debounceTime) > 5) { // 5ms debounce
                    heldPinsSet.insert(pin);
                    isAnyPinHeld = true;
                }
            }
        }
    }

    for (uint32_t pin : uninitPins) gpio_deinit(pin);

    if (_abortGetHeldPins) {
        _abortGetHeldPins = false;
        return {};
    }

    webapi_HeldPins response = webapi_HeldPins_init_zero;
    for (uint32_t pin : heldPinsSet) response.heldPins[response.heldPins_count++] = pin;

    return WebApi::toJSON(response);
}

std::string abortGetHeldPins()
{
    _abortGetHeldPins = true;
    return {};
}

DataAndStatusCode getConfig()
{
    // Without a copy of the config, there is no memory for it. The seed is not sent.
    Config& config = Storage::getInstance().getConfig();
    const auto switchIdentitySeed = config.switchIdentitySeed;
    config.switchIdentitySeed.size = 0;

    // Leaves room for the HTTP header
    const size_t size = ConfigUtils::measureJSON(config) + 512;
    const bool hasMemory = System::getUsedHeap() + size + 4096 <= System::getTotalHeap();
    std::string json = hasMemory ? ConfigUtils::toJSON(config, size) : errorResponse("not enough memory");

    config.switchIdentitySeed = switchIdentitySeed;
    return DataAndStatusCode(std::move(json), hasMemory ? HttpStatusCode::_200 : HttpStatusCode::_500);
}

DataAndStatusCode setConfig()
{
    // Store config struct on the heap to avoid stack overflow
    std::unique_ptr<Config> config(new Config);
    *config.get() = Config Config_init_default;
    if (ConfigUtils::fromJSON(*config.get(), http_post_payload, http_post_payload_len))
    {
        const Config& currentConfig = Storage::getInstance().getConfig();
        config->has_switchIdentitySeed = currentConfig.has_switchIdentitySeed;
        config->switchIdentitySeed = currentConfig.switchIdentitySeed;
        Storage::getInstance().getConfig() = *config.get();
        config.reset();
        if (Storage::getInstance().save(true))
        {
            DataAndStatusCode response = getConfig();
            return response.statusCode == HttpStatusCode::_200 ? std::move(response) : DataAndStatusCode(successResponse(), HttpStatusCode::_200);
        }
        else
        {
            return DataAndStatusCode("{ \"error\": \"internal error while saving config\" }", HttpStatusCode::_500);
        }
    }
    else
    {
        return invalidRequest();
    }
}

// This should be a storage feature
std::string resetSettings()
{
    Storage::getInstance().ResetSettings();
    return successResponse();
}

#if !defined(NDEBUG)
std::string echo()
{
    DynamicJsonDocument doc = get_post_data();
    return serialize_json(doc);
}
#endif

DataAndStatusCode reboot() {
    DynamicJsonDocument doc = get_post_data();
    webapi_RebootRequest request = webapi_RebootRequest_init_zero;
    if (!WebApi::fromJSON(request, doc.as<JsonObjectConst>()))
        return invalidRequest();

    System::BootMode systemBootMode = System::BootMode::DEFAULT;
    rebootModeToBootMode(request.bootMode, systemBootMode);
    EventManager::getInstance().triggerEvent(new GPRestartEvent((System::BootMode)systemBootMode));
    doc["success"] = true;
    return DataAndStatusCode(serialize_json(doc), HttpStatusCode::_200);
}

static std::string getJoystickCalibrationSample(Pin_t pinX, Pin_t pinY) {
    webapi_JoystickCenter response = webapi_JoystickCenter_init_zero;
    const bool validX = AnalogInput::isAdcPin(pinX);
    const bool validY = AnalogInput::isAdcPin(pinY);
    if (!Storage::getInstance().getAddonOptions().analogOptions.enabled) {
        response.has_success = true; response.success = false;
        response.has_error = true; copyString(response.error, "analog is not enabled");
    } else if ((!validX && pinX != -1) || (!validY && pinY != -1) || (!validX && !validY)) {
        response.has_success = true; response.success = false;
        response.has_error = true; copyString(response.error, "select valid ADC pins");
    } else {
        adc_init();
        response.has_success = true; response.success = true;
        response.has_pinX = true; response.pinX = pinX;
        response.has_pinY = true; response.pinY = pinY;
        response.has_x = true; response.x = AnalogInput::readCalibrationSample(pinX);
        response.has_y = true; response.y = AnalogInput::readCalibrationSample(pinY);
    }
    return WebApi::toJSON(response);
}

std::string getJoystickCenter() {
    const AnalogOptions& options = Storage::getInstance().getAddonOptions().analogOptions;
    return getJoystickCalibrationSample(options.analogAdc1PinX, options.analogAdc1PinY);
}

std::string getJoystickCenter2() {
    const AnalogOptions& options = Storage::getInstance().getAddonOptions().analogOptions;
    return getJoystickCalibrationSample(options.analogAdc2PinX, options.analogAdc2PinY);
}

std::string getBoardDefinition() {
    const GpioMappings& gpioMappings = Storage::getInstance().getGpioMappings();
    auto response = std::make_unique<webapi_BoardDefinition>();

    response->has_pico = true;
    webapi_BoardPinInfo& picoPins = response->pico;
    picoPins.has_minPin = true; picoPins.minPin = 0;
    picoPins.has_maxPin = true; picoPins.maxPin = NUM_BANK0_GPIOS - 1;
    static_assert(std::extent_v<decltype(webapi_BoardPinInfo::analogPins)> >= NUM_ADC_CHANNELS - 1);
    for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
        if (AnalogInput::isAdcPin(pin)) picoPins.analogPins[picoPins.analogPins_count++] = pin;
        picoPins.availablePins[picoPins.availablePins_count++] = pin;
    }
    picoPins.has_usedPins = true;
    picoPins.usedPins.has_pin00 = true; picoPins.usedPins.pin00 = gpioMappings.pins[0].action;
    picoPins.usedPins.has_pin01 = true; picoPins.usedPins.pin01 = gpioMappings.pins[1].action;
    picoPins.usedPins.has_pin02 = true; picoPins.usedPins.pin02 = gpioMappings.pins[2].action;
    picoPins.usedPins.has_pin03 = true; picoPins.usedPins.pin03 = gpioMappings.pins[3].action;
    picoPins.usedPins.has_pin04 = true; picoPins.usedPins.pin04 = gpioMappings.pins[4].action;
    picoPins.usedPins.has_pin05 = true; picoPins.usedPins.pin05 = gpioMappings.pins[5].action;
    picoPins.usedPins.has_pin06 = true; picoPins.usedPins.pin06 = gpioMappings.pins[6].action;
    picoPins.usedPins.has_pin07 = true; picoPins.usedPins.pin07 = gpioMappings.pins[7].action;
    picoPins.usedPins.has_pin08 = true; picoPins.usedPins.pin08 = gpioMappings.pins[8].action;
    picoPins.usedPins.has_pin09 = true; picoPins.usedPins.pin09 = gpioMappings.pins[9].action;
    picoPins.usedPins.has_pin10 = true; picoPins.usedPins.pin10 = gpioMappings.pins[10].action;
    picoPins.usedPins.has_pin11 = true; picoPins.usedPins.pin11 = gpioMappings.pins[11].action;
    picoPins.usedPins.has_pin12 = true; picoPins.usedPins.pin12 = gpioMappings.pins[12].action;
    picoPins.usedPins.has_pin13 = true; picoPins.usedPins.pin13 = gpioMappings.pins[13].action;
    picoPins.usedPins.has_pin14 = true; picoPins.usedPins.pin14 = gpioMappings.pins[14].action;
    picoPins.usedPins.has_pin15 = true; picoPins.usedPins.pin15 = gpioMappings.pins[15].action;
    picoPins.usedPins.has_pin16 = true; picoPins.usedPins.pin16 = gpioMappings.pins[16].action;
    picoPins.usedPins.has_pin17 = true; picoPins.usedPins.pin17 = gpioMappings.pins[17].action;
    picoPins.usedPins.has_pin18 = true; picoPins.usedPins.pin18 = gpioMappings.pins[18].action;
    picoPins.usedPins.has_pin19 = true; picoPins.usedPins.pin19 = gpioMappings.pins[19].action;
    picoPins.usedPins.has_pin20 = true; picoPins.usedPins.pin20 = gpioMappings.pins[20].action;
    picoPins.usedPins.has_pin21 = true; picoPins.usedPins.pin21 = gpioMappings.pins[21].action;
    picoPins.usedPins.has_pin22 = true; picoPins.usedPins.pin22 = gpioMappings.pins[22].action;
    picoPins.usedPins.has_pin23 = true; picoPins.usedPins.pin23 = gpioMappings.pins[23].action;
    picoPins.usedPins.has_pin24 = true; picoPins.usedPins.pin24 = gpioMappings.pins[24].action;
    picoPins.usedPins.has_pin25 = true; picoPins.usedPins.pin25 = gpioMappings.pins[25].action;
    picoPins.usedPins.has_pin26 = true; picoPins.usedPins.pin26 = gpioMappings.pins[26].action;
    picoPins.usedPins.has_pin27 = true; picoPins.usedPins.pin27 = gpioMappings.pins[27].action;
    picoPins.usedPins.has_pin28 = true; picoPins.usedPins.pin28 = gpioMappings.pins[28].action;
    picoPins.usedPins.has_pin29 = true; picoPins.usedPins.pin29 = gpioMappings.pins[29].action;
#if NUM_BANK0_GPIOS > 32
    picoPins.usedPins.has_pin30 = true; picoPins.usedPins.pin30 = gpioMappings.pins[30].action;
    picoPins.usedPins.has_pin31 = true; picoPins.usedPins.pin31 = gpioMappings.pins[31].action;
    picoPins.usedPins.has_pin32 = true; picoPins.usedPins.pin32 = gpioMappings.pins[32].action;
    picoPins.usedPins.has_pin33 = true; picoPins.usedPins.pin33 = gpioMappings.pins[33].action;
    picoPins.usedPins.has_pin34 = true; picoPins.usedPins.pin34 = gpioMappings.pins[34].action;
    picoPins.usedPins.has_pin35 = true; picoPins.usedPins.pin35 = gpioMappings.pins[35].action;
    picoPins.usedPins.has_pin36 = true; picoPins.usedPins.pin36 = gpioMappings.pins[36].action;
    picoPins.usedPins.has_pin37 = true; picoPins.usedPins.pin37 = gpioMappings.pins[37].action;
    picoPins.usedPins.has_pin38 = true; picoPins.usedPins.pin38 = gpioMappings.pins[38].action;
    picoPins.usedPins.has_pin39 = true; picoPins.usedPins.pin39 = gpioMappings.pins[39].action;
    picoPins.usedPins.has_pin40 = true; picoPins.usedPins.pin40 = gpioMappings.pins[40].action;
    picoPins.usedPins.has_pin41 = true; picoPins.usedPins.pin41 = gpioMappings.pins[41].action;
    picoPins.usedPins.has_pin42 = true; picoPins.usedPins.pin42 = gpioMappings.pins[42].action;
    picoPins.usedPins.has_pin43 = true; picoPins.usedPins.pin43 = gpioMappings.pins[43].action;
    picoPins.usedPins.has_pin44 = true; picoPins.usedPins.pin44 = gpioMappings.pins[44].action;
    picoPins.usedPins.has_pin45 = true; picoPins.usedPins.pin45 = gpioMappings.pins[45].action;
    picoPins.usedPins.has_pin46 = true; picoPins.usedPins.pin46 = gpioMappings.pins[46].action;
    picoPins.usedPins.has_pin47 = true; picoPins.usedPins.pin47 = gpioMappings.pins[47].action;
#endif

    return WebApi::toJSON(*response);
}

typedef std::string (*HandlerFuncPtr)();
static const std::pair<const char*, HandlerFuncPtr> handlerFuncs[] =
{
    { "/api/clearAnimationButtonTestMode", clearAnimationButtonTestMode },
    { "/api/getAnimationProtoOptions", getAnimationProtoOptions },
    { "/api/getLightsDataOptions", getLightsDataOptions },
    { "/api/getLightsPresets/0", getLightsPresets0 },
    { "/api/getLightsPresets/1", getLightsPresets1 },
    { "/api/getLightsPresets/2", getLightsPresets2 },
    { "/api/getLightsPresets/3", getLightsPresets3 },
    { "/api/getLightsPresets/4", getLightsPresets4 },
    { "/api/getLightsPresets/5", getLightsPresets5 },
    { "/api/getLightsPresets/6", getLightsPresets6 },
    { "/api/getLightsPresets/7", getLightsPresets7 },
    { "/api/getLightsDataPresets", getLightsDataPresets },
    { "/api/setPeripheralOptions", setPeripheralOptions },
    { "/api/getPeripheralOptions", getPeripheralOptions },
    { "/api/getI2CPeripheralMap", getI2CPeripheralMap },
    { "/api/getExpansionPins", getExpansionPins },
    { "/api/getHETriggerCalibrations", getHETriggerCalibrations },
    { "/api/getHETriggerVoltages", getHETriggerVoltages },
    { "/api/getReactiveLEDs", getReactiveLEDs },
    { "/api/getDisplayOptions", getDisplayOptions },
    { "/api/getGamepadOptions", getGamepadOptions },
    { "/api/getButtonLayoutDefs", getButtonLayoutDefs },
    { "/api/getButtonLayouts", getButtonLayouts },
    { "/api/getLedOptions", getLedOptions },
    { "/api/getPinMappings", getPinMappings },
    { "/api/getProfileOptions", getProfileOptions },
    { "/api/getKeyMappings", getKeyMappings },
    { "/api/getProfileKeyMappings", getProfileKeyMappings },
    { "/api/getAddonsOptions", getAddonOptions },
    { "/api/getWiiControls", getWiiControls },
    { "/api/getMacroAddonOptions", getMacroAddonOptions },
    { "/api/resetSettings", resetSettings },
    { "/api/getSplashImage", getSplashImage },
    { "/api/getFirmwareVersion", getFirmwareVersion },
    { "/api/getMemoryReport", getMemoryReport },
    { "/api/getHeldPins", getHeldPins },
    { "/api/abortGetHeldPins", abortGetHeldPins },
    { "/api/getUsedPins", getUsedPins },
    { "/api/getJoystickCenter", getJoystickCenter },
    { "/api/getJoystickCenter2", getJoystickCenter2 },
    { "/api/getBoardDefinition", getBoardDefinition },
    { "/api/getBootModeOptions", getBootModeOptions },
#if !defined(NDEBUG)
    { "/api/echo", echo },
#endif
};

typedef DataAndStatusCode (*HandlerFuncStatusCodePtr)();
static const std::pair<const char*, HandlerFuncStatusCodePtr> handlerFuncsWithStatusCode[] =
{
    { "/api/getConfig", getConfig },
    { "/api/setConfig", setConfig },
    { "/api/setLedOptions", setLedOptions },
    { "/api/setWiiControls", setWiiControls },
    { "/api/setBootModeOptions", setBootModeOptions },
    { "/api/setHETriggerCalibrations", setHETriggerCalibrations },
    { "/api/setReactiveLEDs", setReactiveLEDs },
    { "/api/setExpansionPins", setExpansionPins },
    { "/api/setProfileKeyMappings", setProfileKeyMappings },
    { "/api/setKeyMappings", setKeyMappings },
    { "/api/setDisplayOptions", setDisplayOptions },
    { "/api/setPreviewDisplayOptions", setPreviewDisplayOptions },
    { "/api/setGamepadOptions", setGamepadOptions },
    { "/api/setAnimationButtonTestMode", setAnimationButtonTestMode },
    { "/api/setAnimationButtonTestState", setAnimationButtonTestState },
    { "/api/setAnimationButtonTestLights", setAnimationButtonTestLights },
    { "/api/setAnimationProtoOptions", setAnimationProtoOptions },
    { "/api/setLightsDataOptions", setLightsDataOptions },
    { "/api/setLightsToDefault", setLightsToDefault },
    { "/api/setPinMappings", setPinMappings },
    { "/api/setProfileOptions", setProfileOptions },
    { "/api/getHETriggerVoltage", getHETriggerVoltage },
    { "/api/setHETriggerOptions", setHETriggerOptions },
    { "/api/setAddonsOptions", setAddonOptions },
    { "/api/setMacroAddonOptions", setMacroAddonOptions },
    { "/api/setPS4Options", setPS4Options },
    { "/api/setSplashImage", setSplashImage },
    { "/api/reboot", reboot },
};

int fs_open_custom(struct fs_file *file, const char *name)
{
    // Excluded paths are real static files (css/images/js) — don't intercept them
    for (const char* excludePath : excludePaths)
        if (strcmp(excludePath, name) == 0)
            return 0;

    for (const auto& handlerFunc : handlerFuncs)
    {
        if (strcmp(handlerFunc.first, name) == 0)
        {
            return set_file_data(file, handlerFunc.second());
        }
    }

    for (const auto& handlerFunc : handlerFuncsWithStatusCode)
    {
        if (strcmp(handlerFunc.first, name) == 0)
        {
            return set_file_data(file, handlerFunc.second());
        }
    }

    for (const char* spaPath : spaPaths)
    {
        if (strcmp(spaPath, name) == 0)
        {
            file->data = (const char *)file__index_html[0].data;
            file->len = file__index_html[0].len;
            // index is the read cursor; it must start at 0 (was len, which
            // advertised zero bytes left and served an empty body)
            file->index = 0;
            file->http_header_included = file__index_html[0].http_header_included;
            file->pextension = NULL;
            file->is_custom_file = 0;
            return 1;
        }
    }

    return 0;
}

void fs_close_custom(struct fs_file *file)
{
    if (file && file->is_custom_file && file->pextension)
    {
        delete static_cast<std::string*>(file->pextension);
        file->pextension = NULL;
    }
}
