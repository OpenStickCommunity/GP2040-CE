#include "config.pb.h"
#include "base64.h"
#include "addons/amiibo.h"
#include "addons/nfcreader.h"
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

#define PATH_CGI_ACTION "/cgi/action"

#define LWIP_HTTPD_POST_MAX_PAYLOAD_LEN (1024 * 16)

#define MAX_MAPPED_INPUT_MODES 8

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
    var = doc[key];
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K0, typename K1>
static void __attribute__((noinline)) readDoc(T& var, const DynamicJsonDocument& doc, const K0& key0, const K1& key1)
{
    var = doc[key0][key1];
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K0, typename K1, typename K2>
static void __attribute__((noinline)) readDoc(T& var, const DynamicJsonDocument& doc, const K0& key0, const K1& key1, const K2& key2)
{
    var = doc[key0][key1][key2];
}

// Don't inline this function, we do not want to consume stack space in the calling function
static bool __attribute__((noinline)) hasValue(const DynamicJsonDocument& doc, const char* key0, const char* key1)
{
    return doc[key0][key1] != nullptr;
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T>
static void __attribute__((noinline)) docToValue(T& value, const DynamicJsonDocument& doc, const char* key)
{
    if (doc[key] != nullptr)
    {
        value = doc[key];
    }
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T>
static void __attribute__((noinline)) docToValue(T& value, const DynamicJsonDocument& doc, const char* key0, const char* key1)
{
    if (doc[key0][key1] != nullptr)
    {
        value = doc[key0][key1];
    }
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

static const struct {
    const char* enabled;
    const char* upDown;
    const char* leftRight;
    const char* name;
} ADVANCED_SOCD_KEYS[ADVANCED_SOCD_SLOT_COUNT] = {
    { "advancedSOCD1Enabled", "advancedSOCD1UpDown", "advancedSOCD1LeftRight", "advancedSOCD1Name" },
    { "advancedSOCD2Enabled", "advancedSOCD2UpDown", "advancedSOCD2LeftRight", "advancedSOCD2Name" },
    { "advancedSOCD3Enabled", "advancedSOCD3UpDown", "advancedSOCD3LeftRight", "advancedSOCD3Name" },
    { "advancedSOCD4Enabled", "advancedSOCD4UpDown", "advancedSOCD4LeftRight", "advancedSOCD4Name" },
};

static const struct {
    const char* pin;
    const char* buttonMask;
} TURBO_TOGGLE_KEYS[TURBO_TOGGLE_SLOT_COUNT] = {
    { "turboToggle1Pin", "turboToggle1ButtonMask" },
    { "turboToggle2Pin", "turboToggle2ButtonMask" },
    { "turboToggle3Pin", "turboToggle3ButtonMask" },
    { "turboToggle4Pin", "turboToggle4ButtonMask" },
    { "turboToggle5Pin", "turboToggle5ButtonMask" },
    { "turboToggle6Pin", "turboToggle6ButtonMask" },
    { "turboToggle7Pin", "turboToggle7ButtonMask" },
    { "turboToggle8Pin", "turboToggle8ButtonMask" },
};

// ArduinoJson stores const char* keys by pointer, so these must be literals, not a stack buffer.
static const struct {
    const char* enabled;
    const char* stick;
    const char* x;
    const char* y;
} ABSOLUTE_ANALOG_KEYS[ABSOLUTE_ANALOG_COUNT] = {
    { "absoluteAnalog1Enabled", "absoluteAnalog1Stick", "absoluteAnalog1X", "absoluteAnalog1Y" },
    { "absoluteAnalog2Enabled", "absoluteAnalog2Stick", "absoluteAnalog2X", "absoluteAnalog2Y" },
    { "absoluteAnalog3Enabled", "absoluteAnalog3Stick", "absoluteAnalog3X", "absoluteAnalog3Y" },
    { "absoluteAnalog4Enabled", "absoluteAnalog4Stick", "absoluteAnalog4X", "absoluteAnalog4Y" },
    { "absoluteAnalog5Enabled", "absoluteAnalog5Stick", "absoluteAnalog5X", "absoluteAnalog5Y" },
    { "absoluteAnalog6Enabled", "absoluteAnalog6Stick", "absoluteAnalog6X", "absoluteAnalog6Y" },
    { "absoluteAnalog7Enabled", "absoluteAnalog7Stick", "absoluteAnalog7X", "absoluteAnalog7Y" },
    { "absoluteAnalog8Enabled", "absoluteAnalog8Stick", "absoluteAnalog8X", "absoluteAnalog8Y" },
    { "absoluteAnalog9Enabled", "absoluteAnalog9Stick", "absoluteAnalog9X", "absoluteAnalog9Y" },
};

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

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) docToPin(Pin_t& pin, const DynamicJsonDocument& doc, const char* key)
{
    Pin_t oldPin = pin;
    if (doc.containsKey(key))
    {
        pin = doc[key];
        cleanAddonGpioMappings(pin, oldPin);
    }
}

// Don't inline this function, we do not want to consume stack space in the calling function
static void __attribute__((noinline)) docToPin(Pin_t& pin, const DynamicJsonDocument& doc, const char* key0, const char* key1)
{
    Pin_t oldPin = pin;
    if (doc.containsKey(key0) && doc[key0].containsKey(key1))
    {
        pin = doc[key0][key1];
        cleanAddonGpioMappings(pin, oldPin);
    }
}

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

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K0, typename K1, typename K2, typename K3>
static void __attribute__((noinline)) writeDoc(DynamicJsonDocument& doc, const K0& key0, const K1& key1, const K2& key2, const K3& key3, const T& var)
{
    doc[key0][key1][key2][key3] = var;
}

// Don't inline this function, we do not want to consume stack space in the calling function
template <typename T, typename K0, typename K1, typename K2, typename K3, typename K4>
static void __attribute__((noinline)) writeDoc(DynamicJsonDocument& doc, const K0& key0, const K1& key1, const K2& key2, const K3& key3, const K4& key4, const T& var)
{
    doc[key0][key1][key2][key3][key4] = var;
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

// **** WEB SERVER Overrides and Special Functionality ****
int set_file_data(fs_file* file, const DataAndStatusCode& dataAndStatusCode)
{
    std::string* returnData = new std::string();

    const char* statusCodeStr = "";
    switch (dataAndStatusCode.statusCode)
    {
        case HttpStatusCode::_200: statusCodeStr = "200 OK"; break;
        case HttpStatusCode::_400: statusCodeStr = "400 Bad Request"; break;
        case HttpStatusCode::_404: statusCodeStr = "404 Not Found"; break;
        case HttpStatusCode::_500: statusCodeStr = "500 Internal Server Error"; break;
    }

    returnData->clear();
    returnData->append("HTTP/1.0 ");
    returnData->append(statusCodeStr);
    returnData->append("\r\n");
    returnData->append(
        "Server: GP2040-CE " GP2040VERSION "\r\n"
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Content-Length: "
    );

    returnData->append(std::to_string(dataAndStatusCode.data.length()));
    returnData->append("\r\n\r\n");
    returnData->append(dataAndStatusCode.data);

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

void save_hotkey(HotkeyEntry* hotkey, const DynamicJsonDocument& doc, const string hotkey_key)
{
    readDoc(hotkey->auxMask, doc, hotkey_key, "auxMask");
    uint32_t buttonsMask = doc[hotkey_key]["buttonsMask"];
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
    hotkey->dpadMask = dpadMask;
    hotkey->buttonsMask = buttonsMask;
    readDoc(hotkey->action, doc, hotkey_key, "action");
}

void load_hotkey(const HotkeyEntry* hotkey, DynamicJsonDocument& doc, const string hotkey_key)
{
    writeDoc(doc, hotkey_key, "auxMask", hotkey->auxMask);
    uint32_t buttonsMask = hotkey->buttonsMask;
    if (hotkey->dpadMask & GAMEPAD_MASK_UP) {
        buttonsMask |= GAMEPAD_MASK_DU;
    }
    if (hotkey->dpadMask & GAMEPAD_MASK_DOWN) {
        buttonsMask |= GAMEPAD_MASK_DD;
    }
    if (hotkey->dpadMask & GAMEPAD_MASK_LEFT) {
        buttonsMask |= GAMEPAD_MASK_DL;
    }
    if (hotkey->dpadMask & GAMEPAD_MASK_RIGHT) {
        buttonsMask |= GAMEPAD_MASK_DR;
    }
    writeDoc(doc, hotkey_key, "buttonsMask", buttonsMask);
    writeDoc(doc, hotkey_key, "action", hotkey->action);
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

void addUsedPinsArray(DynamicJsonDocument& doc)
{
    auto usedPins = doc.createNestedArray("usedPins");

    GpioMappingInfo* gpioMappings = Storage::getInstance().getGpioMappings().pins;
    for (unsigned int pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
        // NOTE: addons in webconfig break by seeing their own pins here; if/when they
        // are refactored to ignore their own pins from this list, we can include them
        if (gpioMappings[pin].action != GpioAction::NONE &&
                gpioMappings[pin].action != GpioAction::ASSIGNED_TO_ADDON) {
            usedPins.add(pin);
        }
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
    const size_t capacity = JSON_OBJECT_SIZE(100);
    DynamicJsonDocument doc(capacity);
    addUsedPinsArray(doc);
    return serialize_json(doc);
}

template <size_t N>
static void __attribute__((noinline)) readSplashTextLine(char (&line)[N], const DynamicJsonDocument& doc, const char* key)
{
    const char* value = doc[key] | "";
    size_t length = 0;
    for (; *value != '\0' && length < N - 1; value++) {
        if (*value >= ' ' && *value <= '~') {
            line[length++] = *value;
        }
    }
    line[length] = '\0';
}

static bool __attribute__((noinline)) decodeCustomLayout(const DynamicJsonDocument& doc, const char* key, size_t maxSize, std::string& decoded)
{
    if (!doc.containsKey(key))
        return true;
    if (!doc[key].is<const char*>())
        return false;
    std::string base64String = doc[key];
    if (!Base64::Decode(base64String, decoded))
        return false;
    return decoded.length() <= maxSize && (decoded.length() % CUSTOM_LAYOUT_ELEMENT_BYTES) == 0;
}

static void __attribute__((noinline)) applyCustomLayout(bool& hasLayout, pb_byte_t* bytes, pb_size_t& size, const DynamicJsonDocument& doc, const char* key, const std::string& decoded)
{
    if (!doc.containsKey(key))
        return;
    memcpy(bytes, decoded.data(), decoded.length());
    size = decoded.length();
    hasLayout = true;
}

static void __attribute__((noinline)) writeCustomLayout(const pb_byte_t* bytes, pb_size_t size, DynamicJsonDocument& doc, const char* key)
{
    doc[key] = Base64::Encode(reinterpret_cast<const char*>(bytes), size);
}

std::string setDisplayOptions(DisplayOptions& displayOptions)
{
    DynamicJsonDocument doc = get_post_data();
    std::string customLayoutA;
    std::string customLayoutB;
    if (!decodeCustomLayout(doc, "customLayoutA", sizeof(displayOptions.customLayoutA.bytes), customLayoutA) ||
        !decodeCustomLayout(doc, "customLayoutB", sizeof(displayOptions.customLayoutB.bytes), customLayoutB))
        return "{\"success\":false,\"error\":\"Invalid custom layout\"}";
    readDoc(displayOptions.enabled, doc, "enabled");
    readDoc(displayOptions.flip, doc, "flipDisplay");
    readDoc(displayOptions.invert, doc, "invertDisplay");
    readDoc(displayOptions.buttonLayout, doc, "buttonLayout");
    readDoc(displayOptions.buttonLayoutRight, doc, "buttonLayoutRight");
    readDoc(displayOptions.splashMode, doc, "splashMode");
    readDoc(displayOptions.splashChoice, doc, "splashChoice");
    readDoc(displayOptions.splashDuration, doc, "splashDuration");
    readDoc(displayOptions.displaySaverTimeout, doc, "displaySaverTimeout");
    readDoc(displayOptions.displaySaverMode, doc, "displaySaverMode");
    readDoc(displayOptions.buttonLayoutOrientation, doc, "buttonLayoutOrientation");
    readDoc(displayOptions.turnOffWhenSuspended, doc, "turnOffWhenSuspended");
    readDoc(displayOptions.inputMode, doc, "inputMode");
    readDoc(displayOptions.turboMode, doc, "turboMode");
    readDoc(displayOptions.dpadMode, doc, "dpadMode");
    readDoc(displayOptions.socdMode, doc, "socdMode");
    readDoc(displayOptions.macroMode, doc, "macroMode");
    readDoc(displayOptions.profileMode, doc, "profileMode");
    readDoc(displayOptions.inputHistoryEnabled, doc, "inputHistoryEnabled");
    readDoc(displayOptions.inputHistoryLength, doc, "inputHistoryLength");
    readDoc(displayOptions.inputHistoryCol, doc, "inputHistoryCol");
    readDoc(displayOptions.inputHistoryRow, doc, "inputHistoryRow");
    readDoc(displayOptions.contrast, doc, "displayContrast");
    readDoc(displayOptions.splashTextEnabled, doc, "splashTextEnabled");
    readDoc(displayOptions.splashTextDuration, doc, "splashTextDuration");
    readDoc(displayOptions.splashTextFirst, doc, "splashTextFirst");
    readDoc(displayOptions.splashTextLineCount, doc, "splashTextLineCount");
    readSplashTextLine(displayOptions.splashTextLine1, doc, "splashTextLine1");
    readSplashTextLine(displayOptions.splashTextLine2, doc, "splashTextLine2");
    readSplashTextLine(displayOptions.splashTextLine3, doc, "splashTextLine3");

    applyCustomLayout(displayOptions.has_customLayoutA, displayOptions.customLayoutA.bytes, displayOptions.customLayoutA.size, doc, "customLayoutA", customLayoutA);
    applyCustomLayout(displayOptions.has_customLayoutB, displayOptions.customLayoutB.bytes, displayOptions.customLayoutB.size, doc, "customLayoutB", customLayoutB);

    return serialize_json(doc);
}

std::string setDisplayOptions()
{
    std::string response = setDisplayOptions(Storage::getInstance().getDisplayOptions());
    if (response.rfind("{\"success\":false", 0) != 0)
        EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return response;
}

std::string setPreviewDisplayOptions()
{
    std::string response = setDisplayOptions(Storage::getInstance().getDisplayOptions());
    return response;
}

std::string getDisplayOptions() // Manually set Document Attributes for the display
{
    const DisplayOptions& displayOptions = Storage::getInstance().getDisplayOptions();
    const size_t capacity = JSON_OBJECT_SIZE(100)
        + JSON_STRING_SIZE(4 * ((sizeof(displayOptions.customLayoutA.bytes) + 2) / 3))
        + JSON_STRING_SIZE(4 * ((sizeof(displayOptions.customLayoutB.bytes) + 2) / 3));
    DynamicJsonDocument doc(capacity);
    writeDoc(doc, "enabled", displayOptions.enabled ? 1 : 0);
    writeDoc(doc, "flipDisplay", displayOptions.flip);
    writeDoc(doc, "invertDisplay", displayOptions.invert ? 1 : 0);
    writeDoc(doc, "buttonLayout", displayOptions.buttonLayout);
    writeDoc(doc, "buttonLayoutRight", displayOptions.buttonLayoutRight);
    writeDoc(doc, "splashMode", displayOptions.splashMode);
    writeDoc(doc, "splashChoice", displayOptions.splashChoice);
    writeDoc(doc, "splashDuration", displayOptions.splashDuration);
    writeDoc(doc, "displaySaverTimeout", displayOptions.displaySaverTimeout);
    writeDoc(doc, "displaySaverMode", displayOptions.displaySaverMode);
    writeDoc(doc, "buttonLayoutOrientation", displayOptions.buttonLayoutOrientation);
    writeDoc(doc, "turnOffWhenSuspended", displayOptions.turnOffWhenSuspended);
    writeDoc(doc, "inputMode", displayOptions.inputMode);
    writeDoc(doc, "turboMode", displayOptions.turboMode);
    writeDoc(doc, "dpadMode", displayOptions.dpadMode);
    writeDoc(doc, "socdMode", displayOptions.socdMode);
    writeDoc(doc, "macroMode", displayOptions.macroMode);
    writeDoc(doc, "profileMode", displayOptions.profileMode);
    writeDoc(doc, "inputHistoryEnabled", displayOptions.inputHistoryEnabled);
    writeDoc(doc, "inputHistoryLength", displayOptions.inputHistoryLength);
    writeDoc(doc, "inputHistoryCol", displayOptions.inputHistoryCol);
    writeDoc(doc, "inputHistoryRow", displayOptions.inputHistoryRow);
    writeDoc(doc, "displayContrast", displayOptions.contrast);
    writeDoc(doc, "splashTextEnabled", displayOptions.splashTextEnabled ? 1 : 0);
    writeDoc(doc, "splashTextDuration", displayOptions.splashTextDuration);
    writeDoc(doc, "splashTextFirst", displayOptions.splashTextFirst ? 1 : 0);
    writeDoc(doc, "splashTextLineCount", displayOptions.splashTextLineCount);
    writeDoc(doc, "splashTextLine1", displayOptions.splashTextLine1);
    writeDoc(doc, "splashTextLine2", displayOptions.splashTextLine2);
    writeDoc(doc, "splashTextLine3", displayOptions.splashTextLine3);

    writeCustomLayout(displayOptions.customLayoutA.bytes, displayOptions.customLayoutA.size, doc, "customLayoutA");
    writeCustomLayout(displayOptions.customLayoutB.bytes, displayOptions.customLayoutB.size, doc, "customLayoutB");

    return serialize_json(doc);
}

std::string getAmiiboSlots()
{
    DynamicJsonDocument doc(LWIP_HTTPD_POST_MAX_PAYLOAD_LEN);
    JsonArray slots = doc.createNestedArray("slots");
    for (uint8_t i = 0; i < AMIIBO_SLOT_COUNT; i++) {
        JsonObject slot = slots.createNestedObject();
        slot["filled"] = AmiiboAddon::slotFilled(i);
        slot["name"] = AmiiboAddon::slotName(i);
        slot["size"] = AmiiboAddon::slotSize(i);
        slot["randomizeSerial"] = AmiiboAddon::slotRandomizeSerial(i);
    }
    return serialize_json(doc);
}

static bool decodeAmiiboUpload(const std::string & encoded, std::string & decoded)
{
    return encoded.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=") == std::string::npos
        && Base64::Decode(encoded, decoded) && Base64::Encode(decoded) == encoded;
}

std::string setAmiiboSlot()
{
    DynamicJsonDocument doc = get_post_data();
    bool success = false;
    if (doc["slot"].is<int>() && doc["data"].is<const char *>()) {
        const int slot = doc["slot"];
        const std::string encoded = doc["data"];
        const std::string name = doc["name"] | "";
        std::string decoded;
        if (slot >= 0 && slot < AMIIBO_SLOT_COUNT && (encoded.size() == 720 || encoded.size() == 764)
            && decodeAmiiboUpload(encoded, decoded)
            && (decoded.size() == AMIIBO_DATA_SIZE || decoded.size() == AMIIBO_FILE_SIZE))
            success = AmiiboAddon::writeSlot(slot, reinterpret_cast<const uint8_t *>(decoded.data()), decoded.size(), name.c_str());
    }
    DynamicJsonDocument result(128);
    result["success"] = success;
    return serialize_json(result);
}

std::string setAmiiboSlotOptions()
{
    DynamicJsonDocument doc = get_post_data();
    bool success = false;
    if (doc["slot"].is<int>() && doc["randomizeSerial"].is<bool>()) {
        const int slot = doc["slot"];
        if (slot >= 0 && slot < AMIIBO_SLOT_COUNT)
            success = AmiiboAddon::setSlotRandomizeSerial(slot, doc["randomizeSerial"].as<bool>());
    }
    DynamicJsonDocument result(128);
    result["success"] = success;
    return serialize_json(result);
}

std::string clearAmiiboSlot()
{
    DynamicJsonDocument doc = get_post_data();
    const int slot = doc["slot"].is<int>() ? doc["slot"].as<int>() : -1;
    DynamicJsonDocument result(128);
    result["success"] = slot >= 0 && slot < AMIIBO_SLOT_COUNT && AmiiboAddon::clearSlot(slot);
    return serialize_json(result);
}

std::string getAmiiboKeys()
{
    DynamicJsonDocument doc(256);
    const bool unfixed = AmiiboAddon::keyPresent(false);
    const bool locked = AmiiboAddon::keyPresent(true);
    doc["unfixed"] = unfixed;
    doc["locked"] = locked;
    doc["ready"] = unfixed && locked;
    return serialize_json(doc);
}

std::string setAmiiboKey()
{
    DynamicJsonDocument doc = get_post_data();
    bool success = false;
    if (doc["type"].is<const char *>() && doc["data"].is<const char *>()) {
        const std::string type = doc["type"];
        const std::string encoded = doc["data"];
        std::string decoded;
        if ((type == "unfixed" || type == "locked") && encoded.size() == 108
            && decodeAmiiboUpload(encoded, decoded) && decoded.size() == AMIIBO_KEY_SIZE)
            success = AmiiboAddon::writeKey(type == "locked", reinterpret_cast<const uint8_t *>(decoded.data()), decoded.size());
    }
    DynamicJsonDocument result(128);
    result["success"] = success;
    return serialize_json(result);
}

std::string clearAmiiboKeys()
{
    DynamicJsonDocument result(128);
    result["success"] = AmiiboAddon::clearKeys();
    return serialize_json(result);
}

static std::string uidToHex(const uint8_t * uid, size_t length)
{
    char hex[NFC_UID_MAX_SIZE * 2 + 1] = {};
    for (size_t i = 0; i < length && i < NFC_UID_MAX_SIZE; i++)
        snprintf(&hex[i * 2], 3, "%02X", uid[i]);
    return hex;
}

static size_t hexToUid(const char * hex, uint8_t * uid)
{
    const size_t length = hex != nullptr ? strlen(hex) : 0;
    if (length == 0 || length % 2 != 0 || length > NFC_UID_MAX_SIZE * 2)
        return 0;
    for (size_t i = 0; i < length / 2; i++) {
        char byte[3] = { hex[i * 2], hex[i * 2 + 1], 0 };
        char * end = nullptr;
        uid[i] = (uint8_t)strtoul(byte, &end, 16);
        if (*end != 0)
            return 0;
    }
    return length / 2;
}

std::string getNFCReaderStatus()
{
    DynamicJsonDocument doc(512);
    const NFCReaderStatus status = NFCReaderAddon::status();
    doc["enabled"] = status.enabled;
    doc["detected"] = status.detected;
    doc["firmware"] = status.firmware;
    doc["tagPresent"] = status.tagPresent;
    doc["uid"] = status.tagPresent ? uidToHex(status.uid, status.uidLength) : "";
    doc["amiibo"] = status.amiibo;
    doc["hasSignature"] = status.hasSignature;
    doc["i2cScan"] = status.i2cScan;
    doc["note"] = status.note;
    return serialize_json(doc);
}

std::string getNFCReaderOptions()
{
    const size_t capacity = JSON_OBJECT_SIZE(1) + JSON_ARRAY_SIZE(NFC_TAG_COUNT)
        + NFC_TAG_COUNT * (JSON_OBJECT_SIZE(NFCReaderTag_msg.field_count) + sizeof(NFCReaderTag::name) + NFC_UID_MAX_SIZE * 2 + 1);
    DynamicJsonDocument doc(capacity);
    const NFCReaderOptions & options = Storage::getInstance().getAddonOptions().nfcReaderOptions;
    JsonArray tags = doc.createNestedArray("tags");
    for (pb_size_t i = 0; i < options.tags_count; i++) {
        const NFCReaderTag & tag = options.tags[i];
        JsonObject entry = tags.createNestedObject();
        entry["name"] = tag.name;
        entry["uid"] = uidToHex(tag.uid.bytes, tag.uid.size);
        entry["actionType"] = tag.actionType;
        entry["hotkey"] = tag.hotkey;
        entry["buttonMask"] = tag.buttonMask;
        entry["holdMs"] = tag.holdMs;
    }
    return serialize_json(doc);
}

std::string setNFCReaderOptions()
{
    DynamicJsonDocument doc = get_post_data();
    NFCReaderOptions & options = Storage::getInstance().getAddonOptions().nfcReaderOptions;
    pb_size_t count = 0;
    for (JsonObject entry : doc["tags"].as<JsonArray>()) {
        NFCReaderTag & tag = options.tags[count];
        tag = NFCReaderTag_init_zero;
        tag.uid.size = hexToUid(entry["uid"], tag.uid.bytes);
        if (tag.uid.size == 0)
            continue;
        strncpy(tag.name, entry["name"] | "", sizeof(tag.name) - 1);
        tag.actionType = entry["actionType"].as<NFCTagActionType>();
        tag.hotkey = entry["hotkey"].as<GamepadHotkey>();
        tag.buttonMask = entry["buttonMask"].as<uint32_t>();
        tag.holdMs = entry["holdMs"].as<uint32_t>();
        if (++count >= NFC_TAG_COUNT)
            break;
    }
    options.tags_count = count;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    DynamicJsonDocument result(128);
    result["success"] = true;
    return serialize_json(result);
}

std::string getSplashImage()
{
    const DisplayOptions& displayOptions = Storage::getInstance().getDisplayOptions();
    const size_t capacity = JSON_OBJECT_SIZE(1) + JSON_ARRAY_SIZE(displayOptions.splashImage.size);
    DynamicJsonDocument doc(capacity);
    JsonArray splashImageArray = doc.createNestedArray("splashImage");
    copyArray(displayOptions.splashImage.bytes, displayOptions.splashImage.size, splashImageArray);
    return serialize_json(doc);
}

std::string setSplashImage()
{
    DynamicJsonDocument doc = get_post_data();

    DisplayOptions& displayOptions = Storage::getInstance().getDisplayOptions();

    std::string decoded;
    std::string base64String = doc["splashImage"] | "";
    if (!Base64::Decode(base64String, decoded) ||
            decoded.length() > sizeof(displayOptions.splashImage.bytes)) {
        return "{\"error\":\"invalid splash image\"}";
    }

    memcpy(displayOptions.splashImage.bytes, decoded.data(), decoded.length());
    displayOptions.splashImage.size = decoded.length();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

static void readInvertedPins(GpioMappings& mappings, JsonVariantConst json)
{
    mappings.pinInversionEnabled = json["pinInversionEnabled"];
    ConfigUtils::clearInvertedPins(mappings);
    for (int pin : json["invertedPins"].as<JsonArrayConst>()) {
        if (pin >= 0 && pin < (int)NUM_BANK0_GPIOS)
            ConfigUtils::setPinInverted(mappings, pin, true);
    }
}

static void writeInvertedPins(JsonVariant json, const GpioMappings& mappings)
{
    json["pinInversionEnabled"] = mappings.pinInversionEnabled;
    JsonArray pins = json.createNestedArray("invertedPins");
    for (uint32_t pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
        if (ConfigUtils::isPinInverted(mappings, pin))
            pins.add(pin);
    }
}

static void readProfileSOCD(GpioMappings& mappings, JsonVariantConst json)
{
    if (!json["socdModeOverride"].isNull())
        mappings.socdModeOverride = json["socdModeOverride"];
    if (!json["socdMode"].isNull()) {
        const int socdMode = json["socdMode"];
        if (socdMode >= SOCD_MODE_UP_PRIORITY && socdMode <= SOCD_MODE_ADVANCED_4)
            mappings.socdMode = (SOCDMode)socdMode;
    }
}

static void writeProfileSOCD(JsonVariant json, const GpioMappings& mappings)
{
    json["socdModeOverride"] = mappings.socdModeOverride;
    json["socdMode"] = (int)mappings.socdMode;
}

std::string setProfileOptions()
{
    DynamicJsonDocument doc = get_post_data();

    ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();
    GpioMappings& coreMappings = Storage::getInstance().getGpioMappings();
    JsonObject options = doc.as<JsonObject>();
    JsonArray alts = options["alternativePinMappings"];
    const pb_size_t previousCount = profileOptions.gpioMappingsSets_count;
    int altsIndex = 0;
    char pinName[6];
    for (JsonObject alt : alts) {
        for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
            snprintf(pinName, 6, "pin%02d", (int)pin);
            // setting a pin shouldn't change a new existing addon/reserved pin
            // but if the profile definition is new, we should still capture the addon/reserved state
            if (profileOptions.gpioMappingsSets[altsIndex].pins[pin].action != GpioAction::ASSIGNED_TO_ADDON &&
                    profileOptions.gpioMappingsSets[altsIndex].pins[pin].action != GpioAction::RESERVED &&
                    (GpioAction)alt[pinName]["action"] != GpioAction::RESERVED &&
                    (GpioAction)alt[pinName]["action"] != GpioAction::ASSIGNED_TO_ADDON) {
                profileOptions.gpioMappingsSets[altsIndex].pins[pin].action = (GpioAction)alt[pinName]["action"];
                profileOptions.gpioMappingsSets[altsIndex].pins[pin].customButtonMask = (uint32_t)alt[pinName]["customButtonMask"];
                profileOptions.gpioMappingsSets[altsIndex].pins[pin].customDpadMask = (uint8_t)alt[pinName]["customDpadMask"];
            } else if ((coreMappings.pins[pin].action == GpioAction::RESERVED &&
                        (GpioAction)alt[pinName]["action"] == GpioAction::RESERVED) ||
                    (coreMappings.pins[pin].action == GpioAction::ASSIGNED_TO_ADDON &&
                        (GpioAction)alt[pinName]["action"] == GpioAction::ASSIGNED_TO_ADDON)) {
                profileOptions.gpioMappingsSets[altsIndex].pins[pin].action = (GpioAction)alt[pinName]["action"];
            }
        }
        profileOptions.gpioMappingsSets[altsIndex].pins_count = NUM_BANK0_GPIOS;

        size_t profileLabelSize = sizeof(profileOptions.gpioMappingsSets[altsIndex].profileLabel);
        strncpy(profileOptions.gpioMappingsSets[altsIndex].profileLabel, alt["profileLabel"] | "", profileLabelSize - 1);
        profileOptions.gpioMappingsSets[altsIndex].profileLabel[profileLabelSize - 1] = '\0';
        profileOptions.gpioMappingsSets[altsIndex].enabled = alt["enabled"];
        readInvertedPins(profileOptions.gpioMappingsSets[altsIndex], alt);
        readProfileSOCD(profileOptions.gpioMappingsSets[altsIndex], alt);
        if (altsIndex >= previousCount) {
            profileOptions.gpioMappingsSets[altsIndex].keyboardMapping = Storage::getInstance().getKeyboardMapping();
            profileOptions.gpioMappingsSets[altsIndex].keyboardButtonMask = coreMappings.keyboardButtonMask;
        }

        profileOptions.gpioMappingsSets_count = ++altsIndex;
        if (altsIndex > 4) break;
    }

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return serialize_json(doc);
}

std::string getProfileOptions()
{
    ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();
    // Make capacity slots dynamic, max for 5 profiles * 48 pins is 976 slots
    const size_t capacity = JSON_OBJECT_SIZE(1) + JSON_ARRAY_SIZE(profileOptions.gpioMappingsSets_count)
        + (profileOptions.gpioMappingsSets_count * (JSON_OBJECT_SIZE(4 * NUM_BANK0_GPIOS + 6) + JSON_ARRAY_SIZE(NUM_BANK0_GPIOS)));
    DynamicJsonDocument doc(capacity);

    const auto writePinDoc = [&](const int item, const char* key, const GpioMappingInfo& value) -> void
    {
        writeDoc(doc, "alternativePinMappings", item, key, "action", value.action);
        writeDoc(doc, "alternativePinMappings", item, key, "customButtonMask", value.customButtonMask);
        writeDoc(doc, "alternativePinMappings", item, key, "customDpadMask", value.customDpadMask);
    };

    // return an empty list if no profiles are currently set, since we no longer populate by default
    if (profileOptions.gpioMappingsSets_count == 0) {
        doc.createNestedArray("alternativePinMappings");
    }

    for (int i = 0; i < profileOptions.gpioMappingsSets_count; i++) {
        // this looks duplicative, but something in arduinojson treats the doc
        // field string by reference so you can't be "clever" and do an snprintf
        // thing or else you only send the last field in the JSON
        writePinDoc(i, "pin00", profileOptions.gpioMappingsSets[i].pins[0]);
        writePinDoc(i, "pin01", profileOptions.gpioMappingsSets[i].pins[1]);
        writePinDoc(i, "pin02", profileOptions.gpioMappingsSets[i].pins[2]);
        writePinDoc(i, "pin03", profileOptions.gpioMappingsSets[i].pins[3]);
        writePinDoc(i, "pin04", profileOptions.gpioMappingsSets[i].pins[4]);
        writePinDoc(i, "pin05", profileOptions.gpioMappingsSets[i].pins[5]);
        writePinDoc(i, "pin06", profileOptions.gpioMappingsSets[i].pins[6]);
        writePinDoc(i, "pin07", profileOptions.gpioMappingsSets[i].pins[7]);
        writePinDoc(i, "pin08", profileOptions.gpioMappingsSets[i].pins[8]);
        writePinDoc(i, "pin09", profileOptions.gpioMappingsSets[i].pins[9]);
        writePinDoc(i, "pin10", profileOptions.gpioMappingsSets[i].pins[10]);
        writePinDoc(i, "pin11", profileOptions.gpioMappingsSets[i].pins[11]);
        writePinDoc(i, "pin12", profileOptions.gpioMappingsSets[i].pins[12]);
        writePinDoc(i, "pin13", profileOptions.gpioMappingsSets[i].pins[13]);
        writePinDoc(i, "pin14", profileOptions.gpioMappingsSets[i].pins[14]);
        writePinDoc(i, "pin15", profileOptions.gpioMappingsSets[i].pins[15]);
        writePinDoc(i, "pin16", profileOptions.gpioMappingsSets[i].pins[16]);
        writePinDoc(i, "pin17", profileOptions.gpioMappingsSets[i].pins[17]);
        writePinDoc(i, "pin18", profileOptions.gpioMappingsSets[i].pins[18]);
        writePinDoc(i, "pin19", profileOptions.gpioMappingsSets[i].pins[19]);
        writePinDoc(i, "pin20", profileOptions.gpioMappingsSets[i].pins[20]);
        writePinDoc(i, "pin21", profileOptions.gpioMappingsSets[i].pins[21]);
        writePinDoc(i, "pin22", profileOptions.gpioMappingsSets[i].pins[22]);
        writePinDoc(i, "pin23", profileOptions.gpioMappingsSets[i].pins[23]);
        writePinDoc(i, "pin24", profileOptions.gpioMappingsSets[i].pins[24]);
        writePinDoc(i, "pin25", profileOptions.gpioMappingsSets[i].pins[25]);
        writePinDoc(i, "pin26", profileOptions.gpioMappingsSets[i].pins[26]);
        writePinDoc(i, "pin27", profileOptions.gpioMappingsSets[i].pins[27]);
        writePinDoc(i, "pin28", profileOptions.gpioMappingsSets[i].pins[28]);
        writePinDoc(i, "pin29", profileOptions.gpioMappingsSets[i].pins[29]);
#if NUM_BANK0_GPIOS > 32
        writePinDoc(i, "pin30", profileOptions.gpioMappingsSets[i].pins[30]);
        writePinDoc(i, "pin31", profileOptions.gpioMappingsSets[i].pins[31]);
        writePinDoc(i, "pin32", profileOptions.gpioMappingsSets[i].pins[32]);
        writePinDoc(i, "pin33", profileOptions.gpioMappingsSets[i].pins[33]);
        writePinDoc(i, "pin34", profileOptions.gpioMappingsSets[i].pins[34]);
        writePinDoc(i, "pin35", profileOptions.gpioMappingsSets[i].pins[35]);
        writePinDoc(i, "pin36", profileOptions.gpioMappingsSets[i].pins[36]);
        writePinDoc(i, "pin37", profileOptions.gpioMappingsSets[i].pins[37]);
        writePinDoc(i, "pin38", profileOptions.gpioMappingsSets[i].pins[38]);
        writePinDoc(i, "pin39", profileOptions.gpioMappingsSets[i].pins[39]);
        writePinDoc(i, "pin40", profileOptions.gpioMappingsSets[i].pins[40]);
        writePinDoc(i, "pin41", profileOptions.gpioMappingsSets[i].pins[41]);
        writePinDoc(i, "pin42", profileOptions.gpioMappingsSets[i].pins[42]);
        writePinDoc(i, "pin43", profileOptions.gpioMappingsSets[i].pins[43]);
        writePinDoc(i, "pin44", profileOptions.gpioMappingsSets[i].pins[44]);
        writePinDoc(i, "pin45", profileOptions.gpioMappingsSets[i].pins[45]);
        writePinDoc(i, "pin46", profileOptions.gpioMappingsSets[i].pins[46]);
        writePinDoc(i, "pin47", profileOptions.gpioMappingsSets[i].pins[47]);
#endif
        writeDoc(doc, "alternativePinMappings", i, "profileLabel", profileOptions.gpioMappingsSets[i].profileLabel);
        doc["alternativePinMappings"][i]["enabled"] = profileOptions.gpioMappingsSets[i].enabled;
        writeInvertedPins(doc["alternativePinMappings"][i], profileOptions.gpioMappingsSets[i]);
        writeProfileSOCD(doc["alternativePinMappings"][i], profileOptions.gpioMappingsSets[i]);
    }

    return serialize_json(doc);
}

std::string setGamepadOptions()
{
    DynamicJsonDocument doc = get_post_data();

    GamepadOptions& gamepadOptions = Storage::getInstance().getGamepadOptions();

    readDoc(gamepadOptions.dpadMode, doc, "dpadMode");
    readDoc(gamepadOptions.inputMode, doc, "inputMode");
    readDoc(gamepadOptions.inputDeviceType, doc, "inputDeviceType");
    readDoc(gamepadOptions.socdMode, doc, "socdMode");
    readDoc(gamepadOptions.advancedSOCDEnabled, doc, "advancedSOCDEnabled");

    for (int index = 0; index < ADVANCED_SOCD_SLOT_COUNT; index++) {
        AdvancedSOCDSlot& socdSlot = gamepadOptions.advancedSOCDSlots[index];
        docToValue(socdSlot.enabled, doc, ADVANCED_SOCD_KEYS[index].enabled);
        docToValue(socdSlot.upDownMode, doc, ADVANCED_SOCD_KEYS[index].upDown);
        docToValue(socdSlot.leftRightMode, doc, ADVANCED_SOCD_KEYS[index].leftRight);
        if (doc[ADVANCED_SOCD_KEYS[index].name].is<const char*>()) {
            const char* value = doc[ADVANCED_SOCD_KEYS[index].name];
            size_t length = 0;
            for (; *value != '\0' && length < sizeof(socdSlot.name) - 1; value++) {
                if (*value >= ' ' && *value <= '~') {
                    socdSlot.name[length++] = *value;
                }
            }
            socdSlot.name[length] = '\0';
            socdSlot.has_name = true;
        }
    }
    gamepadOptions.advancedSOCDSlots_count = ADVANCED_SOCD_SLOT_COUNT;
    readDoc(gamepadOptions.switchTpShareForDs4, doc, "switchTpShareForDs4");
    readDoc(gamepadOptions.lockHotkeys, doc, "lockHotkeys");
    readDoc(gamepadOptions.fourWayMode, doc, "fourWayMode");
    readDoc(gamepadOptions.profileNumber, doc, "profileNumber");
    readDoc(gamepadOptions.debounceDelay, doc, "debounceDelay");
    readDoc(gamepadOptions.inputModeB1, doc, "inputModeB1");
    readDoc(gamepadOptions.inputModeB2, doc, "inputModeB2");
    readDoc(gamepadOptions.inputModeB3, doc, "inputModeB3");
    readDoc(gamepadOptions.inputModeB4, doc, "inputModeB4");
    readDoc(gamepadOptions.inputModeL1, doc, "inputModeL1");
    readDoc(gamepadOptions.inputModeL2, doc, "inputModeL2");
    readDoc(gamepadOptions.inputModeR1, doc, "inputModeR1");
    readDoc(gamepadOptions.inputModeR2, doc, "inputModeR2");
    readDoc(gamepadOptions.ps4AuthType, doc, "ps4AuthType");
    readDoc(gamepadOptions.ps5AuthType, doc, "ps5AuthType");
    readDoc(gamepadOptions.xinputAuthType, doc, "xinputAuthType");
    readDoc(gamepadOptions.ps4ControllerIDMode, doc, "ps4ControllerIDMode");
    readDoc(gamepadOptions.switchProControllerType, doc, "switchProControllerType");
    readDoc(gamepadOptions.switchProColorPreset, doc, "switchProColorPreset");
    readDoc(gamepadOptions.switchProBodyColor, doc, "switchProBodyColor");
    readDoc(gamepadOptions.switchProButtonsColor, doc, "switchProButtonsColor");
    readDoc(gamepadOptions.switchProLeftGripColor, doc, "switchProLeftGripColor");
    readDoc(gamepadOptions.switchProRightGripColor, doc, "switchProRightGripColor");
    readDoc(gamepadOptions.switchProJoyConColorPreset, doc, "switchProJoyConColorPreset");
    readDoc(gamepadOptions.switchProJoyConLeftBodyColor, doc, "switchProJoyConLeftBodyColor");
    readDoc(gamepadOptions.switchProJoyConLeftButtonsColor, doc, "switchProJoyConLeftButtonsColor");
    readDoc(gamepadOptions.switchProJoyConRightBodyColor, doc, "switchProJoyConRightBodyColor");
    readDoc(gamepadOptions.switchProJoyConRightButtonsColor, doc, "switchProJoyConRightButtonsColor");
    readDoc(gamepadOptions.switch2ProIdentity, doc, "switch2ProIdentity");
    readDoc(gamepadOptions.switch2ProColorPreset, doc, "switch2ProColorPreset");
    readDoc(gamepadOptions.switch2ProBodyColor, doc, "switch2ProBodyColor");
    readDoc(gamepadOptions.switch2ProButtonsColor, doc, "switch2ProButtonsColor");
    readDoc(gamepadOptions.switch2ProHighlightColor, doc, "switch2ProHighlightColor");
    readDoc(gamepadOptions.switch2ProGripColor, doc, "switch2ProGripColor");
    readDoc(gamepadOptions.switch2ProLeftShoulderColor, doc, "switch2ProLeftShoulderColor");
    readDoc(gamepadOptions.switch2ProRightShoulderColor, doc, "switch2ProRightShoulderColor");
    readDoc(gamepadOptions.switch2ProStickColor, doc, "switch2ProStickColor");
    readDoc(gamepadOptions.switch2ProLeftRingColor, doc, "switch2ProLeftRingColor");
    readDoc(gamepadOptions.switch2ProRightRingColor, doc, "switch2ProRightRingColor");
    readDoc(gamepadOptions.switch2ProJoyCon2ColorPreset, doc, "switch2ProJoyCon2ColorPreset");
    readDoc(gamepadOptions.switch2ProJoyCon2LeftBodyColor, doc, "switch2ProJoyCon2LeftBodyColor");
    readDoc(gamepadOptions.switch2ProJoyCon2LeftButtonsColor, doc, "switch2ProJoyCon2LeftButtonsColor");
    readDoc(gamepadOptions.switch2ProJoyCon2LeftAccentColor, doc, "switch2ProJoyCon2LeftAccentColor");
    readDoc(gamepadOptions.switch2ProJoyCon2LeftStickColor, doc, "switch2ProJoyCon2LeftStickColor");
    readDoc(gamepadOptions.switch2ProJoyCon2RightBodyColor, doc, "switch2ProJoyCon2RightBodyColor");
    readDoc(gamepadOptions.switch2ProJoyCon2RightButtonsColor, doc, "switch2ProJoyCon2RightButtonsColor");
    readDoc(gamepadOptions.switch2ProJoyCon2RightAccentColor, doc, "switch2ProJoyCon2RightAccentColor");
    readDoc(gamepadOptions.switch2ProJoyCon2RightStickColor, doc, "switch2ProJoyCon2RightStickColor");
    readDoc(gamepadOptions.genericDpadMode, doc, "genericDpadMode");
    readDoc(gamepadOptions.keyboardInterfaceEnabled, doc, "keyboardInterfaceEnabled");
    readDoc(gamepadOptions.keyboardInterfaceXInputMode, doc, "keyboardInterfaceXInputMode");
    readDoc(gamepadOptions.usbDescOverride, doc, "usbDescOverride");
    readDoc(gamepadOptions.miniMenuGamepadInput, doc, "miniMenuGamepadInput");
    // Copy USB descriptor strings
    size_t strSize = sizeof(gamepadOptions.usbDescManufacturer);
    strncpy(gamepadOptions.usbDescManufacturer, doc["usbDescManufacturer"] | "", strSize - 1);
    gamepadOptions.usbDescManufacturer[strSize - 1] = '\0';
    strSize = sizeof(gamepadOptions.usbDescProduct);
    strncpy(gamepadOptions.usbDescProduct, doc["usbDescProduct"] | "", strSize - 1);
    gamepadOptions.usbDescProduct[strSize - 1] = '\0';
    strSize = sizeof(gamepadOptions.usbDescVersion);
    strncpy(gamepadOptions.usbDescVersion, doc["usbDescVersion"] | "", strSize - 1);
    gamepadOptions.usbDescVersion[strSize - 1] = '\0';
    readDoc(gamepadOptions.usbOverrideID, doc, "usbOverrideID");
    readDoc(gamepadOptions.usbVendorID, doc, "usbVendorID");
    readDoc(gamepadOptions.usbProductID, doc, "usbProductID");


    HotkeyOptions& hotkeyOptions = Storage::getInstance().getHotkeyOptions();
    save_hotkey(&hotkeyOptions.hotkey01, doc, "hotkey01");
    save_hotkey(&hotkeyOptions.hotkey02, doc, "hotkey02");
    save_hotkey(&hotkeyOptions.hotkey03, doc, "hotkey03");
    save_hotkey(&hotkeyOptions.hotkey04, doc, "hotkey04");
    save_hotkey(&hotkeyOptions.hotkey05, doc, "hotkey05");
    save_hotkey(&hotkeyOptions.hotkey06, doc, "hotkey06");
    save_hotkey(&hotkeyOptions.hotkey07, doc, "hotkey07");
    save_hotkey(&hotkeyOptions.hotkey08, doc, "hotkey08");
    save_hotkey(&hotkeyOptions.hotkey09, doc, "hotkey09");
    save_hotkey(&hotkeyOptions.hotkey10, doc, "hotkey10");
    save_hotkey(&hotkeyOptions.hotkey11, doc, "hotkey11");
    save_hotkey(&hotkeyOptions.hotkey12, doc, "hotkey12");
    save_hotkey(&hotkeyOptions.hotkey13, doc, "hotkey13");
    save_hotkey(&hotkeyOptions.hotkey14, doc, "hotkey14");
    save_hotkey(&hotkeyOptions.hotkey15, doc, "hotkey15");
    save_hotkey(&hotkeyOptions.hotkey16, doc, "hotkey16");

    ForcedSetupOptions& forcedSetupOptions = Storage::getInstance().getForcedSetupOptions();
    readDoc(forcedSetupOptions.mode, doc, "forcedSetupMode");

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

std::string getGamepadOptions()
{
    const size_t capacity = JSON_OBJECT_SIZE(500);
    DynamicJsonDocument doc(capacity);

    GamepadOptions& gamepadOptions = Storage::getInstance().getGamepadOptions();
    writeDoc(doc, "dpadMode", gamepadOptions.dpadMode);
    writeDoc(doc, "inputMode", gamepadOptions.inputMode);
    writeDoc(doc, "inputDeviceType", gamepadOptions.inputDeviceType);
    writeDoc(doc, "socdMode", gamepadOptions.socdMode);
    writeDoc(doc, "advancedSOCDEnabled", gamepadOptions.advancedSOCDEnabled);
    for (int index = 0; index < ADVANCED_SOCD_SLOT_COUNT; index++) {
        writeDoc(doc, ADVANCED_SOCD_KEYS[index].enabled, gamepadOptions.advancedSOCDSlots[index].enabled);
        writeDoc(doc, ADVANCED_SOCD_KEYS[index].upDown, gamepadOptions.advancedSOCDSlots[index].upDownMode);
        writeDoc(doc, ADVANCED_SOCD_KEYS[index].leftRight, gamepadOptions.advancedSOCDSlots[index].leftRightMode);
        writeDoc(doc, ADVANCED_SOCD_KEYS[index].name, gamepadOptions.advancedSOCDSlots[index].name);
    }
    writeDoc(doc, "switchTpShareForDs4", gamepadOptions.switchTpShareForDs4 ? 1 : 0);
    writeDoc(doc, "lockHotkeys", gamepadOptions.lockHotkeys ? 1 : 0);
    writeDoc(doc, "fourWayMode", gamepadOptions.fourWayMode ? 1 : 0);
    writeDoc(doc, "profileNumber", gamepadOptions.profileNumber);
    writeDoc(doc, "debounceDelay", gamepadOptions.debounceDelay);
    writeDoc(doc, "inputModeB1", gamepadOptions.inputModeB1);
    writeDoc(doc, "inputModeB2", gamepadOptions.inputModeB2);
    writeDoc(doc, "inputModeB3", gamepadOptions.inputModeB3);
    writeDoc(doc, "inputModeB4", gamepadOptions.inputModeB4);
    writeDoc(doc, "inputModeL1", gamepadOptions.inputModeL1);
    writeDoc(doc, "inputModeL2", gamepadOptions.inputModeL2);
    writeDoc(doc, "inputModeR1", gamepadOptions.inputModeR1);
    writeDoc(doc, "inputModeR2", gamepadOptions.inputModeR2);
    writeDoc(doc, "ps4AuthType", gamepadOptions.ps4AuthType);
    writeDoc(doc, "ps5AuthType", gamepadOptions.ps5AuthType);
    writeDoc(doc, "xinputAuthType", gamepadOptions.xinputAuthType);
    writeDoc(doc, "ps4ControllerIDMode", gamepadOptions.ps4ControllerIDMode);
    writeDoc(doc, "switchProControllerType", gamepadOptions.switchProControllerType);
    writeDoc(doc, "switchProColorPreset", gamepadOptions.switchProColorPreset);
    writeDoc(doc, "switchProBodyColor", gamepadOptions.switchProBodyColor);
    writeDoc(doc, "switchProButtonsColor", gamepadOptions.switchProButtonsColor);
    writeDoc(doc, "switchProLeftGripColor", gamepadOptions.switchProLeftGripColor);
    writeDoc(doc, "switchProRightGripColor", gamepadOptions.switchProRightGripColor);
    writeDoc(doc, "switchProJoyConColorPreset", gamepadOptions.switchProJoyConColorPreset);
    writeDoc(doc, "switchProJoyConLeftBodyColor", gamepadOptions.switchProJoyConLeftBodyColor);
    writeDoc(doc, "switchProJoyConLeftButtonsColor", gamepadOptions.switchProJoyConLeftButtonsColor);
    writeDoc(doc, "switchProJoyConRightBodyColor", gamepadOptions.switchProJoyConRightBodyColor);
    writeDoc(doc, "switchProJoyConRightButtonsColor", gamepadOptions.switchProJoyConRightButtonsColor);
    writeDoc(doc, "switch2ProIdentity", gamepadOptions.switch2ProIdentity);
    writeDoc(doc, "switch2ProColorPreset", gamepadOptions.switch2ProColorPreset);
    writeDoc(doc, "switch2ProBodyColor", gamepadOptions.switch2ProBodyColor);
    writeDoc(doc, "switch2ProButtonsColor", gamepadOptions.switch2ProButtonsColor);
    writeDoc(doc, "switch2ProHighlightColor", gamepadOptions.switch2ProHighlightColor);
    writeDoc(doc, "switch2ProGripColor", gamepadOptions.switch2ProGripColor);
    writeDoc(doc, "switch2ProLeftShoulderColor", gamepadOptions.switch2ProLeftShoulderColor);
    writeDoc(doc, "switch2ProRightShoulderColor", gamepadOptions.switch2ProRightShoulderColor);
    writeDoc(doc, "switch2ProStickColor", gamepadOptions.switch2ProStickColor);
    writeDoc(doc, "switch2ProLeftRingColor", gamepadOptions.switch2ProLeftRingColor);
    writeDoc(doc, "switch2ProRightRingColor", gamepadOptions.switch2ProRightRingColor);
    writeDoc(doc, "switch2ProJoyCon2ColorPreset", gamepadOptions.switch2ProJoyCon2ColorPreset);
    writeDoc(doc, "switch2ProJoyCon2LeftBodyColor", gamepadOptions.switch2ProJoyCon2LeftBodyColor);
    writeDoc(doc, "switch2ProJoyCon2LeftButtonsColor", gamepadOptions.switch2ProJoyCon2LeftButtonsColor);
    writeDoc(doc, "switch2ProJoyCon2LeftAccentColor", gamepadOptions.switch2ProJoyCon2LeftAccentColor);
    writeDoc(doc, "switch2ProJoyCon2LeftStickColor", gamepadOptions.switch2ProJoyCon2LeftStickColor);
    writeDoc(doc, "switch2ProJoyCon2RightBodyColor", gamepadOptions.switch2ProJoyCon2RightBodyColor);
    writeDoc(doc, "switch2ProJoyCon2RightButtonsColor", gamepadOptions.switch2ProJoyCon2RightButtonsColor);
    writeDoc(doc, "switch2ProJoyCon2RightAccentColor", gamepadOptions.switch2ProJoyCon2RightAccentColor);
    writeDoc(doc, "switch2ProJoyCon2RightStickColor", gamepadOptions.switch2ProJoyCon2RightStickColor);
    writeDoc(doc, "genericDpadMode", gamepadOptions.genericDpadMode);
    writeDoc(doc, "keyboardInterfaceEnabled", gamepadOptions.keyboardInterfaceEnabled);
    writeDoc(doc, "keyboardInterfaceXInputMode", gamepadOptions.keyboardInterfaceXInputMode);
    writeDoc(doc, "usbDescOverride", gamepadOptions.usbDescOverride);
    writeDoc(doc, "usbDescManufacturer", gamepadOptions.usbDescManufacturer);
    writeDoc(doc, "usbDescProduct", gamepadOptions.usbDescProduct);
    writeDoc(doc, "usbDescVersion", gamepadOptions.usbDescVersion);
    writeDoc(doc, "usbOverrideID", gamepadOptions.usbOverrideID);
    writeDoc(doc, "miniMenuGamepadInput", gamepadOptions.miniMenuGamepadInput);
    // Write USB Vendor ID and Product ID as 4 character hex strings with 0 padding
    char usbVendorStr[5];
    snprintf(usbVendorStr, 5, "%04X", (unsigned int)gamepadOptions.usbVendorID);
    writeDoc(doc, "usbVendorID", usbVendorStr);
    char usbProductStr[5];
    snprintf(usbProductStr, 5, "%04X", (unsigned int)gamepadOptions.usbProductID);
    writeDoc(doc, "usbProductID", usbProductStr);
    writeDoc(doc, "fnButtonPin", -1);
    GpioMappingInfo* gpioMappings = Storage::getInstance().getGpioMappings().pins;
    for (unsigned int pin = 0; pin < NUM_BANK0_GPIOS; pin++) {
        if (gpioMappings[pin].action == GpioAction::BUTTON_PRESS_FN) {
            writeDoc(doc, "fnButtonPin", pin);
        }
    }

    HotkeyOptions& hotkeyOptions = Storage::getInstance().getHotkeyOptions();
    load_hotkey(&hotkeyOptions.hotkey01, doc, "hotkey01");
    load_hotkey(&hotkeyOptions.hotkey02, doc, "hotkey02");
    load_hotkey(&hotkeyOptions.hotkey03, doc, "hotkey03");
    load_hotkey(&hotkeyOptions.hotkey04, doc, "hotkey04");
    load_hotkey(&hotkeyOptions.hotkey05, doc, "hotkey05");
    load_hotkey(&hotkeyOptions.hotkey06, doc, "hotkey06");
    load_hotkey(&hotkeyOptions.hotkey07, doc, "hotkey07");
    load_hotkey(&hotkeyOptions.hotkey08, doc, "hotkey08");
    load_hotkey(&hotkeyOptions.hotkey09, doc, "hotkey09");
    load_hotkey(&hotkeyOptions.hotkey10, doc, "hotkey10");
    load_hotkey(&hotkeyOptions.hotkey11, doc, "hotkey11");
    load_hotkey(&hotkeyOptions.hotkey12, doc, "hotkey12");
    load_hotkey(&hotkeyOptions.hotkey13, doc, "hotkey13");
    load_hotkey(&hotkeyOptions.hotkey14, doc, "hotkey14");
    load_hotkey(&hotkeyOptions.hotkey15, doc, "hotkey15");
    load_hotkey(&hotkeyOptions.hotkey16, doc, "hotkey16");

    ForcedSetupOptions& forcedSetupOptions = Storage::getInstance().getForcedSetupOptions();
    writeDoc(doc, "forcedSetupMode", forcedSetupOptions.mode);
    return serialize_json(doc);
}

std::string setLedOptions()
{
    DynamicJsonDocument doc = get_post_data();
    LEDOptions& ledOptions = Storage::getInstance().getLedOptions();

    docToPin(ledOptions.dataPin, doc, "dataPin");
    readDoc(ledOptions.ledFormat, doc, "ledFormat");
    readDoc(ledOptions.turnOffWhenSuspended, doc, "turnOffWhenSuspended");

    readDoc(ledOptions.brightnessMaximum, doc, "brightnessMaximum");
    uint32_t checkedBrightnessMax = std::clamp<uint32_t>(ledOptions.brightnessMaximum, 0, 100);
    ledOptions.brightnessMaximum = int(((float)checkedBrightnessMax * 2.55f) +  + 0.5f); //+0.5 to cause it to round to nearest number
    ledOptions.brightnessMaximum = std::clamp<uint32_t>(ledOptions.brightnessMaximum, 0, 255);

    readDoc(ledOptions.pledType, doc, "pledType");
    if(ledOptions.pledType == PLEDType::PLED_TYPE_PWM)
    {
        docToPin(ledOptions.pledPin1, doc, "pledPin1");
        docToPin(ledOptions.pledPin2, doc, "pledPin2");
        docToPin(ledOptions.pledPin3, doc, "pledPin3");
        docToPin(ledOptions.pledPin4, doc, "pledPin4");
    }
    else
    {
        int32_t resetVal = -1;
        cleanAddonGpioMappings(resetVal, ledOptions.pledPin1);
        cleanAddonGpioMappings(resetVal, ledOptions.pledPin2);
        cleanAddonGpioMappings(resetVal, ledOptions.pledPin3);
        cleanAddonGpioMappings(resetVal, ledOptions.pledPin4);

        ledOptions.pledPin1 = resetVal;
        ledOptions.pledPin2 = resetVal;
        ledOptions.pledPin3 = resetVal;
        ledOptions.pledPin4 = resetVal;
    }
    markAddonGpioMappings();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return serialize_json(doc);
}

std::string getLedOptions()
{
    const size_t capacity = JSON_OBJECT_SIZE(500);
    DynamicJsonDocument doc(capacity);
    const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
    writeDoc(doc, "dataPin", cleanPin(ledOptions.dataPin));
    writeDoc(doc, "ledFormat", ledOptions.ledFormat);
    writeDoc(doc, "turnOffWhenSuspended", ledOptions.turnOffWhenSuspended);

    uint32_t adjustedbrightnessMax = (uint32_t)(((float)ledOptions.brightnessMaximum / 2.55f) + 0.5f); //+0.5 to cause it to round to nearest number
    adjustedbrightnessMax = std::clamp<uint32_t>(adjustedbrightnessMax, 0, 100);
    writeDoc(doc, "brightnessMaximum", adjustedbrightnessMax);

    writeDoc(doc, "pledType", ledOptions.pledType);
    writeDoc(doc, "pledPin1", ledOptions.pledPin1);
    writeDoc(doc, "pledPin2", ledOptions.pledPin2);
    writeDoc(doc, "pledPin3", ledOptions.pledPin3);
    writeDoc(doc, "pledPin4", ledOptions.pledPin4);

    return serialize_json(doc);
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
LightInputSource helperGetLightInputSource(JsonObject& light)
{
    uint8_t source = light["inputSource"].as<uint8_t>();
    if (source == LightInputSource::LightInputSource_HallEffect)
        return LightInputSource::LightInputSource_HallEffect;
    return LightInputSource::LightInputSource_GPIO;
}

// Returns the number of lights read. lightClusterData must have space for FRAME_MAX entries
uint32_t helperGetLightsFromJsonArray(LightCluster* lightClusterData, JsonArray lightsList)
{
    uint32_t lightCount = 0;
    for (JsonObject light : lightsList)
    {
        lightClusterData[lightCount].lightLocationData = light["firstLedIndex"].as<uint8_t>();
        lightClusterData[lightCount].lightLocationData += ((int)light["numLedsOnLight"].as<uint8_t>()) << 8;
        lightClusterData[lightCount].lightLocationData += ((int)light["xCoord"].as<uint8_t>()) << 16;
        lightClusterData[lightCount].lightLocationData += ((int)light["yCoord"].as<uint8_t>()) << 24;
        lightClusterData[lightCount].lightTypeData = light["GPIOPinOrNonButtonIndex"].as<uint8_t>();
        lightClusterData[lightCount].lightTypeData += ((int)light["lightType"].as<uint8_t>()) << 8;
        lightClusterData[lightCount].lightTypeData += ((uint32_t)helperGetLightInputSource(light)) << 16;

        lightCount++;

        if(lightCount >= FRAME_MAX) //100 entries total
            break;
    }
    return lightCount;
}

std::string setLightsDataOptions()
{
    DynamicJsonDocument doc = get_post_data();

    LEDOptions& options = Storage::getInstance().getLedOptions();

    JsonObject docJson = doc.as<JsonObject>();
    JsonObject AnimOptions = docJson["LightData"];
    options.lightClusterDataInitialised = true;
    options.lightClusterData_count = helperGetLightsFromJsonArray(options.lightClusterData, AnimOptions["Lights"]);

    AnimationStation::getInstance().setRestartLeds(true);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    
    return serialize_json(doc);
}

std::string getLightsDataOptions()
{
    DynamicJsonDocument doc(LWIP_HTTPD_POST_MAX_PAYLOAD_LEN);
    const LEDOptions& options = Storage::getInstance().getLedOptions();
    const TurboOptions& turboOptions = Storage::getInstance().getAddonOptions().turboOptions;

    JsonObject LedOptions = doc.createNestedObject("LightData");
    JsonArray lightsList = LedOptions.createNestedArray("Lights");
    for (int lightsIndex = 0; lightsIndex < options.lightClusterData_count; ++lightsIndex)
    {
        JsonObject light = lightsList.createNestedObject();
        light["firstLedIndex"] = options.lightClusterData[lightsIndex].lightLocationData & 0xFF;
        light["numLedsOnLight"] = (options.lightClusterData[lightsIndex].lightLocationData >> 8) & 0xFF;
        light["xCoord"] = (options.lightClusterData[lightsIndex].lightLocationData >> 16) & 0xFF;
        light["yCoord"] = (options.lightClusterData[lightsIndex].lightLocationData >> 24) & 0xFF;
        light["GPIOPinOrNonButtonIndex"] = options.lightClusterData[lightsIndex].lightTypeData & 0xFF;
        light["lightType"] = (options.lightClusterData[lightsIndex].lightTypeData >> 8) & 0xFF;
        light["inputSource"] = (options.lightClusterData[lightsIndex].lightTypeData >> 16) & 0xFF;
    }

    LedOptions["TurboIsRGB"] = turboOptions.turboLedType == PLED_TYPE_RGB ? 1 : 0;
    LedOptions["PLedIsRGB"] = options.pledType == PLED_TYPE_RGB ? 1 : 0;

    return serialize_json(doc);
}

std::string getLightsPresetsByIndex(int presetIdx)
{
    DynamicJsonDocument outDoc(LWIP_HTTPD_POST_MAX_PAYLOAD_LEN);
    bool found = false;

    auto addPreset = [&](const char* name, const unsigned char* data, int32_t dataSize)
    {
        if (strcmp(name, "") != 0) {
            found = true;
            JsonObject preset = outDoc.to<JsonObject>();
            preset["name"] = name;

            JsonObject lightDataObj = preset.createNestedObject("lightData");
            JsonArray lightsList = lightDataObj.createNestedArray("Lights");

            for (int lightsIndex = 0; lightsIndex < dataSize; ++lightsIndex)
            {
                int thisEntryIndex = lightsIndex * LIGHT_DATA_ENTRY_SIZE;
                JsonObject light = lightsList.createNestedObject();
                light["firstLedIndex"] = data[thisEntryIndex];
                light["numLedsOnLight"] = data[thisEntryIndex+1];
                light["xCoord"] = data[thisEntryIndex+2];
                light["yCoord"] = data[thisEntryIndex+3];
                light["GPIOPinOrNonButtonIndex"] = data[thisEntryIndex+4];
                light["lightType"] = data[thisEntryIndex+5];
                light["inputSource"] = (uint8_t)LightDataInputSource(data[thisEntryIndex+5], data[thisEntryIndex+6]);
            }
        }
    };

    if(presetIdx == 0 && strcmp(LIGHT_DATA_NAME_DEFAULT, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_DEFAULT };
        addPreset(LIGHT_DATA_NAME_DEFAULT, lightData, LIGHT_DATA_SIZE_DEFAULT);
    }
    else if(presetIdx == 1 && strcmp(LIGHT_DATA_NAME_1, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_1 };
        addPreset(LIGHT_DATA_NAME_1, lightData, LIGHT_DATA_SIZE_1);
    }
    else if(presetIdx == 2 && strcmp(LIGHT_DATA_NAME_2, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_2 };
        addPreset(LIGHT_DATA_NAME_2, lightData, LIGHT_DATA_SIZE_2);
    }
    else if(presetIdx == 3 && strcmp(LIGHT_DATA_NAME_3, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_3 };
        addPreset(LIGHT_DATA_NAME_3, lightData, LIGHT_DATA_SIZE_3);
    }
    else if(presetIdx == 4 && strcmp(LIGHT_DATA_NAME_4, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_4 };
        addPreset(LIGHT_DATA_NAME_4, lightData, LIGHT_DATA_SIZE_4);
    }
    else if(presetIdx == 5 && strcmp(LIGHT_DATA_NAME_5, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_5 };
        addPreset(LIGHT_DATA_NAME_5, lightData, LIGHT_DATA_SIZE_5);
    }
    else if(presetIdx == 6 && strcmp(LIGHT_DATA_NAME_6, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_6 };
        addPreset(LIGHT_DATA_NAME_6, lightData, LIGHT_DATA_SIZE_6);
    }
    else if(presetIdx == 7 && strcmp(LIGHT_DATA_NAME_7, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_7 };
        addPreset(LIGHT_DATA_NAME_7, lightData, LIGHT_DATA_SIZE_7);
    }

    if (!found) {
        DynamicJsonDocument emptyDoc(16);
        emptyDoc.to<JsonObject>();
        return serialize_json(emptyDoc);
    }

    return serialize_json(outDoc);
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
    // A preset is an object of name and lightData, lightData holds the Lights array,
    // and each light is an object of seven values
    auto presetCapacity = [](const char* name, int32_t dataSize) -> size_t
    {
        if (strcmp(name, "") == 0)
            return 0;
        return JSON_OBJECT_SIZE(2) + JSON_OBJECT_SIZE(1) + JSON_ARRAY_SIZE(dataSize) + dataSize * JSON_OBJECT_SIZE(7);
    };
    // One slot per preset in the outer array, for the default preset and presets 1 to 7
    const size_t capacity = JSON_ARRAY_SIZE(8)
        + presetCapacity(LIGHT_DATA_NAME_DEFAULT, LIGHT_DATA_SIZE_DEFAULT)
        + presetCapacity(LIGHT_DATA_NAME_1, LIGHT_DATA_SIZE_1)
        + presetCapacity(LIGHT_DATA_NAME_2, LIGHT_DATA_SIZE_2)
        + presetCapacity(LIGHT_DATA_NAME_3, LIGHT_DATA_SIZE_3)
        + presetCapacity(LIGHT_DATA_NAME_4, LIGHT_DATA_SIZE_4)
        + presetCapacity(LIGHT_DATA_NAME_5, LIGHT_DATA_SIZE_5)
        + presetCapacity(LIGHT_DATA_NAME_6, LIGHT_DATA_SIZE_6)
        + presetCapacity(LIGHT_DATA_NAME_7, LIGHT_DATA_SIZE_7);
    // At most the 32 KB this reply used before, so larger presets are cut short as they were
    DynamicJsonDocument outDoc(std::min(capacity, (size_t)(1024 * 32)));
    JsonArray presetsArray = outDoc.to<JsonArray>();

    auto addPreset = [&](const char* name, const unsigned char* data, int32_t dataSize)
    {
        if (strcmp(name, "") != 0) {
            JsonObject preset = presetsArray.createNestedObject();
            preset["name"] = name;

            JsonObject lightDataObj = preset.createNestedObject("lightData");
            JsonArray lightsList = lightDataObj.createNestedArray("Lights");

            for (int lightsIndex = 0; lightsIndex < dataSize; ++lightsIndex)
            {
                int thisEntryIndex = lightsIndex * LIGHT_DATA_ENTRY_SIZE;
                JsonObject light = lightsList.createNestedObject();
                light["firstLedIndex"] = data[thisEntryIndex];
                light["numLedsOnLight"] = data[thisEntryIndex+1];
                light["xCoord"] = data[thisEntryIndex+2];
                light["yCoord"] = data[thisEntryIndex+3];
                light["GPIOPinOrNonButtonIndex"] = data[thisEntryIndex+4];
                light["lightType"] = data[thisEntryIndex+5];
                light["inputSource"] = (uint8_t)LightDataInputSource(data[thisEntryIndex+5], data[thisEntryIndex+6]);
            }
        }
    };

    if(strcmp(LIGHT_DATA_NAME_DEFAULT, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_DEFAULT };
        addPreset(LIGHT_DATA_NAME_DEFAULT, lightData, LIGHT_DATA_SIZE_DEFAULT);
    }
    if(strcmp(LIGHT_DATA_NAME_1, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_1 };
        addPreset(LIGHT_DATA_NAME_1, lightData, LIGHT_DATA_SIZE_1);
    }
    if(strcmp(LIGHT_DATA_NAME_2, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_2 };
        addPreset(LIGHT_DATA_NAME_2, lightData, LIGHT_DATA_SIZE_2);
    }
    if(strcmp(LIGHT_DATA_NAME_3, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_3 };
        addPreset(LIGHT_DATA_NAME_3, lightData, LIGHT_DATA_SIZE_3);
    }
    if(strcmp(LIGHT_DATA_NAME_4, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_4 };
        addPreset(LIGHT_DATA_NAME_4, lightData, LIGHT_DATA_SIZE_4);
    }
    if(strcmp(LIGHT_DATA_NAME_5, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_5 };
        addPreset(LIGHT_DATA_NAME_5, lightData, LIGHT_DATA_SIZE_5);
    }
    if(strcmp(LIGHT_DATA_NAME_6, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_6 };
        addPreset(LIGHT_DATA_NAME_6, lightData, LIGHT_DATA_SIZE_6);
    }
    if(strcmp(LIGHT_DATA_NAME_7, "") != 0) {
        const unsigned char lightData[] = { LIGHT_DATA_7 };
        addPreset(LIGHT_DATA_NAME_7, lightData, LIGHT_DATA_SIZE_7);
    }

    return serialize_json(outDoc);
}

std::string setLightsToDefault()
{
    DynamicJsonDocument doc = get_post_data();
    AnimationStation & AnimStation = AnimationStation::getInstance();

    JsonObject docJson = doc.as<JsonObject>();
    const char*  resetName = docJson["ResetName"];

    if(strcmp(resetName, LIGHT_DATA_NAME_DEFAULT) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_DEFAULT };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }
    else if(strcmp(resetName, LIGHT_DATA_NAME_1) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_1 };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }
    else if(strcmp(resetName, LIGHT_DATA_NAME_2) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_2 };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }
    else if(strcmp(resetName, LIGHT_DATA_NAME_3) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_3 };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }
    else if(strcmp(resetName, LIGHT_DATA_NAME_4) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_4 };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }
    else if(strcmp(resetName, LIGHT_DATA_NAME_5) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_5 };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }
    else if(strcmp(resetName, LIGHT_DATA_NAME_6) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_6 };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }
    else if(strcmp(resetName, LIGHT_DATA_NAME_7) == 0)
    {
        const unsigned char lightData[] = { LIGHT_DATA_7 };
        AnimStation.AssignLedPreset(lightData, sizeof(lightData));
    }

    //AnimStation.setRestartLeds(true);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

void helperGetProfileFromJsonObject(AnimationProfile* Profile, JsonObject* JsonData)
{
    Profile->bEnabled = (*JsonData)["bEnabled"].as<bool>();
    Profile->baseNonPressedEffect = (AnimationNonPressedEffects)((*JsonData)["baseNonPressedEffect"].as<uint32_t>());
    Profile->basePressedEffect = (AnimationPressedEffects)((*JsonData)["basePressedEffect"].as<uint32_t>());
    Profile->baseCaseEffect = (AnimationNonPressedEffects)((*JsonData)["baseCaseEffect"].as<uint32_t>());
    Profile->buttonPressHoldTimeInMs = (*JsonData)["buttonPressHoldTimeInMs"].as<uint32_t>();
    Profile->buttonPressFadeOutTimeInMs = (*JsonData)["buttonPressFadeOutTimeInMs"].as<uint32_t>();
    Profile->nonPressedSpecialColor = (*JsonData)["nonPressedSpecialColor"].as<uint32_t>();
    Profile->bUseCaseLightsInPressedAnimations = (*JsonData)["bUseCaseLightsInPressedAnimations"].as<bool>();
    Profile->pressedSpecialColor = (*JsonData)["pressedSpecialColor"].as<uint32_t>();
    Profile->caseSpecialColor = (*JsonData)["caseSpecialColor"].as<uint32_t>();
    Profile->baseCycleTime = (*JsonData)["baseCycleTime"].as<uint32_t>() - 1;
    Profile->basePressedCycleTime = (*JsonData)["basePressedCycleTime"].as<uint32_t>() - 1;
    Profile->baseCaseCycleTime = (*JsonData)["baseCaseCycleTime"].as<uint32_t>() - 1;
    Profile->effectContextParam = (*JsonData)["nonPressedContextParam"].as<uint32_t>() & 0xFF;
    Profile->effectContextParam += ((*JsonData)["pressedContextParam"].as<uint32_t>() & 0xFF) << 8;
    Profile->effectContextParam += ((*JsonData)["caseContextParam"].as<uint32_t>() & 0xFF) << 16;
    Profile->bNonPressedSpecialColorIsRainbow = (*JsonData)["bNonPressedSpecialColorIsRainbow"].as<bool>();
    Profile->bPressedSpecialColorIsRainbow = (*JsonData)["bPressedSpecialColorIsRainbow"].as<bool>();
    Profile->bCaseSpecialColorIsRainbow = (*JsonData)["bCaseSpecialColorIsRainbow"].as<bool>();

    JsonArray notPressedStaticColorsList = (*JsonData)["notPressedStaticColors"];
    JsonArray pressedStaticColorsList = (*JsonData)["pressedStaticColors"];
    JsonArray nonButtonStaticColorsList = (*JsonData)["nonButtonStaticColors"];

    memset(Profile->notPressedStaticColors.bytes, 0, NUM_BANK0_GPIOS);
    memset(Profile->pressedStaticColors.bytes, 0, NUM_BANK0_GPIOS);
    memset(Profile->nonButtonStaticColors.bytes, 0, MAX_NON_BUTTON_LIGHT_COLOR_INDEXES);

    for(uint32_t i = 0; i < NUM_BANK0_GPIOS; i++){
        Profile->notPressedStaticColors.bytes[i] = notPressedStaticColorsList[i].as<uint32_t>() & 0xFF;
        Profile->pressedStaticColors.bytes[i] = pressedStaticColorsList[i].as<uint32_t>() & 0xFF;
    }
    Profile->notPressedStaticColors.size = NUM_BANK0_GPIOS;
    Profile->pressedStaticColors.size = NUM_BANK0_GPIOS;
    for(uint32_t i = 0; i < MAX_NON_BUTTON_LIGHT_COLOR_INDEXES; i++){
        Profile->nonButtonStaticColors.bytes[i] = nonButtonStaticColorsList[i].as<uint32_t>() & 0xFF;
    }
    Profile->nonButtonStaticColors.size = MAX_NON_BUTTON_LIGHT_COLOR_INDEXES;

    // Older UIs and exports omit these
    if ((*JsonData).containsKey("extNotPressedStaticColors") && (*JsonData).containsKey("extPressedStaticColors")) {
        JsonArray extNotPressedStaticColorsList = (*JsonData)["extNotPressedStaticColors"];
        JsonArray extPressedStaticColorsList = (*JsonData)["extPressedStaticColors"];
        for(uint32_t i = 0; i < MAX_EXT_INPUT_LIGHT_COLOR_INDEXES; i++){
            Profile->extNotPressedStaticColors.bytes[i] = extNotPressedStaticColorsList[i].as<uint32_t>() & 0xFF;
            Profile->extPressedStaticColors.bytes[i] = extPressedStaticColorsList[i].as<uint32_t>() & 0xFF;
        }
        Profile->extNotPressedStaticColors.size = MAX_EXT_INPUT_LIGHT_COLOR_INDEXES;
        Profile->extPressedStaticColors.size = MAX_EXT_INPUT_LIGHT_COLOR_INDEXES;
        Profile->has_extNotPressedStaticColors = true;
        Profile->has_extPressedStaticColors = true;
    }
}

// Fix issue here
std::string setAnimationButtonTestMode()
{
    AnimationStation & AnimStation = AnimationStation::getInstance();
    DynamicJsonDocument doc = get_post_data();

    JsonObject docJson = doc.as<JsonObject>();
    JsonObject testOptions = docJson["TestData"];

    AnimationStationTestMode testMode = (AnimationStationTestMode)(testOptions["testMode"].as<uint32_t>());

    //Get current max brightness
    const LEDOptions& ledOptions = Storage::getInstance().getLedOptions();
    uint32_t overrideMaxBrightness = ledOptions.brightnessMaximum;
    AnimationOptions& animOptions = Storage::getInstance().getAnimationOptions();
    uint32_t overrideBrightness = animOptions.brightness;

    AnimationProfile testAnimProfile = AnimationProfile_init_zero;
    if(testMode == AnimationStationTestMode::AnimationStation_TestModeProfilePreview)
    {
        JsonObject testProfile = testOptions["testProfile"];
        helperGetProfileFromJsonObject(&testAnimProfile, &testProfile);

        //Allow instant testing of max brightness or brightness changes without saving
        uint32_t checkedBrightnessMax = std::clamp<uint32_t>(testOptions["overrideMaxBrightness"].as<uint8_t>(), 0, 100);
        overrideMaxBrightness = int(((float)checkedBrightnessMax * 2.55f) +  + 0.5f); //+0.5 to cause it to round to nearest number
        overrideMaxBrightness = std::clamp<uint32_t>(overrideMaxBrightness, 0, 255);
        overrideBrightness = std::clamp<uint32_t>(testOptions["overrideBrightness"].as<uint8_t>(), 0, AnimStation.getBrightnessSteps());

        //Allow instant testing of custom colors without saving
        JsonArray customColorsList = testOptions["overrideCustomColors"];
        for(unsigned int customColorsIndex = 0; customColorsIndex < customColorsList.size(); ++customColorsIndex) {
            AnimStation.SetTestCustomColor(customColorsIndex, customColorsList[customColorsIndex].as<uint32_t>());
        }
    }

    AnimStation.SetTestMode(testMode, &testAnimProfile, overrideBrightness, overrideMaxBrightness);

    return serialize_json(doc);
}

std::string setAnimationButtonTestState()
{
    AnimationStation & AnimStation = AnimationStation::getInstance();
    DynamicJsonDocument doc = get_post_data();

    JsonObject docJson = doc.as<JsonObject>();
    JsonObject testOptions = docJson["TestLight"];
    int testButton = testOptions["testID"].as<uint32_t>();
    bool testIsNonButtonLight = testOptions["testIsNonButtonLight"].as<bool>();
    LightInputSource testSource = helperGetLightInputSource(testOptions);

    AnimStation.SetTestPinState(testButton, testIsNonButtonLight, testSource);

    return serialize_json(doc);
}

// Preview the lights and color format without saving them
std::string setAnimationButtonTestLights()
{
    AnimationStation & AnimStation = AnimationStation::getInstance();
    DynamicJsonDocument doc = get_post_data();

    JsonObject docJson = doc.as<JsonObject>();
    JsonObject testOptions = docJson["TestLights"];

    uint32_t lightCount = helperGetLightsFromJsonArray(AnimStation.GetTestLights(), testOptions["Lights"]);
    AnimStation.SetTestLights(lightCount, static_cast<LEDFormat>(testOptions["ledFormat"].as<uint32_t>()));

    // Returning the lights as well could use up the board's memory
    return "{\"success\":true}";
}

std::string clearAnimationButtonTestMode()
{
    AnimationStation & AnimStation = AnimationStation::getInstance();
    DynamicJsonDocument doc = get_post_data();

    AnimStation.ClearTestMode();

    return serialize_json(doc);
}

std::string setAnimationProtoOptions()
{
    DynamicJsonDocument doc = get_post_data();

    AnimationOptions& options = Storage::getInstance().getAnimationOptions();
    AnimationStation& AnimStation = AnimationStation::getInstance();

    JsonObject docJson = doc.as<JsonObject>();
    JsonObject AnimOptions = docJson["AnimationOptions"];

    options.brightness = AnimOptions["brightness"].as<uint32_t>();
    options.brightness = std::clamp<uint32_t>(options.brightness, 0, AnimStation.getBrightnessSteps());
    options.autoDisableTime = AnimOptions["idletimeout"].as<uint32_t>() * 1000;
    const int32_t baseProfileIndex = AnimOptions["baseProfileIndex"] | -1;
    options.baseProfileIndex = (baseProfileIndex >= -1 && baseProfileIndex < MAX_ANIMATION_PROFILES) ? baseProfileIndex : -1;
    AnimStation.SetSavedMode(options.baseProfileIndex);
    JsonArray customColorsList = AnimOptions["customColors"];
    options.customColors_count = std::min(customColorsList.size(), (size_t)MAX_CUSTOM_COLORS);
    for(unsigned int customColorsIndex = 0; customColorsIndex < options.customColors_count; ++customColorsIndex) {
        options.customColors[customColorsIndex] = customColorsList[customColorsIndex].as<uint32_t>();
    }

    JsonArray profilesList = AnimOptions["profiles"];
    int profilesIndex = 0;
    for (JsonObject profile : profilesList) {
        helperGetProfileFromJsonObject(&(options.profiles[profilesIndex]), &profile);

        profilesIndex = profilesIndex + 1;
        if (profilesIndex >= MAX_ANIMATION_PROFILES)
            break;
    }

    AnimStation.setRestartLeds(true);

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return serialize_json(doc);
}

std::string getAnimationProtoOptions()
{
    DynamicJsonDocument doc(LWIP_HTTPD_POST_MAX_PAYLOAD_LEN);
    const AnimationOptions& options = Storage::getInstance().getAnimationOptions();
    AnimationStation& AnimStation = AnimationStation::getInstance();

    uint32_t checkedBrightness = std::clamp<uint32_t>(options.brightness, 0, AnimStation.getBrightnessSteps());

    JsonObject AnimOptions = doc.createNestedObject("AnimationOptions");
    AnimOptions["brightness"] = checkedBrightness;
    AnimOptions["baseProfileIndex"] = AnimStation.GetSavedMode();
    AnimOptions["idletimeout"] = (options.autoDisableTime / 1000);
    JsonArray customColorsList = AnimOptions.createNestedArray("customColors");
    for (int customColorsIndex = 0; customColorsIndex < options.customColors_count; ++customColorsIndex)
    {
        customColorsList.add(options.customColors[customColorsIndex]);
    }

    JsonArray profileList = AnimOptions.createNestedArray("profiles");
    for (int profilesIndex = 0; profilesIndex < MAX_ANIMATION_PROFILES; profilesIndex++)
    {
        JsonObject profile = profileList.createNestedObject();
        profile["bEnabled"] = options.profiles[profilesIndex].bEnabled ? 1 : 0;
        profile["baseNonPressedEffect"] = options.profiles[profilesIndex].baseNonPressedEffect;
        profile["basePressedEffect"] = options.profiles[profilesIndex].basePressedEffect;
        profile["buttonPressHoldTimeInMs"] = options.profiles[profilesIndex].buttonPressHoldTimeInMs;
        profile["buttonPressFadeOutTimeInMs"] = options.profiles[profilesIndex].buttonPressFadeOutTimeInMs;
        profile["nonPressedSpecialColor"] = options.profiles[profilesIndex].nonPressedSpecialColor;
        profile["bUseCaseLightsInPressedAnimations"] = options.profiles[profilesIndex].bUseCaseLightsInPressedAnimations ? 1 : 0;
        profile["baseCaseEffect"] = options.profiles[profilesIndex].baseCaseEffect;
        profile["pressedSpecialColor"] = options.profiles[profilesIndex].pressedSpecialColor;
        profile["caseSpecialColor"] = options.profiles[profilesIndex].caseSpecialColor;

        profile["baseCycleTime"] = options.profiles[profilesIndex].baseCycleTime + 1;
        profile["basePressedCycleTime"] = options.profiles[profilesIndex].basePressedCycleTime + 1;
        profile["baseCaseCycleTime"] = options.profiles[profilesIndex].baseCaseCycleTime + 1;

        profile["bNonPressedSpecialColorIsRainbow"] = options.profiles[profilesIndex].bNonPressedSpecialColorIsRainbow ? 1 : 0;
        profile["bPressedSpecialColorIsRainbow"] = options.profiles[profilesIndex].bPressedSpecialColorIsRainbow ? 1 : 0;
        profile["bCaseSpecialColorIsRainbow"] = options.profiles[profilesIndex].bCaseSpecialColorIsRainbow ? 1 : 0;

        profile["nonPressedContextParam"] = options.profiles[profilesIndex].effectContextParam & 0xFF;
        profile["pressedContextParam"] = (options.profiles[profilesIndex].effectContextParam >> 8) & 0xFF;
        profile["caseContextParam"] = (options.profiles[profilesIndex].effectContextParam >> 16) & 0xFF;

        JsonArray notPressedStaticColorsList = profile.createNestedArray("notPressedStaticColors");
        JsonArray pressedStaticColorsList = profile.createNestedArray("pressedStaticColors");
        JsonArray nonButtonStaticColorsList = profile.createNestedArray("nonButtonStaticColors");
        for (unsigned int index = 0; index < NUM_BANK0_GPIOS; index++ ) {
            notPressedStaticColorsList.add(options.profiles[profilesIndex].notPressedStaticColors.bytes[index]);
            pressedStaticColorsList.add(options.profiles[profilesIndex].pressedStaticColors.bytes[index]);
        }
        
        for (unsigned int index = 0; index < MAX_NON_BUTTON_LIGHT_COLOR_INDEXES; index++) {
            nonButtonStaticColorsList.add(options.profiles[profilesIndex].nonButtonStaticColors.bytes[index]);
        }

        JsonArray extNotPressedStaticColorsList = profile.createNestedArray("extNotPressedStaticColors");
        JsonArray extPressedStaticColorsList = profile.createNestedArray("extPressedStaticColors");
        for (unsigned int index = 0; index < MAX_EXT_INPUT_LIGHT_COLOR_INDEXES; index++) {
            extNotPressedStaticColorsList.add(options.profiles[profilesIndex].extNotPressedStaticColors.bytes[index]);
            extPressedStaticColorsList.add(options.profiles[profilesIndex].extPressedStaticColors.bytes[index]);
        }
    }

    return serialize_json(doc);
}

std::string setPinMappings()
{
    DynamicJsonDocument doc = get_post_data();

    GpioMappings& gpioMappings = Storage::getInstance().getGpioMappings();

    char pinName[6];
    for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
        snprintf(pinName, 6, "pin%02d", (int)pin);
        // setting a pin shouldn't change a new existing addon/reserved pin
        if (gpioMappings.pins[pin].action != GpioAction::RESERVED &&
                gpioMappings.pins[pin].action != GpioAction::ASSIGNED_TO_ADDON &&
                (GpioAction)doc[pinName]["action"] != GpioAction::RESERVED &&
                (GpioAction)doc[pinName]["action"] != GpioAction::ASSIGNED_TO_ADDON) {
            gpioMappings.pins[pin].action = (GpioAction)doc[pinName]["action"];
            gpioMappings.pins[pin].customButtonMask = (uint32_t)doc[pinName]["customButtonMask"];
            gpioMappings.pins[pin].customDpadMask = (uint8_t)doc[pinName]["customDpadMask"];
        }
    }
    size_t profileLabelSize = sizeof(gpioMappings.profileLabel);
    strncpy(gpioMappings.profileLabel, doc["profileLabel"] | "", profileLabelSize - 1);
    gpioMappings.profileLabel[profileLabelSize - 1] = '\0';
    gpioMappings.enabled = doc["enabled"];
    readInvertedPins(gpioMappings, doc.as<JsonVariantConst>());
    readProfileSOCD(gpioMappings, doc.as<JsonVariantConst>());

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

std::string getPinMappings()
{
    const size_t capacity = JSON_OBJECT_SIZE(500);
    DynamicJsonDocument doc(capacity);

    GpioMappings& gpioMappings = Storage::getInstance().getGpioMappings();

    const auto writePinDoc = [&](const char* key, const GpioMappingInfo& value) -> void
    {
        writeDoc(doc, key, "action", value.action);
        writeDoc(doc, key, "customButtonMask", value.customButtonMask);
        writeDoc(doc, key, "customDpadMask", value.customDpadMask);
    };

    writePinDoc("pin00", gpioMappings.pins[0]);
    writePinDoc("pin01", gpioMappings.pins[1]);
    writePinDoc("pin02", gpioMappings.pins[2]);
    writePinDoc("pin03", gpioMappings.pins[3]);
    writePinDoc("pin04", gpioMappings.pins[4]);
    writePinDoc("pin05", gpioMappings.pins[5]);
    writePinDoc("pin06", gpioMappings.pins[6]);
    writePinDoc("pin07", gpioMappings.pins[7]);
    writePinDoc("pin08", gpioMappings.pins[8]);
    writePinDoc("pin09", gpioMappings.pins[9]);
    writePinDoc("pin10", gpioMappings.pins[10]);
    writePinDoc("pin11", gpioMappings.pins[11]);
    writePinDoc("pin12", gpioMappings.pins[12]);
    writePinDoc("pin13", gpioMappings.pins[13]);
    writePinDoc("pin14", gpioMappings.pins[14]);
    writePinDoc("pin15", gpioMappings.pins[15]);
    writePinDoc("pin16", gpioMappings.pins[16]);
    writePinDoc("pin17", gpioMappings.pins[17]);
    writePinDoc("pin18", gpioMappings.pins[18]);
    writePinDoc("pin19", gpioMappings.pins[19]);
    writePinDoc("pin20", gpioMappings.pins[20]);
    writePinDoc("pin21", gpioMappings.pins[21]);
    writePinDoc("pin22", gpioMappings.pins[22]);
    writePinDoc("pin23", gpioMappings.pins[23]);
    writePinDoc("pin24", gpioMappings.pins[24]);
    writePinDoc("pin25", gpioMappings.pins[25]);
    writePinDoc("pin26", gpioMappings.pins[26]);
    writePinDoc("pin27", gpioMappings.pins[27]);
    writePinDoc("pin28", gpioMappings.pins[28]);
    writePinDoc("pin29", gpioMappings.pins[29]);
#if NUM_BANK0_GPIOS > 32
    writePinDoc("pin30", gpioMappings.pins[30]);
    writePinDoc("pin31", gpioMappings.pins[31]);
    writePinDoc("pin32", gpioMappings.pins[32]);
    writePinDoc("pin33", gpioMappings.pins[33]);
    writePinDoc("pin34", gpioMappings.pins[34]);
    writePinDoc("pin35", gpioMappings.pins[35]);
    writePinDoc("pin36", gpioMappings.pins[36]);
    writePinDoc("pin37", gpioMappings.pins[37]);
    writePinDoc("pin38", gpioMappings.pins[38]);
    writePinDoc("pin39", gpioMappings.pins[39]);
    writePinDoc("pin40", gpioMappings.pins[40]);
    writePinDoc("pin41", gpioMappings.pins[41]);
    writePinDoc("pin42", gpioMappings.pins[42]);
    writePinDoc("pin43", gpioMappings.pins[43]);
    writePinDoc("pin44", gpioMappings.pins[44]);
    writePinDoc("pin45", gpioMappings.pins[45]);
    writePinDoc("pin46", gpioMappings.pins[46]);
    writePinDoc("pin47", gpioMappings.pins[47]);
#endif

    writeDoc(doc, "profileLabel", gpioMappings.profileLabel);
    doc["enabled"] = gpioMappings.enabled;
    writeInvertedPins(doc.as<JsonVariant>(), gpioMappings);
    writeProfileSOCD(doc.as<JsonVariant>(), gpioMappings);

    return serialize_json(doc);
}

std::string getBootModeOptions() {
	const size_t capacity = JSON_OBJECT_SIZE(100);
	DynamicJsonDocument doc(capacity);

	BootModeOptions& bootModeOptions = Storage::getInstance().getBootModeOptions();
	auto &mappings = bootModeOptions.inputModeMappings;

	writeDoc(doc, "enabled", bootModeOptions.enabled);
	writeDoc(doc, "webConfigPinMask", bootModeOptions.webConfigPinMask);
	writeDoc(doc, "usbModePinMask", bootModeOptions.usbModePinMask);

	if (bootModeOptions.inputModeMappings_count == 0) {
        doc.createNestedArray("inputModeMappings");
    }
	for (int i = 0; i < bootModeOptions.inputModeMappings_count; i++) {
		writeDoc(doc, "inputModeMappings", i, "pinMask", mappings[i].pinMask);
		writeDoc(doc, "inputModeMappings", i, "inputMode", mappings[i].inputMode);
		writeDoc(doc, "inputModeMappings", i, "profileNumber", mappings[i].profileNumber);
	}

	return serialize_json(doc);
}

std::string setBootModeOptions() {
	BootModeOptions& bootModeOptions = Storage::getInstance().getBootModeOptions();

	DynamicJsonDocument doc = get_post_data();
    JsonObject options = doc.as<JsonObject>();

	bootModeOptions.enabled = options["enabled"].as<bool>();
	const int64_t webConfigPinMask = options["webConfigPinMask"] | int64_t{0};
	const int64_t usbModePinMask = options["usbModePinMask"] | int64_t{0};
	bootModeOptions.webConfigPinMask = webConfigPinMask > 0 ? webConfigPinMask : 0;
	bootModeOptions.usbModePinMask = usbModePinMask > 0 ? usbModePinMask : 0;

    JsonArray mappings = options["inputModeMappings"];

    size_t i = 0;
    for (JsonObject mapping : mappings) {
		bootModeOptions.inputModeMappings[i].pinMask = mapping["pinMask"] | int64_t{-1};
		bootModeOptions.inputModeMappings[i].inputMode = mapping["inputMode"].as<InputMode>();
		bootModeOptions.inputModeMappings[i].profileNumber = mapping["profileNumber"].as<uint32_t>();
		if (++i >= MAX_MAPPED_INPUT_MODES) {
			break;
		}
	}
	bootModeOptions.inputModeMappings_count = i;

	EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
	return serialize_json(doc);
}

static const std::pair<const char*, uint8_t KeyboardMapping::*> keyboardMappingFields[] = {
    { "Up", &KeyboardMapping::keyDpadUp },
    { "Down", &KeyboardMapping::keyDpadDown },
    { "Left", &KeyboardMapping::keyDpadLeft },
    { "Right", &KeyboardMapping::keyDpadRight },
    { "B1", &KeyboardMapping::keyButtonB1 },
    { "B2", &KeyboardMapping::keyButtonB2 },
    { "B3", &KeyboardMapping::keyButtonB3 },
    { "B4", &KeyboardMapping::keyButtonB4 },
    { "L1", &KeyboardMapping::keyButtonL1 },
    { "R1", &KeyboardMapping::keyButtonR1 },
    { "L2", &KeyboardMapping::keyButtonL2 },
    { "R2", &KeyboardMapping::keyButtonR2 },
    { "S1", &KeyboardMapping::keyButtonS1 },
    { "S2", &KeyboardMapping::keyButtonS2 },
    { "L3", &KeyboardMapping::keyButtonL3 },
    { "R3", &KeyboardMapping::keyButtonR3 },
    { "A1", &KeyboardMapping::keyButtonA1 },
    { "A2", &KeyboardMapping::keyButtonA2 },
    { "A3", &KeyboardMapping::keyButtonA3 },
    { "A4", &KeyboardMapping::keyButtonA4 },
    { "E1", &KeyboardMapping::keyButtonE1 },
    { "E2", &KeyboardMapping::keyButtonE2 },
    { "E3", &KeyboardMapping::keyButtonE3 },
    { "E4", &KeyboardMapping::keyButtonE4 },
    { "E5", &KeyboardMapping::keyButtonE5 },
    { "E6", &KeyboardMapping::keyButtonE6 },
    { "E7", &KeyboardMapping::keyButtonE7 },
    { "E8", &KeyboardMapping::keyButtonE8 },
    { "E9", &KeyboardMapping::keyButtonE9 },
    { "E10", &KeyboardMapping::keyButtonE10 },
    { "E11", &KeyboardMapping::keyButtonE11 },
    { "E12", &KeyboardMapping::keyButtonE12 },
};

// A mapping with no keyboardButtonMask, as in an older backup, leaves the mask as it is
static void readKeyboardMapping(KeyboardMapping& mapping, uint32_t& buttonMask, JsonVariantConst json)
{
    for (const auto& [key, field] : keyboardMappingFields)
        mapping.*field = json[key];
    if (!json["keyboardButtonMask"].isNull())
        buttonMask = json["keyboardButtonMask"];
}

static void writeKeyboardMapping(JsonObject json, const KeyboardMapping& mapping, uint32_t buttonMask)
{
    for (const auto& [key, field] : keyboardMappingFields)
        json[key] = mapping.*field;
    json["keyboardButtonMask"] = buttonMask;
}

std::string setKeyMappings()
{
    DynamicJsonDocument doc = get_post_data();
    readKeyboardMapping(Storage::getInstance().getKeyboardMapping(),
        Storage::getInstance().getGpioMappings().keyboardButtonMask, doc.as<JsonVariantConst>());

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

std::string getKeyMappings()
{
    DynamicJsonDocument doc(JSON_OBJECT_SIZE(std::size(keyboardMappingFields) + 1));
    writeKeyboardMapping(doc.to<JsonObject>(), Storage::getInstance().getKeyboardMapping(),
        Storage::getInstance().getGpioMappings().keyboardButtonMask);

    return serialize_json(doc);
}

std::string setProfileKeyMappings()
{
    DynamicJsonDocument doc = get_post_data();
    ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();

    pb_size_t index = 0;
    for (JsonVariantConst mapping : doc["profiles"].as<JsonArrayConst>()) {
        if (index >= profileOptions.gpioMappingsSets_count) break;
        GpioMappings& profile = profileOptions.gpioMappingsSets[index++];
        readKeyboardMapping(profile.keyboardMapping, profile.keyboardButtonMask, mapping);
    }

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

std::string getProfileKeyMappings()
{
    const ProfileOptions& profileOptions = Storage::getInstance().getProfileOptions();
    DynamicJsonDocument doc(JSON_OBJECT_SIZE(1) + JSON_ARRAY_SIZE(profileOptions.gpioMappingsSets_count)
        + profileOptions.gpioMappingsSets_count * JSON_OBJECT_SIZE(std::size(keyboardMappingFields) + 1));

    JsonArray profiles = doc.createNestedArray("profiles");
    for (pb_size_t i = 0; i < profileOptions.gpioMappingsSets_count; i++) {
        const GpioMappings& profile = profileOptions.gpioMappingsSets[i];
        writeKeyboardMapping(profiles.createNestedObject(), profile.keyboardMapping, profile.keyboardButtonMask);
    }

    return serialize_json(doc);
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

std::string getExpansionPins()
{
    const size_t capacity = JSON_OBJECT_SIZE(100);
    DynamicJsonDocument doc(capacity);
    GpioMappingInfo* gpioMappings = Storage::getInstance().getAddonOptions().pcf8575Options.pins;
    writeDoc(doc, "pins", "pcf8575", 0, "pin00", "option", gpioMappings[0].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin00", "direction", gpioMappings[0].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin01", "option", gpioMappings[1].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin01", "direction", gpioMappings[1].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin02", "option", gpioMappings[2].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin02", "direction", gpioMappings[2].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin03", "option", gpioMappings[3].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin03", "direction", gpioMappings[3].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin04", "option", gpioMappings[4].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin04", "direction", gpioMappings[4].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin05", "option", gpioMappings[5].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin05", "direction", gpioMappings[5].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin06", "option", gpioMappings[6].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin06", "direction", gpioMappings[6].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin07", "option", gpioMappings[7].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin07", "direction", gpioMappings[7].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin08", "option", gpioMappings[8].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin08", "direction", gpioMappings[8].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin09", "option", gpioMappings[9].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin09", "direction", gpioMappings[9].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin10", "option", gpioMappings[10].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin10", "direction", gpioMappings[10].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin11", "option", gpioMappings[11].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin11", "direction", gpioMappings[11].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin12", "option", gpioMappings[12].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin12", "direction", gpioMappings[12].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin13", "option", gpioMappings[13].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin13", "direction", gpioMappings[13].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin14", "option", gpioMappings[14].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin14", "direction", gpioMappings[14].direction);
    writeDoc(doc, "pins", "pcf8575", 0, "pin15", "option", gpioMappings[15].action);
    writeDoc(doc, "pins", "pcf8575", 0, "pin15", "direction", gpioMappings[15].direction);
    return serialize_json(doc);
}

std::string setExpansionPins()
{
    DynamicJsonDocument doc = get_post_data();

    GpioMappingInfo* gpioMappings = Storage::getInstance().getAddonOptions().pcf8575Options.pins;

    char pinName[6];
    for (uint16_t pin = 0; pin < 16; pin++) {
        snprintf(pinName, 6, "pin%0*d", 2, pin);
        // setting a pin shouldn't change a new existing addon/reserved pin
        if (gpioMappings[pin].action != GpioAction::RESERVED &&
                gpioMappings[pin].action != GpioAction::ASSIGNED_TO_ADDON &&
                (GpioAction)doc["pins"]["pcf8575"][0][pinName]["option"] != GpioAction::RESERVED &&
                (GpioAction)doc["pins"]["pcf8575"][0][pinName]["option"] != GpioAction::ASSIGNED_TO_ADDON) {
            gpioMappings[pin].action = (GpioAction)doc["pins"]["pcf8575"][0][pinName]["option"];
            gpioMappings[pin].direction = (GpioDirection)doc["pins"]["pcf8575"][0][pinName]["direction"];
        }
    }
    Storage::getInstance().getAddonOptions().pcf8575Options.pins_count = 16;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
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
std::string setHETriggerOptions()
{
    DynamicJsonDocument doc = get_post_data();
    calibrationMuxChannels = doc["muxChannels"];
    calibrationSeparateSelectPins = doc["separateSelectPins"];
    static const char* selectPinKeys[4] = { "selectPin0", "selectPin1", "selectPin2", "selectPin3" };
    for (int i = 0; i < 4; i++) {
        for (int b = 0; b < 4; b++) {
            calibrationSelectPins[i][b] = doc["muxes"][i][selectPinKeys[b]] | -1;
        }
    }
    if ( !calibrationSeparateSelectPins ) {
        // Shared select lines: every mux mirrors mux 0.
        for(int mux = 1; mux < 4; mux++) {
            for(int i = 0; i < 4; i++) {
                calibrationSelectPins[mux][i] = calibrationSelectPins[0][i];
            }
        }
    }

    calibrationADCPins[0] = doc["muxADCPin0"] | -1;
    calibrationADCPins[1] = doc["muxADCPin1"] | -1;
    calibrationADCPins[2] = doc["muxADCPin2"] | -1;
    calibrationADCPins[3] = doc["muxADCPin3"] | -1;

    calibrationSmoothing = doc["heTriggerSmoothing"];
    calibrationSmoothingFactor = doc["heTriggerSmoothingFactor"];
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

    return serialize_json(doc);
}

#define ADC_MAX ((1 << 12) - 1) // 4095
uint16_t emaCalculation(uint16_t value, uint16_t previous) {
    float ema_value = (float)value / ADC_MAX;
    float ema_previous = (float)previous / ADC_MAX;
    return ((ema_smoothing*ema_value) + ((1.0f-ema_smoothing) * ema_previous)) * ADC_MAX;
}

// Get the HE Trigger Calibration using our manual GPIO input and everything
std::string getHETriggerVoltage()
{
    DynamicJsonDocument postDoc = get_post_data();
    uint32_t id = postDoc["targetId"];
    const size_t capacity = JSON_OBJECT_SIZE(20);
    DynamicJsonDocument doc(capacity);
    uint32_t adcSelectPin = 0;

    // Mux Channels determines how many select pins we use
    if (calibrationMuxChannels == 1) {
        if ( id >= (uint32_t)getMuxCount(1) ) {
            doc["error"] = "id out of range";
            return serialize_json(doc);
        }
        adcSelectPin = calibrationADCPins[id];
    } else if ( calibrationMuxChannels == 4) {
        uint32_t adcNum = id / 4;
        uint32_t channel = (id % 4);
        if ( adcNum >= (uint32_t)getMuxCount(4) ) {
            doc["error"] = "id out of 4-channel mux range";
            return serialize_json(doc);
        }
        adcSelectPin = calibrationADCPins[adcNum];
        gpio_put(calibrationSelectPins[adcNum][0], channel & 0x01);
        gpio_put(calibrationSelectPins[adcNum][1], (channel >> 1) & 0x01);
    } else if (calibrationMuxChannels == 8) {
        uint32_t adcNum = id / 8;
        uint32_t channel = (id % 8);
        if ( adcNum >= (uint32_t)getMuxCount(8) ) {
            doc["error"] = "id out of 8-channel mux range";
            return serialize_json(doc);
        }
        adcSelectPin = calibrationADCPins[adcNum];
        gpio_put(calibrationSelectPins[adcNum][0], channel & 0x01);
        gpio_put(calibrationSelectPins[adcNum][1], (channel >> 1) & 0x01);
        gpio_put(calibrationSelectPins[adcNum][2], (channel >> 2) & 0x01);
    } else if (calibrationMuxChannels == 16) {
        uint32_t adcNum = id / 16;
        uint32_t channel = (id % 16);
        if ( adcNum >= (uint32_t)getMuxCount(16) ) {
            doc["error"] = "id out of 16-channel mux range";
            return serialize_json(doc);
        }
        adcSelectPin = calibrationADCPins[adcNum];
        gpio_put(calibrationSelectPins[adcNum][0], channel & 0x01);
        gpio_put(calibrationSelectPins[adcNum][1], (channel >> 1) & 0x01);
        gpio_put(calibrationSelectPins[adcNum][2], (channel >> 2) & 0x01);
        gpio_put(calibrationSelectPins[adcNum][3], (channel >> 3) & 0x01);
    } else {
        doc["error"] = "mux channels incorrect";
        return serialize_json(doc);
    }

    if (adcSelectPin < ADC_BASE_PIN || adcSelectPin >= ADC_BASE_PIN + NUM_ADC_CHANNELS - 1) {
        doc["error"] = "adc pin out of range";
        return serialize_json(doc);
    }
    adc_select_input(adcSelectPin - ADC_BASE_PIN);
    // Web-Config triggers getHECalibration every 50ms, game controller triggers <1ms
    if ( calibrationSmoothing ) {
        uint16_t read;
        for(int i = 0; i < 50; i++) {
            read = adc_read();
            read = emaCalculation(read, smoothingRead);
            smoothingRead = read;
        }
        doc["voltage"] = read;
    } else {
        doc["voltage"] = adc_read();
    }
    return serialize_json(doc);
}

// Reads every scanned trigger in one request for Quick Calibrate; unscanned triggers report -1.
std::string getHETriggerVoltages()
{
    const size_t capacity = JSON_OBJECT_SIZE(2) + JSON_ARRAY_SIZE(MAX_HETRIGGER_COUNT);
    DynamicJsonDocument doc(capacity);

    const uint32_t muxChannels = calibrationMuxChannels;
    uint32_t selectBits;
    switch (muxChannels) {
        case 1:  selectBits = 0; break;
        case 4:  selectBits = 2; break;
        case 8:  selectBits = 3; break;
        case 16: selectBits = 4; break;
        default:
            doc["error"] = "mux channels incorrect";
            return serialize_json(doc);
    }

    const uint32_t muxCount = getMuxCount(muxChannels);
    JsonArray voltages = doc.createNestedArray("voltages");
    for (uint32_t id = 0; id < MAX_HETRIGGER_COUNT; id++) {
        const uint32_t mux = id / muxChannels;
        const uint32_t channel = id % muxChannels;
        const Pin_t adcPin = mux < muxCount ? calibrationADCPins[mux] : -1;
        if (!isAdcPin(adcPin)) {
            voltages.add(-1);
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
        voltages.add(read);
    }
    return serialize_json(doc);
}

std::string getHETriggerCalibrations()
{
    const size_t capacity = JSON_OBJECT_SIZE(500);
    DynamicJsonDocument doc(capacity);

    HETriggerInfo * heTriggers = Storage::getInstance().getAddonOptions().heTriggerOptions.triggers;

    JsonArray triggerList = doc.createNestedArray("triggers");
    for(int i = 0; i < 32; i++) {
        JsonObject trigger = triggerList.createNestedObject();
        trigger["action"] = heTriggers[i].action;
        trigger["idle"] = heTriggers[i].idle;
        trigger["active"] = heTriggers[i].active;
        trigger["pressed"] = heTriggers[i].pressed;
        trigger["is_polarized"] = heTriggers[i].is_polarized;
        trigger["noise"] = heTriggers[i].noise;
        trigger["rapidTrigger"] = heTriggers[i].rapidTrigger;
        trigger["rtPressSensitivity"] = heTriggers[i].rtPressSensitivity;
        trigger["rtReleaseSensitivity"] = heTriggers[i].rtReleaseSensitivity;
        trigger["rtSeparateSensitivity"] = heTriggers[i].rtSeparateSensitivity;
        trigger["rtContinuous"] = heTriggers[i].rtContinuous;
    }

    return serialize_json(doc);
}

static float clampSwitchTravel(float travel)
{
    return std::min(std::max(travel, 0.0f), 20.0f);
}

// Set Hall Effect Trigger Calibrations
std::string setHETriggerCalibrations()
{
    DynamicJsonDocument doc = get_post_data();
    HETriggerInfo * heTriggers = Storage::getInstance().getAddonOptions().heTriggerOptions.triggers;

    for(int i = 0; i < 32; i++) {
        heTriggers[i].action = doc["triggers"][i]["action"];
        heTriggers[i].idle = doc["triggers"][i]["idle"];
        heTriggers[i].active = doc["triggers"][i]["active"];
        heTriggers[i].pressed = doc["triggers"][i]["pressed"];
        heTriggers[i].is_polarized = doc["triggers"][i]["is_polarized"];
        heTriggers[i].noise = doc["triggers"][i]["noise"];
        heTriggers[i].rapidTrigger = doc["triggers"][i]["rapidTrigger"];
        // Older backups have no sensitivities; derive them like the config migration does.
        const int32_t legacySensitivity = heTriggers[i].noise + 1;
        heTriggers[i].rtPressSensitivity = doc["triggers"][i]["rtPressSensitivity"] | legacySensitivity;
        heTriggers[i].rtReleaseSensitivity = doc["triggers"][i]["rtReleaseSensitivity"] | legacySensitivity;
        if (doc["triggers"][i]["rtSeparateSensitivity"] != nullptr)
            heTriggers[i].rtSeparateSensitivity = doc["triggers"][i]["rtSeparateSensitivity"];
        if (doc["triggers"][i]["rtContinuous"] != nullptr)
            heTriggers[i].rtContinuous = doc["triggers"][i]["rtContinuous"];
    }

    HETriggerOptions& heTriggerOptions = Storage::getInstance().getAddonOptions().heTriggerOptions;
    docToValue(heTriggerOptions.switchTravel, doc, "heTriggerSwitchTravel");
    heTriggerOptions.switchTravel = clampSwitchTravel(heTriggerOptions.switchTravel);
    heTriggerOptions.triggers_count = 32;
    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}


std::string getReactiveLEDs()
{
    const size_t capacity = JSON_OBJECT_SIZE(100);
    DynamicJsonDocument doc(capacity);
    ReactiveLEDInfo* ledInfo = Storage::getInstance().getAddonOptions().reactiveLEDOptions.leds;

    for (uint16_t led = 0; led < REACTIVE_LED_COUNT; led++) {
        writeDoc(doc, "leds", led, "pin", ledInfo[led].pin);
        writeDoc(doc, "leds", led, "action", ledInfo[led].action);
        writeDoc(doc, "leds", led, "modeDown", ledInfo[led].modeDown);
        writeDoc(doc, "leds", led, "modeUp", ledInfo[led].modeUp);
    }

    return serialize_json(doc);
}

std::string setReactiveLEDs()
{
    DynamicJsonDocument doc = get_post_data();

    ReactiveLEDInfo* ledInfo = Storage::getInstance().getAddonOptions().reactiveLEDOptions.leds;

    for (uint16_t led = 0; led < REACTIVE_LED_COUNT; led++) {
        if (doc["leds"][led].containsKey("pin")) {
            Pin_t oldPin = ledInfo[led].pin;
            ledInfo[led].pin = doc["leds"][led]["pin"];
            cleanAddonGpioMappings(ledInfo[led].pin, oldPin);
        }
        ledInfo[led].action = doc["leds"][led]["action"];
        ledInfo[led].modeDown = doc["leds"][led]["modeDown"];
        ledInfo[led].modeUp = doc["leds"][led]["modeUp"];
    }
    Storage::getInstance().getAddonOptions().reactiveLEDOptions.leds_count = REACTIVE_LED_COUNT;
    markAddonGpioMappings();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

std::string setAddonOptions()
{
    DynamicJsonDocument doc = get_post_data();

    AnalogOptions& analogOptions = Storage::getInstance().getAddonOptions().analogOptions;
    docToPin(analogOptions.analogAdc1PinX, doc, "analogAdc1PinX");
    docToPin(analogOptions.analogAdc1PinY, doc, "analogAdc1PinY");
    docToValue(analogOptions.analogAdc1Mode, doc, "analogAdc1Mode");
    docToValue(analogOptions.analogAdc1Invert, doc, "analogAdc1Invert");
    docToPin(analogOptions.analogAdc2PinX, doc, "analogAdc2PinX");
    docToPin(analogOptions.analogAdc2PinY, doc, "analogAdc2PinY");
    docToValue(analogOptions.analogAdc2Mode, doc, "analogAdc2Mode");
    docToValue(analogOptions.analogAdc2Invert, doc, "analogAdc2Invert");
    docToValue(analogOptions.forced_circularity, doc, "forced_circularity");
    docToValue(analogOptions.forced_circularity2, doc, "forced_circularity2");
    docToValue(analogOptions.inner_deadzone, doc, "inner_deadzone");
    docToValue(analogOptions.inner_deadzone2, doc, "inner_deadzone2");
    docToValue(analogOptions.outer_deadzone, doc, "outer_deadzone");
    docToValue(analogOptions.outer_deadzone2, doc, "outer_deadzone2");
    docToValue(analogOptions.auto_calibrate, doc, "auto_calibrate");
    docToValue(analogOptions.auto_calibrate2, doc, "auto_calibrate2");
    docToValue(analogOptions.joystick_center_x, doc, "joystickCenterX");
    docToValue(analogOptions.joystick_center_y, doc, "joystickCenterY");
    docToValue(analogOptions.joystick_center_x2, doc, "joystickCenterX2");
    docToValue(analogOptions.joystick_center_y2, doc, "joystickCenterY2");
    docToValue(analogOptions.joystick_min_x, doc, "joystickMinX");
    docToValue(analogOptions.joystick_max_x, doc, "joystickMaxX");
    docToValue(analogOptions.joystick_min_y, doc, "joystickMinY");
    docToValue(analogOptions.joystick_max_y, doc, "joystickMaxY");
    docToValue(analogOptions.joystick_min_x2, doc, "joystickMinX2");
    docToValue(analogOptions.joystick_max_x2, doc, "joystickMaxX2");
    docToValue(analogOptions.joystick_min_y2, doc, "joystickMinY2");
    docToValue(analogOptions.joystick_max_y2, doc, "joystickMaxY2");
    docToValue(analogOptions.analog_smoothing, doc, "analog_smoothing");
    docToValue(analogOptions.analog_smoothing2, doc, "analog_smoothing2");
    docToValue(analogOptions.smoothing_factor, doc, "smoothing_factor");
    docToValue(analogOptions.smoothing_factor2, doc, "smoothing_factor2");
    docToValue(analogOptions.analog_error, doc, "analog_error");
    docToValue(analogOptions.analog_error2, doc, "analog_error2");
    docToValue(analogOptions.enabled, doc, "AnalogInputEnabled");

    BootselButtonOptions& bootselButtonOptions = Storage::getInstance().getAddonOptions().bootselButtonOptions;
    docToValue(bootselButtonOptions.buttonMap, doc, "bootselButtonMap");
    docToValue(bootselButtonOptions.enabled, doc, "BootselButtonAddonEnabled");

    BuzzerOptions& buzzerOptions = Storage::getInstance().getAddonOptions().buzzerOptions;
    docToPin(buzzerOptions.pin, doc, "buzzerPin");
    docToValue(buzzerOptions.volume, doc, "buzzerVolume");
    docToValue(buzzerOptions.enablePin, doc, "buzzerEnablePin");
    docToValue(buzzerOptions.enabled, doc, "BuzzerSpeakerAddonEnabled");
    size_t strSize = sizeof(buzzerOptions.songPattern);
    strncpy(buzzerOptions.songPattern, doc["songPattern"], strSize - 1);
    buzzerOptions.songPattern[strSize - 1] = '\0';

    DualDirectionalOptions& dualDirectionalOptions = Storage::getInstance().getAddonOptions().dualDirectionalOptions;
    docToValue(dualDirectionalOptions.dpadMode, doc, "dualDirDpadMode");
    docToValue(dualDirectionalOptions.combineMode, doc, "dualDirCombineMode");
    docToValue(dualDirectionalOptions.fourWayMode, doc, "dualDirFourWayMode");
    docToValue(dualDirectionalOptions.enabled, doc, "DualDirectionalInputEnabled");

    TiltOptions& tiltOptions = Storage::getInstance().getAddonOptions().tiltOptions;
    docToValue(tiltOptions.factorTilt1LeftX, doc, "factorTilt1LeftX");
    docToValue(tiltOptions.factorTilt1LeftY, doc, "factorTilt1LeftY");
    docToValue(tiltOptions.factorTilt1RightX, doc, "factorTilt1RightX");
    docToValue(tiltOptions.factorTilt1RightY, doc, "factorTilt1RightY");
    docToValue(tiltOptions.factorTilt2LeftX, doc, "factorTilt2LeftX");
    docToValue(tiltOptions.factorTilt2LeftY, doc, "factorTilt2LeftY");
    docToValue(tiltOptions.factorTilt2RightX, doc, "factorTilt2RightX");
    docToValue(tiltOptions.factorTilt2RightY, doc, "factorTilt2RightY");
    docToValue(tiltOptions.tiltSOCDMode, doc, "tiltSOCDMode");
    docToValue(tiltOptions.enabled, doc, "TiltInputEnabled");

    FocusModeOptions& focusModeOptions = Storage::getInstance().getAddonOptions().focusModeOptions;
    docToValue(focusModeOptions.buttonLockMask, doc, "focusModeButtonLockMask");
    docToValue(focusModeOptions.buttonLockEnabled, doc, "focusModeButtonLockEnabled");
    docToValue(focusModeOptions.macroLockEnabled, doc, "focusModeMacroLockEnabled");
    docToValue(focusModeOptions.enabled, doc, "FocusModeAddonEnabled");

    AnalogADS1115Options& analogADS1115Options = Storage::getInstance().getAddonOptions().analogADS1115Options;
    docToValue(analogADS1115Options.enabled, doc, "I2CAnalog1115InputEnabled");
    // docToValue(analogADS1115Options.channel_enabled, doc, "channelEnabled");
    // docToValue(analogADS1115Options.channel_inner_deadzone_enabled, doc, "channelInnerDeadzoneEnable");
    // docToValue(analogADS1115Options.channel_outer_deadzone_enabled, doc, "channelOuterDeadzoneEnable");
    docToValue(analogADS1115Options.lxChannel, doc, "lxChannel");
    docToValue(analogADS1115Options.lyChannel, doc, "lyChannel");
    docToValue(analogADS1115Options.rxChannel, doc, "rxChannel");
    docToValue(analogADS1115Options.ryChannel, doc, "ryChannel");
    docToValue(analogADS1115Options.channel0InnerDeadzone, doc, "channel0InnerDeadzone");
    docToValue(analogADS1115Options.channel1InnerDeadzone, doc, "channel1InnerDeadzone");
    docToValue(analogADS1115Options.channel2InnerDeadzone, doc, "channel2InnerDeadzone");
    docToValue(analogADS1115Options.channel3InnerDeadzone, doc, "channel3InnerDeadzone");
    docToValue(analogADS1115Options.channel0OuterDeadzone, doc, "channel0OuterDeadzone");
    docToValue(analogADS1115Options.channel1OuterDeadzone, doc, "channel1OuterDeadzone");
    docToValue(analogADS1115Options.channel2OuterDeadzone, doc, "channel2OuterDeadzone");
    docToValue(analogADS1115Options.channel3OuterDeadzone, doc, "channel3OuterDeadzone");
    // docToValue(analogADS1115Options.invert_enabled, doc, "invertEnabled");
    docToValue(analogADS1115Options.left_stick_deadzone_enabled, doc, "leftStickDeadzoneEnable");
    docToValue(analogADS1115Options.right_stick_deadzone_enabled, doc, "rightStickDeadzoneEnable");
    docToValue(analogADS1115Options.leftStickDeadzone, doc, "leftStickDeadzone");
    docToValue(analogADS1115Options.rightStickDeadzone, doc, "rightStickDeadzone");

    HostLightingOptions& hostLightingOptions = Storage::getInstance().getAddonOptions().hostLightingOptions;
    docToValue(hostLightingOptions.enabled, doc, "HostLightingAddonEnabled");
    docToValue(hostLightingOptions.xinputMode, doc, "hostLightingXInputMode");
    docToValue(hostLightingOptions.allowKeyboardMappingChanges, doc, "hostLightingAllowKeyboardMappingChanges");

    LightingReportOptions& lightingReportOptions = Storage::getInstance().getAddonOptions().lightingReportOptions;
    docToValue(lightingReportOptions.enabled, doc, "LightingReportAddonEnabled");
    docToValue(lightingReportOptions.xinputMode, doc, "lightingReportXInputMode");

    AnalogADS1219Options& analogADS1219Options = Storage::getInstance().getAddonOptions().analogADS1219Options;
    docToValue(analogADS1219Options.enabled, doc, "I2CAnalog1219InputEnabled");


    ReverseOptions& reverseOptions = Storage::getInstance().getAddonOptions().reverseOptions;
    docToValue(reverseOptions.enabled, doc, "ReverseInputEnabled");
    docToPin(reverseOptions.ledPin, doc, "reversePinLED");
    docToValue(reverseOptions.actionUp, doc, "reverseActionUp");
    docToValue(reverseOptions.actionDown, doc, "reverseActionDown");
    docToValue(reverseOptions.actionLeft, doc, "reverseActionLeft");
    docToValue(reverseOptions.actionRight, doc, "reverseActionRight");

    ProfileSliderOptions& profileSliderOptions = Storage::getInstance().getAddonOptions().profileSliderOptions;
    docToValue(profileSliderOptions.enabled, doc, "SliderProfileInputEnabled");
    docToValue(profileSliderOptions.numPositions, doc, "sliderProfileNumPositions");
    docToValue(profileSliderOptions.defaultProfile, doc, "sliderProfileDefaultProfile");
    // Handle profile assignments array
    if (doc.containsKey("sliderProfileAssignments")) {
        JsonArray profileArray = doc["sliderProfileAssignments"];
        profileSliderOptions.profileAssignments_count = std::min(static_cast<size_t>(8), profileArray.size());
        for (size_t i = 0; i < profileSliderOptions.profileAssignments_count; i++) {
            profileSliderOptions.profileAssignments[i] = profileArray[i];
        }
    }

    OnBoardLedOptions& onBoardLedOptions = Storage::getInstance().getAddonOptions().onBoardLedOptions;
    docToValue(onBoardLedOptions.mode, doc, "onBoardLedMode");
    docToValue(onBoardLedOptions.enabled, doc, "BoardLedAddonEnabled");

    TurboOptions& turboOptions = Storage::getInstance().getAddonOptions().turboOptions;
    docToPin(turboOptions.ledPin, doc, "turboPinLED");
    docToValue(turboOptions.shotCount, doc, "turboShotCount");
    docToValue(turboOptions.shmupModeEnabled, doc, "shmupMode");
    docToValue(turboOptions.shmupMixMode, doc, "shmupMixMode");
    docToValue(turboOptions.shmupAlwaysOn1, doc, "shmupAlwaysOn1");
    docToValue(turboOptions.shmupAlwaysOn2, doc, "shmupAlwaysOn2");
    docToValue(turboOptions.shmupAlwaysOn3, doc, "shmupAlwaysOn3");
    docToValue(turboOptions.shmupAlwaysOn4, doc, "shmupAlwaysOn4");
    docToPin(turboOptions.shmupBtn1Pin, doc, "pinShmupBtn1");
    docToPin(turboOptions.shmupBtn2Pin, doc, "pinShmupBtn2");
    docToPin(turboOptions.shmupBtn3Pin, doc, "pinShmupBtn3");
    docToPin(turboOptions.shmupBtn4Pin, doc, "pinShmupBtn4");
    docToValue(turboOptions.shmupBtnMask1, doc, "shmupBtnMask1");
    docToValue(turboOptions.shmupBtnMask2, doc, "shmupBtnMask2");
    docToValue(turboOptions.shmupBtnMask3, doc, "shmupBtnMask3");
    docToValue(turboOptions.shmupBtnMask4, doc, "shmupBtnMask4");
    docToPin(turboOptions.shmupDialPin, doc, "pinShmupDial");
    docToValue(turboOptions.turboLedType, doc, "turboLedType");
    // A turbo LED pin only applies in PWM mode. Clear it otherwise, or the
    // boot migration sees NONE + a valid pin and flips the type back to PWM.
    if (turboOptions.turboLedType != PLED_TYPE_PWM)
        turboOptions.ledPin = -1;
    docToValue(turboOptions.holdToClear, doc, "turboHoldToClear");
    docToValue(turboOptions.holdToClearTime, doc, "turboHoldToClearTime");
    for (int index = 0; index < TURBO_TOGGLE_SLOT_COUNT; index++) {
        TurboToggleSlot& toggleSlot = turboOptions.toggleSlots[index];
        docToPin(toggleSlot.pin, doc, TURBO_TOGGLE_KEYS[index].pin);
        docToValue(toggleSlot.buttonMask, doc, TURBO_TOGGLE_KEYS[index].buttonMask);
    }
    turboOptions.toggleSlots_count = TURBO_TOGGLE_SLOT_COUNT;
    docToValue(turboOptions.enabled, doc, "TurboInputEnabled");

    WiiOptions& wiiOptions = Storage::getInstance().getAddonOptions().wiiOptions;
    docToValue(wiiOptions.enabled, doc, "WiiExtensionAddonEnabled");

    SNESOptions& snesOptions = Storage::getInstance().getAddonOptions().snesOptions;
    docToValue(snesOptions.enabled, doc, "SNESpadAddonEnabled");
    docToPin(snesOptions.clockPin, doc, "snesPadClockPin");
    docToPin(snesOptions.latchPin, doc, "snesPadLatchPin");
    docToPin(snesOptions.dataPin, doc, "snesPadDataPin");

    KeyboardHostOptions& keyboardHostOptions = Storage::getInstance().getAddonOptions().keyboardHostOptions;
    docToValue(keyboardHostOptions.enabled, doc, "KeyboardHostAddonEnabled");
    docToValue(keyboardHostOptions.mapping.keyDpadUp, doc, "keyboardHostMap", "Up");
    docToValue(keyboardHostOptions.mapping.keyDpadDown, doc, "keyboardHostMap", "Down");
    docToValue(keyboardHostOptions.mapping.keyDpadLeft, doc, "keyboardHostMap", "Left");
    docToValue(keyboardHostOptions.mapping.keyDpadRight, doc, "keyboardHostMap", "Right");
    docToValue(keyboardHostOptions.mapping.keyButtonB1, doc, "keyboardHostMap", "B1");
    docToValue(keyboardHostOptions.mapping.keyButtonB2, doc, "keyboardHostMap", "B2");
    docToValue(keyboardHostOptions.mapping.keyButtonB3, doc, "keyboardHostMap", "B3");
    docToValue(keyboardHostOptions.mapping.keyButtonB4, doc, "keyboardHostMap", "B4");
    docToValue(keyboardHostOptions.mapping.keyButtonL1, doc, "keyboardHostMap", "L1");
    docToValue(keyboardHostOptions.mapping.keyButtonR1, doc, "keyboardHostMap", "R1");
    docToValue(keyboardHostOptions.mapping.keyButtonL2, doc, "keyboardHostMap", "L2");
    docToValue(keyboardHostOptions.mapping.keyButtonR2, doc, "keyboardHostMap", "R2");
    docToValue(keyboardHostOptions.mapping.keyButtonS1, doc, "keyboardHostMap", "S1");
    docToValue(keyboardHostOptions.mapping.keyButtonS2, doc, "keyboardHostMap", "S2");
    docToValue(keyboardHostOptions.mapping.keyButtonL3, doc, "keyboardHostMap", "L3");
    docToValue(keyboardHostOptions.mapping.keyButtonR3, doc, "keyboardHostMap", "R3");
    docToValue(keyboardHostOptions.mapping.keyButtonA1, doc, "keyboardHostMap", "A1");
    docToValue(keyboardHostOptions.mapping.keyButtonA2, doc, "keyboardHostMap", "A2");
    docToValue(keyboardHostOptions.mapping.keyButtonA3, doc, "keyboardHostMap", "A3");
    docToValue(keyboardHostOptions.mapping.keyButtonA4, doc, "keyboardHostMap", "A4");
    docToValue(keyboardHostOptions.mouseLeft, doc, "keyboardHostMouseLeft");
    docToValue(keyboardHostOptions.mouseMiddle, doc, "keyboardHostMouseMiddle");
    docToValue(keyboardHostOptions.mouseRight, doc, "keyboardHostMouseRight");
    docToValue(keyboardHostOptions.mouseSensitivity, doc, "keyboardHostMouseSensitivity");
    docToValue(keyboardHostOptions.movementMode, doc, "keyboardHostMouseMovement");
    docToValue(keyboardHostOptions.bootDelayEnabled, doc, "keyboardHostBootDelayEnabled");
    docToValue(keyboardHostOptions.bootDelayMs, doc, "keyboardHostBootDelayMs");

    GamepadUSBHostOptions& gamepadUSBHostOptions = Storage::getInstance().getAddonOptions().gamepadUSBHostOptions;
    docToValue(gamepadUSBHostOptions.enabled, doc, "GamepadUSBHostAddonEnabled");

    AnalogADS1256Options& ads1256Options = Storage::getInstance().getAddonOptions().analogADS1256Options;
    docToValue(ads1256Options.enabled, doc, "Analog1256Enabled");
    docToValue(ads1256Options.spiBlock, doc, "analog1256Block");
    docToPin(ads1256Options.csPin, doc, "analog1256CsPin");
    docToPin(ads1256Options.drdyPin, doc, "analog1256DrdyPin");
    docToValue(ads1256Options.avdd, doc, "analog1256AnalogMax");
    docToValue(ads1256Options.enableTriggers, doc, "analog1256EnableTriggers");

    RotaryOptions& rotaryOptions = Storage::getInstance().getAddonOptions().rotaryOptions;
    docToValue(rotaryOptions.enabled, doc, "RotaryAddonEnabled");
    docToValue(rotaryOptions.encoderOne.enabled, doc, "encoderOneEnabled");
    docToPin(rotaryOptions.encoderOne.pinA, doc, "encoderOnePinA");
    docToPin(rotaryOptions.encoderOne.pinB, doc, "encoderOnePinB");
    docToValue(rotaryOptions.encoderOne.mode, doc, "encoderOneMode");
    docToValue(rotaryOptions.encoderOne.pulsesPerRevolution, doc, "encoderOnePPR");
    docToValue(rotaryOptions.encoderOne.resetAfter, doc, "encoderOneResetAfter");
    docToValue(rotaryOptions.encoderOne.allowWrapAround, doc, "encoderOneAllowWrapAround");
    docToValue(rotaryOptions.encoderOne.multiplier, doc, "encoderOneMultiplier");
    docToValue(rotaryOptions.encoderTwo.enabled, doc, "encoderTwoEnabled");
    docToPin(rotaryOptions.encoderTwo.pinA, doc, "encoderTwoPinA");
    docToPin(rotaryOptions.encoderTwo.pinB, doc, "encoderTwoPinB");
    docToValue(rotaryOptions.encoderTwo.mode, doc, "encoderTwoMode");
    docToValue(rotaryOptions.encoderTwo.pulsesPerRevolution, doc, "encoderTwoPPR");
    docToValue(rotaryOptions.encoderTwo.resetAfter, doc, "encoderTwoResetAfter");
    docToValue(rotaryOptions.encoderTwo.allowWrapAround, doc, "encoderTwoAllowWrapAround");
    docToValue(rotaryOptions.encoderTwo.multiplier, doc, "encoderTwoMultiplier");

    PCF8575Options& pcf8575Options = Storage::getInstance().getAddonOptions().pcf8575Options;
    docToValue(pcf8575Options.enabled, doc, "PCF8575AddonEnabled");

    ReactiveLEDOptions& reactiveLEDOptions = Storage::getInstance().getAddonOptions().reactiveLEDOptions;
    docToValue(reactiveLEDOptions.enabled, doc, "ReactiveLEDAddonEnabled");

    AmiiboOptions& amiiboOptions = Storage::getInstance().getAddonOptions().amiiboOptions;
    docToValue(amiiboOptions.enabled, doc, "AmiiboAddonEnabled");

    NFCReaderOptions& nfcReaderOptions = Storage::getInstance().getAddonOptions().nfcReaderOptions;
    docToValue(nfcReaderOptions.enabled, doc, "NFCReaderAddonEnabled");

    DRV8833RumbleOptions& drv8833RumbleOptions = Storage::getInstance().getAddonOptions().drv8833RumbleOptions;
    docToValue(drv8833RumbleOptions.enabled, doc, "DRV8833RumbleAddonEnabled");
    docToPin(drv8833RumbleOptions.leftMotorPin, doc, "drv8833RumbleLeftMotorPin");
    docToPin(drv8833RumbleOptions.rightMotorPin, doc, "drv8833RumbleRightMotorPin");
    docToPin(drv8833RumbleOptions.motorSleepPin, doc, "drv8833RumbleMotorSleepPin");
    docToValue(drv8833RumbleOptions.pwmFrequency, doc, "drv8833RumblePWMFrequency");
    docToValue(drv8833RumbleOptions.dutyMin, doc, "drv8833RumbleDutyMin");
    docToValue(drv8833RumbleOptions.dutyMax, doc, "drv8833RumbleDutyMax");

    TG16Options& tg16Options = Storage::getInstance().getAddonOptions().tg16Options;
    docToValue(tg16Options.enabled, doc, "TG16padAddonEnabled");
    docToPin(tg16Options.oePin, doc, "tg16PadOePin");
    docToPin(tg16Options.selectPin, doc, "tg16PadSelectPin");
    docToPin(tg16Options.dataPin0, doc, "tg16PadDataPin0");
    docToPin(tg16Options.dataPin1, doc, "tg16PadDataPin1");
    docToPin(tg16Options.dataPin2, doc, "tg16PadDataPin2");
    docToPin(tg16Options.dataPin3, doc, "tg16PadDataPin3");

    HETriggerOptions& heTriggerOptions = Storage::getInstance().getAddonOptions().heTriggerOptions;
    docToValue(heTriggerOptions.enabled, doc, "HETriggerEnabled");
    docToValue(heTriggerOptions.muxChannels, doc, "muxChannels");
    if (!isValidMuxChannels(heTriggerOptions.muxChannels))
        heTriggerOptions.muxChannels = HETRIGGER_MUX_CHANNELS;
    docToPin(heTriggerOptions.muxADCPin0, doc, "muxADCPin0");
    docToPin(heTriggerOptions.muxADCPin1, doc, "muxADCPin1");
    docToPin(heTriggerOptions.muxADCPin2, doc, "muxADCPin2");
    docToPin(heTriggerOptions.muxADCPin3, doc, "muxADCPin3");
    docToValue(heTriggerOptions.emaSmoothing, doc, "heTriggerSmoothing");
    docToValue(heTriggerOptions.smoothingFactor, doc, "heTriggerSmoothingFactor");
    docToValue(heTriggerOptions.separateSelectPins, doc, "separateSelectPins");
    docToValue(heTriggerOptions.switchTravel, doc, "heTriggerSwitchTravel");
    heTriggerOptions.switchTravel = clampSwitchTravel(heTriggerOptions.switchTravel);
    static const char* selectPinKeys[4] = { "selectPin0", "selectPin1", "selectPin2", "selectPin3" };
    for (int i = 0; i < 4; i++) {
        Pin_t* muxSelectPins[4] = {
            &heTriggerOptions.muxes[i].selectPin0,
            &heTriggerOptions.muxes[i].selectPin1,
            &heTriggerOptions.muxes[i].selectPin2,
            &heTriggerOptions.muxes[i].selectPin3,
        };
        for (int b = 0; b < 4; b++) {
            if (doc["muxes"][i].containsKey(selectPinKeys[b])) {
                Pin_t oldPin = *muxSelectPins[b];
                *muxSelectPins[b] = doc["muxes"][i][selectPinKeys[b]];
                cleanAddonGpioMappings(*muxSelectPins[b], oldPin);
            }
        }
    }
    heTriggerOptions.muxes_count = 4;

    AbsoluteAnalogOptions& absoluteAnalogOptions = Storage::getInstance().getAddonOptions().absoluteAnalogOptions;
    docToValue(absoluteAnalogOptions.enabled, doc, "AbsoluteAnalogAddonEnabled");
    for (int index = 0; index < ABSOLUTE_ANALOG_COUNT; index++) {
        docToValue(absoluteAnalogOptions.entries[index].enabled, doc, ABSOLUTE_ANALOG_KEYS[index].enabled);
        docToValue(absoluteAnalogOptions.entries[index].stick, doc, ABSOLUTE_ANALOG_KEYS[index].stick);
        if (absoluteAnalogOptions.entries[index].stick != ABSOLUTE_ANALOG_STICK_RIGHT) {
            absoluteAnalogOptions.entries[index].stick = ABSOLUTE_ANALOG_STICK_LEFT;
        }
        docToValue(absoluteAnalogOptions.entries[index].x, doc, ABSOLUTE_ANALOG_KEYS[index].x);
        docToValue(absoluteAnalogOptions.entries[index].y, doc, ABSOLUTE_ANALOG_KEYS[index].y);
    }
    absoluteAnalogOptions.entries_count = ABSOLUTE_ANALOG_COUNT;
    markAddonGpioMappings();

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return serialize_json(doc);
}

std::string setPS4Options()
{
    DynamicJsonDocument doc = get_post_data();
    PS4Options& ps4Options = Storage::getInstance().getAddonOptions().ps4Options;
    std::string encoded;
    std::string decoded;

    const auto readEncoded = [&](const char* key) -> bool
    {
        if (doc.containsKey(key))
        {
            const char* str = nullptr;
            readDoc(str, doc, key);
            encoded = str;
            return true;
        }
        else
        {
            return false;
        }
    };

    // RSA Context
    if ( readEncoded("N") ) {
        if ( Base64::Decode(encoded, decoded) && (decoded.length() == sizeof(ps4Options.rsaN.bytes)) ) {
            memcpy(ps4Options.rsaN.bytes, decoded.data(), decoded.length());
            ps4Options.rsaN.size = decoded.length();
        }
    }
    if ( readEncoded("E") ) {
        if ( Base64::Decode(encoded, decoded) && (decoded.length() == sizeof(ps4Options.rsaE.bytes)) ) {
            memcpy(ps4Options.rsaE.bytes, decoded.data(), decoded.length());
            ps4Options.rsaE.size = decoded.length();
        }
    }
    if ( readEncoded("P") ) {
        if ( Base64::Decode(encoded, decoded) && (decoded.length() == sizeof(ps4Options.rsaP.bytes)) ) {
            memcpy(ps4Options.rsaP.bytes, decoded.data(), decoded.length());
            ps4Options.rsaP.size = decoded.length();
        }
    }
    if ( readEncoded("Q") ) {
        if ( Base64::Decode(encoded, decoded) && (decoded.length() == sizeof(ps4Options.rsaQ.bytes)) ) {
            memcpy(ps4Options.rsaQ.bytes, decoded.data(), decoded.length());
            ps4Options.rsaQ.size = decoded.length();
        }
    }
    // Serial & Signature
    if ( readEncoded("serial") ) {
        if ( Base64::Decode(encoded, decoded) && (decoded.length() == sizeof(ps4Options.serial.bytes)) ) {
            memcpy(ps4Options.serial.bytes, decoded.data(), decoded.length());
            ps4Options.serial.size = decoded.length();
        }
    }
    if ( readEncoded("signature") ) {
        if ( Base64::Decode(encoded, decoded) && (decoded.length() == sizeof(ps4Options.signature.bytes)) ) {
            memcpy(ps4Options.signature.bytes, decoded.data(), decoded.length());
            ps4Options.signature.size = decoded.length();
        }
    }

    // Zap deprecated fields
    if (ps4Options.rsaD.size != 0) ps4Options.rsaD.size = 0;
    if (ps4Options.rsaDP.size != 0) ps4Options.rsaDP.size = 0;
    if (ps4Options.rsaDQ.size != 0) ps4Options.rsaDQ.size = 0;
    if (ps4Options.rsaQP.size != 0) ps4Options.rsaQP.size = 0;
    if (ps4Options.rsaRN.size != 0) ps4Options.rsaRN.size = 0;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));

    return "{\"success\":true}";
}

std::string setWiiControls()
{
    DynamicJsonDocument doc = get_post_data();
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

    return "{\"success\":true}";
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
    writeDoc(doc, "turntable.analogStick.x.axisType", wiiOptions.controllers.turntable.stick.y.axisType);
    writeDoc(doc, "turntable.analogLeftTurntable.axisType", wiiOptions.controllers.turntable.leftTurntable.axisType);
    writeDoc(doc, "turntable.analogRightTurntable.axisType", wiiOptions.controllers.turntable.rightTurntable.axisType);
    writeDoc(doc, "turntable.analogEffects.axisType", wiiOptions.controllers.turntable.effects.axisType);
    writeDoc(doc, "turntable.analogFader.axisType", wiiOptions.controllers.turntable.fader.axisType);

    return serialize_json(doc);
}

std::string getAddonOptions()
{
    const size_t capacity = JSON_OBJECT_SIZE(500);
    DynamicJsonDocument doc(capacity);

    const AnalogOptions& analogOptions = Storage::getInstance().getAddonOptions().analogOptions;
    writeDoc(doc, "analogAdc1PinX", cleanPin(analogOptions.analogAdc1PinX));
    writeDoc(doc, "analogAdc1PinY", cleanPin(analogOptions.analogAdc1PinY));
    writeDoc(doc, "analogAdc1Mode", analogOptions.analogAdc1Mode);
    writeDoc(doc, "analogAdc1Invert", analogOptions.analogAdc1Invert);
    writeDoc(doc, "analogAdc2PinX", cleanPin(analogOptions.analogAdc2PinX));
    writeDoc(doc, "analogAdc2PinY", cleanPin(analogOptions.analogAdc2PinY));
    writeDoc(doc, "analogAdc2Mode", analogOptions.analogAdc2Mode);
    writeDoc(doc, "analogAdc2Invert", analogOptions.analogAdc2Invert);
    writeDoc(doc, "forced_circularity", analogOptions.forced_circularity);
    writeDoc(doc, "forced_circularity2", analogOptions.forced_circularity2);
    writeDoc(doc, "inner_deadzone", analogOptions.inner_deadzone);
    writeDoc(doc, "inner_deadzone2", analogOptions.inner_deadzone2);
    writeDoc(doc, "outer_deadzone", analogOptions.outer_deadzone);
    writeDoc(doc, "outer_deadzone2", analogOptions.outer_deadzone2);
    writeDoc(doc, "auto_calibrate", analogOptions.auto_calibrate);
    writeDoc(doc, "auto_calibrate2", analogOptions.auto_calibrate2);
    writeDoc(doc, "joystickCenterX", analogOptions.joystick_center_x);
    writeDoc(doc, "joystickCenterY", analogOptions.joystick_center_y);
    writeDoc(doc, "joystickCenterX2", analogOptions.joystick_center_x2);
    writeDoc(doc, "joystickCenterY2", analogOptions.joystick_center_y2);
    writeDoc(doc, "joystickMinX", analogOptions.joystick_min_x);
    writeDoc(doc, "joystickMaxX", analogOptions.joystick_max_x);
    writeDoc(doc, "joystickMinY", analogOptions.joystick_min_y);
    writeDoc(doc, "joystickMaxY", analogOptions.joystick_max_y);
    writeDoc(doc, "joystickMinX2", analogOptions.joystick_min_x2);
    writeDoc(doc, "joystickMaxX2", analogOptions.joystick_max_x2);
    writeDoc(doc, "joystickMinY2", analogOptions.joystick_min_y2);
    writeDoc(doc, "joystickMaxY2", analogOptions.joystick_max_y2);
    writeDoc(doc, "analog_smoothing", analogOptions.analog_smoothing);
    writeDoc(doc, "analog_smoothing2", analogOptions.analog_smoothing2);
    writeDoc(doc, "smoothing_factor", analogOptions.smoothing_factor);
    writeDoc(doc, "smoothing_factor2", analogOptions.smoothing_factor2);
    writeDoc(doc, "analog_error", analogOptions.analog_error);
    writeDoc(doc, "analog_error2", analogOptions.analog_error2);
    writeDoc(doc, "AnalogInputEnabled", analogOptions.enabled);

    const BootselButtonOptions& bootselButtonOptions = Storage::getInstance().getAddonOptions().bootselButtonOptions;
    writeDoc(doc, "bootselButtonMap", bootselButtonOptions.buttonMap);
    writeDoc(doc, "BootselButtonAddonEnabled", bootselButtonOptions.enabled);

    const BuzzerOptions& buzzerOptions = Storage::getInstance().getAddonOptions().buzzerOptions;
    writeDoc(doc, "buzzerPin", cleanPin(buzzerOptions.pin));
    writeDoc(doc, "buzzerVolume", buzzerOptions.volume);
    writeDoc(doc, "buzzerEnablePin", buzzerOptions.enablePin);
    writeDoc(doc, "BuzzerSpeakerAddonEnabled", buzzerOptions.enabled);
    writeDoc(doc, "songPattern", buzzerOptions.songPattern);

    const DualDirectionalOptions& dualDirectionalOptions = Storage::getInstance().getAddonOptions().dualDirectionalOptions;
    writeDoc(doc, "dualDirDpadMode", dualDirectionalOptions.dpadMode);
    writeDoc(doc, "dualDirCombineMode", dualDirectionalOptions.combineMode);
    writeDoc(doc, "dualDirFourWayMode", dualDirectionalOptions.fourWayMode);
    writeDoc(doc, "DualDirectionalInputEnabled", dualDirectionalOptions.enabled);

    const TiltOptions& tiltOptions = Storage::getInstance().getAddonOptions().tiltOptions;
    writeDoc(doc, "factorTilt1LeftX", tiltOptions.factorTilt1LeftX);
    writeDoc(doc, "factorTilt1LeftY", tiltOptions.factorTilt1LeftY);
    writeDoc(doc, "factorTilt1RightX", tiltOptions.factorTilt1RightX);
    writeDoc(doc, "factorTilt1RightY", tiltOptions.factorTilt1RightY);
    writeDoc(doc, "factorTilt2LeftX", tiltOptions.factorTilt2LeftX);
    writeDoc(doc, "factorTilt2LeftY", tiltOptions.factorTilt2LeftY);
    writeDoc(doc, "factorTilt2RightX", tiltOptions.factorTilt2RightX);
    writeDoc(doc, "factorTilt2RightY", tiltOptions.factorTilt2RightY);
    writeDoc(doc, "tiltSOCDMode", tiltOptions.tiltSOCDMode);
    writeDoc(doc, "TiltInputEnabled", tiltOptions.enabled);

    const AnalogADS1219Options& analogADS1219Options = Storage::getInstance().getAddonOptions().analogADS1219Options;
    writeDoc(doc, "I2CAnalog1219InputEnabled", analogADS1219Options.enabled);

    const AnalogADS1115Options& analogADS1115Options = Storage::getInstance().getAddonOptions().analogADS1115Options;
    writeDoc(doc, "I2CAnalog1115InputEnabled", analogADS1115Options.enabled);

    writeDoc(doc, "lxChannel", analogADS1115Options.lxChannel);
    writeDoc(doc, "lyChannel", analogADS1115Options.lyChannel);
    writeDoc(doc, "rxChannel", analogADS1115Options.rxChannel);
    writeDoc(doc, "ryChannel", analogADS1115Options.ryChannel);
    writeDoc(doc, "channel0InnerDeadzone", analogADS1115Options.channel0InnerDeadzone);
    writeDoc(doc, "channel1InnerDeadzone", analogADS1115Options.channel1InnerDeadzone);
    writeDoc(doc, "channel2InnerDeadzone", analogADS1115Options.channel2InnerDeadzone);
    writeDoc(doc, "channel3InnerDeadzone", analogADS1115Options.channel3InnerDeadzone);
    writeDoc(doc, "channel0OuterDeadzone", analogADS1115Options.channel0OuterDeadzone);
    writeDoc(doc, "channel1OuterDeadzone", analogADS1115Options.channel1OuterDeadzone);
    writeDoc(doc, "channel2OuterDeadzone", analogADS1115Options.channel2OuterDeadzone);
    writeDoc(doc, "channel3OuterDeadzone", analogADS1115Options.channel3OuterDeadzone);
    writeDoc(doc, "leftStickDeadzoneEnable", analogADS1115Options.left_stick_deadzone_enabled);
    writeDoc(doc, "rightStickDeadzoneEnable", analogADS1115Options.right_stick_deadzone_enabled);
    writeDoc(doc, "leftStickDeadzone", analogADS1115Options.leftStickDeadzone);
    writeDoc(doc, "rightStickDeadzone", analogADS1115Options.rightStickDeadzone);

    const ReverseOptions& reverseOptions = Storage::getInstance().getAddonOptions().reverseOptions;
    writeDoc(doc, "reversePinLED", cleanPin(reverseOptions.ledPin));
    writeDoc(doc, "reverseActionUp", reverseOptions.actionUp);
    writeDoc(doc, "reverseActionDown", reverseOptions.actionDown);
    writeDoc(doc, "reverseActionLeft", reverseOptions.actionLeft);
    writeDoc(doc, "reverseActionRight", reverseOptions.actionRight);
    writeDoc(doc, "ReverseInputEnabled", reverseOptions.enabled);

    const ProfileSliderOptions& profileSliderOptions = Storage::getInstance().getAddonOptions().profileSliderOptions;
    writeDoc(doc, "SliderProfileInputEnabled", profileSliderOptions.enabled);
    writeDoc(doc, "sliderProfileNumPositions", profileSliderOptions.numPositions);
    writeDoc(doc, "sliderProfileDefaultProfile", profileSliderOptions.defaultProfile);
    JsonArray profileAssignmentsArray = doc.createNestedArray("sliderProfileAssignments");
    for (size_t i = 0; i < profileSliderOptions.profileAssignments_count; i++) {
        profileAssignmentsArray.add(profileSliderOptions.profileAssignments[i]);
    }

    const OnBoardLedOptions& onBoardLedOptions = Storage::getInstance().getAddonOptions().onBoardLedOptions;
    writeDoc(doc, "onBoardLedMode", onBoardLedOptions.mode);
    writeDoc(doc, "BoardLedAddonEnabled", onBoardLedOptions.enabled);

    const TurboOptions& turboOptions = Storage::getInstance().getAddonOptions().turboOptions;
    writeDoc(doc, "turboPinLED", cleanPin(turboOptions.ledPin));
    writeDoc(doc, "turboShotCount", turboOptions.shotCount);
    writeDoc(doc, "shmupMode", turboOptions.shmupModeEnabled);
    writeDoc(doc, "shmupMixMode", turboOptions.shmupMixMode);
    writeDoc(doc, "shmupAlwaysOn1", turboOptions.shmupAlwaysOn1);
    writeDoc(doc, "shmupAlwaysOn2", turboOptions.shmupAlwaysOn2);
    writeDoc(doc, "shmupAlwaysOn3", turboOptions.shmupAlwaysOn3);
    writeDoc(doc, "shmupAlwaysOn4", turboOptions.shmupAlwaysOn4);
    writeDoc(doc, "pinShmupBtn1", cleanPin(turboOptions.shmupBtn1Pin));
    writeDoc(doc, "pinShmupBtn2", cleanPin(turboOptions.shmupBtn2Pin));
    writeDoc(doc, "pinShmupBtn3", cleanPin(turboOptions.shmupBtn3Pin));
    writeDoc(doc, "pinShmupBtn4", cleanPin(turboOptions.shmupBtn4Pin));
    writeDoc(doc, "shmupBtnMask1", turboOptions.shmupBtnMask1);
    writeDoc(doc, "shmupBtnMask2", turboOptions.shmupBtnMask2);
    writeDoc(doc, "shmupBtnMask3", turboOptions.shmupBtnMask3);
    writeDoc(doc, "shmupBtnMask4", turboOptions.shmupBtnMask4);
    writeDoc(doc, "pinShmupDial", cleanPin(turboOptions.shmupDialPin));
    writeDoc(doc, "turboLedType", turboOptions.turboLedType);
    writeDoc(doc, "turboHoldToClear", turboOptions.holdToClear);
    writeDoc(doc, "turboHoldToClearTime", turboOptions.holdToClearTime);
    for (int index = 0; index < TURBO_TOGGLE_SLOT_COUNT; index++) {
        writeDoc(doc, TURBO_TOGGLE_KEYS[index].pin, cleanPin(turboOptions.toggleSlots[index].pin));
        writeDoc(doc, TURBO_TOGGLE_KEYS[index].buttonMask, turboOptions.toggleSlots[index].buttonMask);
    }
    writeDoc(doc, "TurboInputEnabled", turboOptions.enabled);

    const WiiOptions& wiiOptions = Storage::getInstance().getAddonOptions().wiiOptions;
    writeDoc(doc, "WiiExtensionAddonEnabled", wiiOptions.enabled);

    const SNESOptions& snesOptions = Storage::getInstance().getAddonOptions().snesOptions;
    writeDoc(doc, "snesPadClockPin", cleanPin(snesOptions.clockPin));
    writeDoc(doc, "snesPadLatchPin", cleanPin(snesOptions.latchPin));
    writeDoc(doc, "snesPadDataPin", cleanPin(snesOptions.dataPin));
    writeDoc(doc, "SNESpadAddonEnabled", snesOptions.enabled);

    const KeyboardHostOptions& keyboardHostOptions = Storage::getInstance().getAddonOptions().keyboardHostOptions;
    writeDoc(doc, "KeyboardHostAddonEnabled", keyboardHostOptions.enabled);
    writeDoc(doc, "keyboardHostMap", "Up", keyboardHostOptions.mapping.keyDpadUp);
    writeDoc(doc, "keyboardHostMap", "Down", keyboardHostOptions.mapping.keyDpadDown);
    writeDoc(doc, "keyboardHostMap", "Left", keyboardHostOptions.mapping.keyDpadLeft);
    writeDoc(doc, "keyboardHostMap", "Right", keyboardHostOptions.mapping.keyDpadRight);
    writeDoc(doc, "keyboardHostMap", "B1", keyboardHostOptions.mapping.keyButtonB1);
    writeDoc(doc, "keyboardHostMap", "B2", keyboardHostOptions.mapping.keyButtonB2);
    writeDoc(doc, "keyboardHostMap", "B3", keyboardHostOptions.mapping.keyButtonB3);
    writeDoc(doc, "keyboardHostMap", "B4", keyboardHostOptions.mapping.keyButtonB4);
    writeDoc(doc, "keyboardHostMap", "L1", keyboardHostOptions.mapping.keyButtonL1);
    writeDoc(doc, "keyboardHostMap", "R1", keyboardHostOptions.mapping.keyButtonR1);
    writeDoc(doc, "keyboardHostMap", "L2", keyboardHostOptions.mapping.keyButtonL2);
    writeDoc(doc, "keyboardHostMap", "R2", keyboardHostOptions.mapping.keyButtonR2);
    writeDoc(doc, "keyboardHostMap", "S1", keyboardHostOptions.mapping.keyButtonS1);
    writeDoc(doc, "keyboardHostMap", "S2", keyboardHostOptions.mapping.keyButtonS2);
    writeDoc(doc, "keyboardHostMap", "L3", keyboardHostOptions.mapping.keyButtonL3);
    writeDoc(doc, "keyboardHostMap", "R3", keyboardHostOptions.mapping.keyButtonR3);
    writeDoc(doc, "keyboardHostMap", "A1", keyboardHostOptions.mapping.keyButtonA1);
    writeDoc(doc, "keyboardHostMap", "A2", keyboardHostOptions.mapping.keyButtonA2);
    writeDoc(doc, "keyboardHostMap", "A3", keyboardHostOptions.mapping.keyButtonA3);
    writeDoc(doc, "keyboardHostMap", "A4", keyboardHostOptions.mapping.keyButtonA4);
    writeDoc(doc, "keyboardHostMouseLeft", keyboardHostOptions.mouseLeft);
    writeDoc(doc, "keyboardHostMouseMiddle", keyboardHostOptions.mouseMiddle);
    writeDoc(doc, "keyboardHostMouseRight", keyboardHostOptions.mouseRight);
    writeDoc(doc, "keyboardHostMouseSensitivity", keyboardHostOptions.mouseSensitivity);
    writeDoc(doc, "keyboardHostMouseMovement", keyboardHostOptions.movementMode);
    writeDoc(doc, "keyboardHostBootDelayEnabled", keyboardHostOptions.bootDelayEnabled);
    writeDoc(doc, "keyboardHostBootDelayMs", keyboardHostOptions.bootDelayMs);

    const GamepadUSBHostOptions& gamepadUSBHostOptions = Storage::getInstance().getAddonOptions().gamepadUSBHostOptions;
    writeDoc(doc, "GamepadUSBHostAddonEnabled", gamepadUSBHostOptions.enabled);

    AnalogADS1256Options& ads1256Options = Storage::getInstance().getAddonOptions().analogADS1256Options;
    writeDoc(doc, "Analog1256Enabled", ads1256Options.enabled);
    writeDoc(doc, "analog1256Block", ads1256Options.spiBlock);
    writeDoc(doc, "analog1256CsPin", cleanPin(ads1256Options.csPin));
    writeDoc(doc, "analog1256DrdyPin", cleanPin(ads1256Options.drdyPin));
    writeDoc(doc, "analog1256AnalogMax", ads1256Options.avdd);
    writeDoc(doc, "analog1256EnableTriggers", ads1256Options.enableTriggers);

    const FocusModeOptions& focusModeOptions = Storage::getInstance().getAddonOptions().focusModeOptions;
    writeDoc(doc, "focusModeButtonLockMask", focusModeOptions.buttonLockMask);
    writeDoc(doc, "focusModeButtonLockEnabled", focusModeOptions.buttonLockEnabled);
    writeDoc(doc, "focusModeMacroLockEnabled", focusModeOptions.macroLockEnabled);
    writeDoc(doc, "FocusModeAddonEnabled", focusModeOptions.enabled);

    const HostLightingOptions& hostLightingOptions = Storage::getInstance().getAddonOptions().hostLightingOptions;
    writeDoc(doc, "HostLightingAddonEnabled", hostLightingOptions.enabled);
    writeDoc(doc, "hostLightingXInputMode", hostLightingOptions.xinputMode);
    writeDoc(doc, "hostLightingAllowKeyboardMappingChanges", hostLightingOptions.allowKeyboardMappingChanges);

    const LightingReportOptions& lightingReportOptions = Storage::getInstance().getAddonOptions().lightingReportOptions;
    writeDoc(doc, "LightingReportAddonEnabled", lightingReportOptions.enabled);
    writeDoc(doc, "lightingReportXInputMode", lightingReportOptions.xinputMode);

    RotaryOptions& rotaryOptions = Storage::getInstance().getAddonOptions().rotaryOptions;
    writeDoc(doc, "RotaryAddonEnabled", rotaryOptions.enabled);
    writeDoc(doc, "encoderOneEnabled", rotaryOptions.encoderOne.enabled);
    writeDoc(doc, "encoderOnePinA", cleanPin(rotaryOptions.encoderOne.pinA));
    writeDoc(doc, "encoderOnePinB", cleanPin(rotaryOptions.encoderOne.pinB));
    writeDoc(doc, "encoderOneMode", rotaryOptions.encoderOne.mode);
    writeDoc(doc, "encoderOnePPR", rotaryOptions.encoderOne.pulsesPerRevolution);
    writeDoc(doc, "encoderOneResetAfter", rotaryOptions.encoderOne.resetAfter);
    writeDoc(doc, "encoderOneAllowWrapAround", rotaryOptions.encoderOne.allowWrapAround);
    writeDoc(doc, "encoderOneMultiplier", rotaryOptions.encoderOne.multiplier);
    writeDoc(doc, "encoderTwoEnabled", rotaryOptions.encoderTwo.enabled);
    writeDoc(doc, "encoderTwoPinA", cleanPin(rotaryOptions.encoderTwo.pinA));
    writeDoc(doc, "encoderTwoPinB", cleanPin(rotaryOptions.encoderTwo.pinB));
    writeDoc(doc, "encoderTwoMode", rotaryOptions.encoderTwo.mode);
    writeDoc(doc, "encoderTwoPPR", rotaryOptions.encoderTwo.pulsesPerRevolution);
    writeDoc(doc, "encoderTwoResetAfter", rotaryOptions.encoderTwo.resetAfter);
    writeDoc(doc, "encoderTwoAllowWrapAround", rotaryOptions.encoderTwo.allowWrapAround);
    writeDoc(doc, "encoderTwoMultiplier", rotaryOptions.encoderTwo.multiplier);

    PCF8575Options& pcf8575Options = Storage::getInstance().getAddonOptions().pcf8575Options;
    writeDoc(doc, "PCF8575AddonEnabled", pcf8575Options.enabled);

    ReactiveLEDOptions& reactiveLEDOptions = Storage::getInstance().getAddonOptions().reactiveLEDOptions;
    writeDoc(doc, "ReactiveLEDAddonEnabled", reactiveLEDOptions.enabled);

    const AmiiboOptions& amiiboOptions = Storage::getInstance().getAddonOptions().amiiboOptions;
    writeDoc(doc, "AmiiboAddonEnabled", amiiboOptions.enabled);

    const NFCReaderOptions& nfcReaderOptions = Storage::getInstance().getAddonOptions().nfcReaderOptions;
    writeDoc(doc, "NFCReaderAddonEnabled", nfcReaderOptions.enabled);

    const DRV8833RumbleOptions& drv8833RumbleOptions = Storage::getInstance().getAddonOptions().drv8833RumbleOptions;
    writeDoc(doc, "DRV8833RumbleAddonEnabled", drv8833RumbleOptions.enabled);
    writeDoc(doc, "drv8833RumbleLeftMotorPin", cleanPin(drv8833RumbleOptions.leftMotorPin));
    writeDoc(doc, "drv8833RumbleRightMotorPin", cleanPin(drv8833RumbleOptions.rightMotorPin));
    writeDoc(doc, "drv8833RumbleMotorSleepPin", cleanPin(drv8833RumbleOptions.motorSleepPin));
    writeDoc(doc, "drv8833RumblePWMFrequency", drv8833RumbleOptions.pwmFrequency);
    writeDoc(doc, "drv8833RumbleDutyMin", drv8833RumbleOptions.dutyMin);
    writeDoc(doc, "drv8833RumbleDutyMax", drv8833RumbleOptions.dutyMax);

    TG16Options& tg16Options = Storage::getInstance().getAddonOptions().tg16Options;
    writeDoc(doc, "TG16padAddonEnabled", tg16Options.enabled);
    writeDoc(doc, "tg16PadOePin", cleanPin(tg16Options.oePin));
    writeDoc(doc, "tg16PadSelectPin", cleanPin(tg16Options.selectPin));
    writeDoc(doc, "tg16PadDataPin0", cleanPin(tg16Options.dataPin0));
    writeDoc(doc, "tg16PadDataPin1", cleanPin(tg16Options.dataPin1));
    writeDoc(doc, "tg16PadDataPin2", cleanPin(tg16Options.dataPin2));
    writeDoc(doc, "tg16PadDataPin3", cleanPin(tg16Options.dataPin3));

    const HETriggerOptions& heTriggerOptions = Storage::getInstance().getAddonOptions().heTriggerOptions;
    writeDoc(doc, "HETriggerEnabled", heTriggerOptions.enabled);
    writeDoc(doc, "muxChannels", heTriggerOptions.muxChannels);
    writeDoc(doc, "muxADCPin0", cleanPin(heTriggerOptions.muxADCPin0));
    writeDoc(doc, "muxADCPin1", cleanPin(heTriggerOptions.muxADCPin1));
    writeDoc(doc, "muxADCPin2", cleanPin(heTriggerOptions.muxADCPin2));
    writeDoc(doc, "muxADCPin3", cleanPin(heTriggerOptions.muxADCPin3));
    writeDoc(doc, "heTriggerSmoothing", heTriggerOptions.emaSmoothing);
    writeDoc(doc, "heTriggerSmoothingFactor", heTriggerOptions.smoothingFactor);
    writeDoc(doc, "separateSelectPins", heTriggerOptions.separateSelectPins);
    // Round so 3.8f is reported as 3.8, not 3.799999952.
    writeDoc(doc, "heTriggerSwitchTravel", std::round(heTriggerOptions.switchTravel * 100.0) / 100.0);
    doc.createNestedArray("muxes");
    for (int i = 0; i < 4; i++) {
        writeDoc(doc, "muxes", i, "selectPin0", cleanPin(heTriggerOptions.muxes[i].selectPin0));
        writeDoc(doc, "muxes", i, "selectPin1", cleanPin(heTriggerOptions.muxes[i].selectPin1));
        writeDoc(doc, "muxes", i, "selectPin2", cleanPin(heTriggerOptions.muxes[i].selectPin2));
        writeDoc(doc, "muxes", i, "selectPin3", cleanPin(heTriggerOptions.muxes[i].selectPin3));
    }

    const AbsoluteAnalogOptions& absoluteAnalogOptions = Storage::getInstance().getAddonOptions().absoluteAnalogOptions;
    writeDoc(doc, "AbsoluteAnalogAddonEnabled", absoluteAnalogOptions.enabled);
    for (int index = 0; index < ABSOLUTE_ANALOG_COUNT; index++) {
        writeDoc(doc, ABSOLUTE_ANALOG_KEYS[index].enabled, absoluteAnalogOptions.entries[index].enabled);
        writeDoc(doc, ABSOLUTE_ANALOG_KEYS[index].stick, absoluteAnalogOptions.entries[index].stick);
        writeDoc(doc, ABSOLUTE_ANALOG_KEYS[index].x, absoluteAnalogOptions.entries[index].x);
        writeDoc(doc, ABSOLUTE_ANALOG_KEYS[index].y, absoluteAnalogOptions.entries[index].y);
    }

    return serialize_json(doc);
}

std::string setMacroAddonOptions()
{
    DynamicJsonDocument doc = get_post_data();

    MacroOptions& macroOptions = Storage::getInstance().getAddonOptions().macroOptions;
    docToValue(macroOptions.macroBoardLedEnabled, doc, "macroBoardLedEnabled");

    JsonObject options = doc.as<JsonObject>();
    JsonArray macros = options["macroList"];
    int macrosIndex = 0;

    for (JsonObject macro : macros) {
        size_t macroLabelSize = sizeof(macroOptions.macroList[macrosIndex].macroLabel);
        strncpy(macroOptions.macroList[macrosIndex].macroLabel, macro["macroLabel"] | "", macroLabelSize - 1);
        macroOptions.macroList[macrosIndex].macroLabel[macroLabelSize - 1] = '\0';
        macroOptions.macroList[macrosIndex].macroType = macro["macroType"].as<MacroType>();
        macroOptions.macroList[macrosIndex].useMacroTriggerButton = macro["useMacroTriggerButton"].as<bool>();
        macroOptions.macroList[macrosIndex].macroTriggerButton = macro["macroTriggerButton"].as<uint32_t>();
        macroOptions.macroList[macrosIndex].enabled = macro["enabled"] == true;
        macroOptions.macroList[macrosIndex].exclusive = macro["exclusive"] == true;
        macroOptions.macroList[macrosIndex].interruptible = macro["interruptible"] == true;
        macroOptions.macroList[macrosIndex].showFrames = macro["showFrames"] == true;
        JsonArray macroInputs = macro["macroInputs"];
        int macroInputsIndex = 0;

        for (JsonObject input: macroInputs) {
            macroOptions.macroList[macrosIndex].macroInputs[macroInputsIndex].duration = input["duration"].as<uint32_t>();
            macroOptions.macroList[macrosIndex].macroInputs[macroInputsIndex].waitDuration = input["waitDuration"].as<uint32_t>();
            macroOptions.macroList[macrosIndex].macroInputs[macroInputsIndex].buttonMask = input["buttonMask"].as<uint32_t>();
            if (++macroInputsIndex >= MAX_MACRO_INPUT_LIMIT) break;
        }
        macroOptions.macroList[macrosIndex].macroInputs_count = macroInputsIndex;

        if (++macrosIndex >= MAX_MACRO_LIMIT)
            break;
    }

    macroOptions.macroList_count = MAX_MACRO_LIMIT;

    EventManager::getInstance().triggerEvent(new GPStorageSaveEvent(true));
    return serialize_json(doc);
}

std::string getMacroAddonOptions()
{
    const size_t capacity = JSON_OBJECT_SIZE(MacroOptions_msg.field_count) + JSON_ARRAY_SIZE(MAX_MACRO_LIMIT)
        + MAX_MACRO_LIMIT * (JSON_OBJECT_SIZE(Macro_msg.field_count) + sizeof(Macro::macroLabel)
        + JSON_ARRAY_SIZE(MAX_MACRO_INPUT_LIMIT)
        + MAX_MACRO_INPUT_LIMIT * JSON_OBJECT_SIZE(MacroInput_msg.field_count));
    DynamicJsonDocument doc(capacity);

    MacroOptions& macroOptions = Storage::getInstance().getAddonOptions().macroOptions;
    JsonArray macroList = doc.createNestedArray("macroList");

    writeDoc(doc, "macroBoardLedEnabled", macroOptions.macroBoardLedEnabled);

    for (int i = 0; i < MAX_MACRO_LIMIT; i++) {
        JsonObject macro = macroList.createNestedObject();
        macro["enabled"] = macroOptions.macroList[i].enabled ? 1 : 0;
        macro["exclusive"] = macroOptions.macroList[i].exclusive ? 1 : 0;
        macro["interruptible"] = macroOptions.macroList[i].interruptible ? 1 : 0;
        macro["showFrames"] = macroOptions.macroList[i].showFrames ? 1 : 0;
        macro["macroType"] = macroOptions.macroList[i].macroType;
        macro["useMacroTriggerButton"] = macroOptions.macroList[i].useMacroTriggerButton ? 1 : 0;
        macro["macroTriggerButton"] = macroOptions.macroList[i].macroTriggerButton;
        macro["macroLabel"] = macroOptions.macroList[i].macroLabel;

        JsonArray macroInputs = macro.createNestedArray("macroInputs");
        for (int j = 0; j < macroOptions.macroList[i].macroInputs_count; j++) {
            JsonObject macroInput = macroInputs.createNestedObject();
            macroInput["buttonMask"] = macroOptions.macroList[i].macroInputs[j].buttonMask;
            macroInput["duration"] = macroOptions.macroList[i].macroInputs[j].duration;
            macroInput["waitDuration"] = macroOptions.macroList[i].macroInputs[j].waitDuration;
        }
    }

    return serialize_json(doc);
}

std::string getFirmwareVersion()
{
    const size_t capacity = JSON_OBJECT_SIZE(10);
    DynamicJsonDocument doc(capacity);
    writeDoc(doc, "version", GP2040VERSION);
    writeDoc(doc, "boardArchitecture", GP2040PLATFORM);
    writeDoc(doc, "boardBuild", GP2040BUILD);
    writeDoc(doc, "boardBuildType", GP2040CONFIG);
    writeDoc(doc, "boardConfigLabel", BOARD_CONFIG_LABEL);
    writeDoc(doc, "boardConfigFileName", BOARD_CONFIG_FILE_NAME);
    writeDoc(doc, "boardConfig", GP2040_BOARDCONFIG);
    return serialize_json(doc);
}

std::string getMemoryReport()
{
    const size_t capacity = JSON_OBJECT_SIZE(10);
    DynamicJsonDocument doc(capacity);
    writeDoc(doc, "totalFlash", System::getTotalFlash());
    writeDoc(doc, "usedFlash", System::getUsedFlash());
    writeDoc(doc, "physicalFlash", Storage::getInstance().GetFlashSize());
    writeDoc(doc, "staticAllocs", System::getStaticAllocs());
    writeDoc(doc, "totalHeap", System::getTotalHeap());
    writeDoc(doc, "usedHeap", System::getUsedHeap());
    return serialize_json(doc);
}

static bool _abortGetHeldPins = false;

std::string getHeldPins()
{
    _abortGetHeldPins = false;
    DynamicJsonDocument doc(JSON_OBJECT_SIZE(100));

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

    auto heldPins = doc.createNestedArray("heldPins");
    for (uint32_t pin : heldPinsSet) heldPins.add(pin);

    return serialize_json(doc);
}

std::string abortGetHeldPins()
{
    _abortGetHeldPins = true;
    return {};
}

std::string getConfig()
{
    std::unique_ptr<Config> config(new Config);
    *config.get() = Storage::getInstance().getConfig();
    config->has_switchIdentitySeed = false;
    config->switchIdentitySeed.size = 0;
    return ConfigUtils::toJSON(*config.get());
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
            return DataAndStatusCode(getConfig(), HttpStatusCode::_200);
        }
        else
        {
            return DataAndStatusCode("{ \"error\": \"internal error while saving config\" }", HttpStatusCode::_500);
        }
    }
    else
    {
        return DataAndStatusCode("{ \"error\": \"invalid JSON document\" }", HttpStatusCode::_400);
    }
}

// This should be a storage feature
std::string resetSettings()
{
    Storage::getInstance().ResetSettings();
    const size_t capacity = JSON_OBJECT_SIZE(10);
    DynamicJsonDocument doc(capacity);
    doc["success"] = true;
    return serialize_json(doc);
}

#if !defined(NDEBUG)
std::string echo()
{
    DynamicJsonDocument doc = get_post_data();
    return serialize_json(doc);
}
#endif

std::string reboot() {
    DynamicJsonDocument doc = get_post_data();
    uint32_t bootMode = doc["bootMode"];
    System::BootMode systemBootMode = System::BootMode::DEFAULT;
    rebootModeToBootMode(bootMode, systemBootMode);
    EventManager::getInstance().triggerEvent(new GPRestartEvent((System::BootMode)systemBootMode));
    doc["success"] = true;
    return serialize_json(doc);
}

static std::string getJoystickCalibrationSample(Pin_t pinX, Pin_t pinY) {
    DynamicJsonDocument doc(JSON_OBJECT_SIZE(8));
    const bool validX = isAdcPin(pinX);
    const bool validY = isAdcPin(pinY);
    if (!Storage::getInstance().getAddonOptions().analogOptions.enabled) {
        doc["success"] = false;
        doc["error"] = "analog is not enabled";
    } else if ((!validX && pinX != -1) || (!validY && pinY != -1) || (!validX && !validY)) {
        doc["success"] = false;
        doc["error"] = "select valid ADC pins";
    } else {
        adc_init();
        doc["success"] = true;
        doc["pinX"] = pinX;
        doc["pinY"] = pinY;
        doc["x"] = readCalibrationSample(pinX);
        doc["y"] = readCalibrationSample(pinY);
    }
    return serialize_json(doc);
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
    const size_t capacity = JSON_OBJECT_SIZE(100);
    DynamicJsonDocument doc(capacity);
    JsonObject root = doc.to<JsonObject>();

    GpioMappings& gpioMappings = Storage::getInstance().getGpioMappings();

    JsonObject picoPins = root["pico"].to<JsonObject>();
    picoPins["minPin"] = 0;
    picoPins["maxPin"] = NUM_BANK0_GPIOS-1;

    JsonArray analogPins = picoPins.createNestedArray("analogPins");

    JsonArray availablePins = picoPins.createNestedArray("availablePins");
    for (Pin_t pin = 0; pin < (Pin_t)NUM_BANK0_GPIOS; pin++) {
        if (isAdcPin(pin)) analogPins.add(pin);
        availablePins.add(pin);
    }

    JsonObject usedPins = picoPins.createNestedObject("usedPins");
    usedPins["pin00"] = gpioMappings.pins[0].action;
    usedPins["pin01"] = gpioMappings.pins[1].action;
    usedPins["pin02"] = gpioMappings.pins[2].action;
    usedPins["pin03"] = gpioMappings.pins[3].action;
    usedPins["pin04"] = gpioMappings.pins[4].action;
    usedPins["pin05"] = gpioMappings.pins[5].action;
    usedPins["pin06"] = gpioMappings.pins[6].action;
    usedPins["pin07"] = gpioMappings.pins[7].action;
    usedPins["pin08"] = gpioMappings.pins[8].action;
    usedPins["pin09"] = gpioMappings.pins[9].action;
    usedPins["pin10"] = gpioMappings.pins[10].action;
    usedPins["pin11"] = gpioMappings.pins[11].action;
    usedPins["pin12"] = gpioMappings.pins[12].action;
    usedPins["pin13"] = gpioMappings.pins[13].action;
    usedPins["pin14"] = gpioMappings.pins[14].action;
    usedPins["pin15"] = gpioMappings.pins[15].action;
    usedPins["pin16"] = gpioMappings.pins[16].action;
    usedPins["pin17"] = gpioMappings.pins[17].action;
    usedPins["pin18"] = gpioMappings.pins[18].action;
    usedPins["pin19"] = gpioMappings.pins[19].action;
    usedPins["pin20"] = gpioMappings.pins[20].action;
    usedPins["pin21"] = gpioMappings.pins[21].action;
    usedPins["pin22"] = gpioMappings.pins[22].action;
    usedPins["pin23"] = gpioMappings.pins[23].action;
    usedPins["pin24"] = gpioMappings.pins[24].action;
    usedPins["pin25"] = gpioMappings.pins[25].action;
    usedPins["pin26"] = gpioMappings.pins[26].action;
    usedPins["pin27"] = gpioMappings.pins[27].action;
    usedPins["pin28"] = gpioMappings.pins[28].action;
    usedPins["pin29"] = gpioMappings.pins[29].action;
#if NUM_BANK0_GPIOS > 32
    usedPins["pin30"] = gpioMappings.pins[30].action;
    usedPins["pin31"] = gpioMappings.pins[31].action;
    usedPins["pin32"] = gpioMappings.pins[32].action;
    usedPins["pin33"] = gpioMappings.pins[33].action;
    usedPins["pin34"] = gpioMappings.pins[34].action;
    usedPins["pin35"] = gpioMappings.pins[35].action;
    usedPins["pin36"] = gpioMappings.pins[36].action;
    usedPins["pin37"] = gpioMappings.pins[37].action;
    usedPins["pin38"] = gpioMappings.pins[38].action;
    usedPins["pin39"] = gpioMappings.pins[39].action;
    usedPins["pin40"] = gpioMappings.pins[40].action;
    usedPins["pin41"] = gpioMappings.pins[41].action;
    usedPins["pin42"] = gpioMappings.pins[42].action;
    usedPins["pin43"] = gpioMappings.pins[43].action;
    usedPins["pin44"] = gpioMappings.pins[44].action;
    usedPins["pin45"] = gpioMappings.pins[45].action;
    usedPins["pin46"] = gpioMappings.pins[46].action;
    usedPins["pin47"] = gpioMappings.pins[47].action;
#endif

    return serialize_json(doc);
}

typedef std::string (*HandlerFuncPtr)();
static const std::pair<const char*, HandlerFuncPtr> handlerFuncs[] =
{
    { "/api/setDisplayOptions", setDisplayOptions },
    { "/api/setPreviewDisplayOptions", setPreviewDisplayOptions },
    { "/api/setGamepadOptions", setGamepadOptions },
    { "/api/setLedOptions", setLedOptions },
    { "/api/setAnimationButtonTestMode", setAnimationButtonTestMode },
    { "/api/setAnimationButtonTestState", setAnimationButtonTestState },
    { "/api/setAnimationButtonTestLights", setAnimationButtonTestLights },
    { "/api/clearAnimationButtonTestMode", clearAnimationButtonTestMode },
    { "/api/setAnimationProtoOptions", setAnimationProtoOptions },
    { "/api/getAnimationProtoOptions", getAnimationProtoOptions },
    { "/api/setLightsDataOptions", setLightsDataOptions },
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
    { "/api/setLightsToDefault", setLightsToDefault },
    { "/api/setPinMappings", setPinMappings },
    { "/api/setProfileOptions", setProfileOptions },
    { "/api/setPeripheralOptions", setPeripheralOptions },
    { "/api/getPeripheralOptions", getPeripheralOptions },
    { "/api/getI2CPeripheralMap", getI2CPeripheralMap },
    { "/api/setExpansionPins", setExpansionPins },
    { "/api/getExpansionPins", getExpansionPins },
    { "/api/setHETriggerCalibrations", setHETriggerCalibrations },
    { "/api/getHETriggerCalibrations", getHETriggerCalibrations },
    { "/api/getHETriggerVoltage", getHETriggerVoltage },
    { "/api/getHETriggerVoltages", getHETriggerVoltages },
    { "/api/setHETriggerOptions", setHETriggerOptions },
    { "/api/setReactiveLEDs", setReactiveLEDs },
    { "/api/getReactiveLEDs", getReactiveLEDs },
    { "/api/setKeyMappings", setKeyMappings },
    { "/api/setProfileKeyMappings", setProfileKeyMappings },
    { "/api/setAddonsOptions", setAddonOptions },
    { "/api/getAmiiboSlots", getAmiiboSlots },
    { "/api/setAmiiboSlotOptions", setAmiiboSlotOptions },
    { "/api/getAmiiboKeys", getAmiiboKeys },
    { "/api/setAmiiboKey", setAmiiboKey },
    { "/api/clearAmiiboKeys", clearAmiiboKeys },
    { "/api/setAmiiboSlot", setAmiiboSlot },
    { "/api/clearAmiiboSlot", clearAmiiboSlot },
    { "/api/getNFCReaderStatus", getNFCReaderStatus },
    { "/api/getNFCReaderOptions", getNFCReaderOptions },
    { "/api/setNFCReaderOptions", setNFCReaderOptions },
    { "/api/setMacroAddonOptions", setMacroAddonOptions },
    { "/api/setPS4Options", setPS4Options },
    { "/api/setWiiControls", setWiiControls },
    { "/api/setSplashImage", setSplashImage },
    { "/api/reboot", reboot },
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
    { "/api/getConfig", getConfig },
    { "/api/getJoystickCenter", getJoystickCenter },
    { "/api/getJoystickCenter2", getJoystickCenter2 },
    { "/api/getBoardDefinition", getBoardDefinition },
    { "/api/getBootModeOptions", getBootModeOptions },
    { "/api/setBootModeOptions", setBootModeOptions },
#if !defined(NDEBUG)
    { "/api/echo", echo },
#endif
};

typedef DataAndStatusCode (*HandlerFuncStatusCodePtr)();
static const std::pair<const char*, HandlerFuncStatusCodePtr> handlerFuncsWithStatusCode[] =
{
    { "/api/setConfig", setConfig },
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
