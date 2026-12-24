#include "st7789.h"

#if HAS_ST7789_DISPLAY

#include <algorithm>
#include <cstring>

#include "hardware/gpio.h"
#include "hardware/pwm.h"

#define ST7789_SLPOUT  0x11
#define ST7789_INVON   0x21
#define ST7789_DISPOFF 0x28
#define ST7789_DISPON  0x29
#define ST7789_CASET   0x2A
#define ST7789_RASET   0x2B
#define ST7789_RAMWR   0x2C
#define ST7789_MADCTL  0x36
#define ST7789_COLMOD  0x3A

#define ST7789_MADCTL_MY        0x80
#define ST7789_MADCTL_MX        0x40
#define ST7789_MADCTL_LANDSCAPE 0x70

// level 0 is always off and 255 is always on
#define ST7789_BACKLIGHT_WRAP 254

static const struct {
    uint8_t command;
    uint8_t length;
    uint8_t data[14];
} panelSetup[] = {
    { ST7789_COLMOD, 1, { 0x05 } }, // RGB565
    { 0xB2, 5, { 0x0C, 0x0C, 0x00, 0x33, 0x33 } }, // porch
    { 0xB7, 1, { 0x35 } }, // gate voltages
    { 0xBB, 1, { 0x35 } }, // VCOM
    { 0xC0, 1, { 0x2C } }, // LCM control
    { 0xC2, 1, { 0x01 } }, // VDV and VRH enable
    { 0xC3, 1, { 0x13 } }, // VRH
    { 0xC4, 1, { 0x20 } }, // VDV
    { 0xC6, 1, { 0x0F } }, // 60Hz
    { 0xD0, 2, { 0xA4, 0xA1 } }, // power control
    { 0xD6, 1, { 0xA1 } },
    { 0xE0, 14, { 0xF0, 0x00, 0x04, 0x04, 0x04, 0x05, 0x29, 0x33, 0x3E, 0x38, 0x12, 0x12, 0x28, 0x30 } }, // gamma
    { 0xE1, 14, { 0xF0, 0x07, 0x0A, 0x0D, 0x0B, 0x07, 0x28, 0x33, 0x3E, 0x36, 0x14, 0x14, 0x29, 0x32 } },
    { ST7789_INVON, 0, {} },
};

void GPGFX_ST7789::init(GPGFX_DisplayTypeOptions options) {
    _options = options;
    screenType = ScreenAlternatives::SCREEN_128x64_MAIN;
    lastFrameValid = false;
    lastTransferUs = 0;

    const int8_t outputs[] = { ST7789_PIN_CS, ST7789_PIN_DC, ST7789_PIN_RST };
    for (int8_t pin : outputs) {
        gpio_init(pin);
        gpio_put(pin, 1);
        gpio_set_dir(pin, GPIO_OUT);
    }

    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 16.0f);
    pwm_config_set_wrap(&config, ST7789_BACKLIGHT_WRAP);
    pwm_init(pwm_gpio_to_slice_num(ST7789_PIN_BL), &config, true);
    setBacklight(0);
    gpio_set_function(ST7789_PIN_BL, GPIO_FUNC_PWM);

    spi_init(ST7789_SPI_BLOCK, ST7789_SPI_SPEED);
    gpio_set_function(ST7789_PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(ST7789_PIN_MOSI, GPIO_FUNC_SPI);

    sleep_ms(10);
    gpio_put(ST7789_PIN_RST, 0);
    sleep_ms(20);
    gpio_put(ST7789_PIN_RST, 1);
    sleep_ms(120);

    // Same flip options as the OLEDs
    uint8_t rotation = ST7789_MADCTL_LANDSCAPE;
    if (_options.orientation == 1 || _options.orientation == 3) rotation ^= ST7789_MADCTL_MX;
    if (_options.orientation == 2 || _options.orientation == 3) rotation ^= ST7789_MADCTL_MY;

    writeCommand(ST7789_SLPOUT);
    sleep_ms(120);
    writeCommand(ST7789_MADCTL, &rotation, 1);
    for (const auto& step : panelSetup) {
        writeCommand(step.command, step.data, step.length);
    }

    fillScreen(_options.inverted ? ST7789_COLOR_ON : ST7789_COLOR_OFF);
    clear();
    drawBuffer(NULL);
    setPower(true);
}

void GPGFX_ST7789::setPower(bool isPowered) {
    _isPowered = isPowered;
    if (isPowered) {
        writeCommand(ST7789_DISPON);
        // never fully dark while on
        setBacklight(std::max<uint8_t>(_options.contrast, 16));
    } else {
        setBacklight(0);
        writeCommand(ST7789_DISPOFF);
    }
}

void GPGFX_ST7789::setBacklight(uint8_t level) {
    pwm_set_gpio_level(ST7789_PIN_BL, ST7789_BL_ACTIVE_LOW ? 255 - level : level);
}

void GPGFX_ST7789::writeCommand(uint8_t command, const uint8_t* data, size_t length) {
    gpio_put(ST7789_PIN_DC, 0);
    gpio_put(ST7789_PIN_CS, 0);
    spi_write_blocking(ST7789_SPI_BLOCK, &command, 1);
    if (length > 0) {
        gpio_put(ST7789_PIN_DC, 1);
        spi_write_blocking(ST7789_SPI_BLOCK, data, length);
    }
    gpio_put(ST7789_PIN_CS, 1);
}

void GPGFX_ST7789::setWindow(uint16_t x, uint16_t y, uint16_t width, uint16_t height) {
    const uint16_t x1 = x + ST7789_OFFSET_X;
    const uint16_t x2 = x1 + width - 1;
    const uint16_t y1 = y + ST7789_OFFSET_Y;
    const uint16_t y2 = y1 + height - 1;
    const uint8_t columns[] = { (uint8_t)(x1 >> 8), (uint8_t)x1, (uint8_t)(x2 >> 8), (uint8_t)x2 };
    const uint8_t rows[] = { (uint8_t)(y1 >> 8), (uint8_t)y1, (uint8_t)(y2 >> 8), (uint8_t)y2 };
    writeCommand(ST7789_CASET, columns, sizeof(columns));
    writeCommand(ST7789_RASET, rows, sizeof(rows));
    writeCommand(ST7789_RAMWR);
}

void GPGFX_ST7789::fillScreen(uint16_t color) {
    for (uint16_t x = 0; x < ST7789_WIDTH; x++) {
        lineBuffer[x * 2] = color >> 8;
        lineBuffer[x * 2 + 1] = color & 0xFF;
    }

    setWindow(0, 0, ST7789_WIDTH, ST7789_HEIGHT);
    gpio_put(ST7789_PIN_DC, 1);
    gpio_put(ST7789_PIN_CS, 0);
    for (uint16_t y = 0; y < ST7789_HEIGHT; y++) {
        spi_write_blocking(ST7789_SPI_BLOCK, lineBuffer, sizeof(lineBuffer));
    }
    gpio_put(ST7789_PIN_CS, 1);
}

void GPGFX_ST7789::drawColor(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const LineCallback& line) {
    static uint16_t pixels[ST7789_WIDTH];
    showingColor = true;
    setWindow(x, y, width, height);
    gpio_put(ST7789_PIN_DC, 1);
    gpio_put(ST7789_PIN_CS, 0);
    for (uint16_t row = y; row < y + height; row++) {
        line(x, row, width, pixels);
        for (uint16_t i = 0; i < width; i++) {
            lineBuffer[i * 2] = pixels[i] >> 8;
            lineBuffer[i * 2 + 1] = pixels[i] & 0xFF;
        }
        spi_write_blocking(ST7789_SPI_BLOCK, lineBuffer, width * 2);
    }
    gpio_put(ST7789_PIN_CS, 1);
}

void GPGFX_ST7789::drawBuffer(uint8_t* pBuffer) {
    if (pBuffer == NULL) pBuffer = frameBuffer;
    if (showingColor) {
        showingColor = false;
        lastFrameValid = false;
        fillScreen(_options.inverted ? ST7789_COLOR_ON : ST7789_COLOR_OFF);
    }
    if (lastFrameValid && memcmp(pBuffer, lastFrameBuffer, MAX_SCREEN_SIZE) == 0) {
        sleep_us(lastTransferUs);
        return;
    }

    const uint32_t startedUs = time_us_32();
    const uint16_t onColor = _options.inverted ? ST7789_COLOR_OFF : ST7789_COLOR_ON;
    const uint16_t offColor = _options.inverted ? ST7789_COLOR_ON : ST7789_COLOR_OFF;

    for (uint16_t page = 0; page < PAGE_COUNT; page++) {
        const uint8_t* source = &pBuffer[page * MAX_SCREEN_WIDTH];
        uint8_t* previous = &lastFrameBuffer[page * MAX_SCREEN_WIDTH];
        if (lastFrameValid && memcmp(source, previous, MAX_SCREEN_WIDTH) == 0) continue;
        memcpy(previous, source, MAX_SCREEN_WIDTH);

        setWindow(LEFT, TOP + (page * 8 * SCALE), MAX_SCREEN_WIDTH * SCALE, 8 * SCALE);
        gpio_put(ST7789_PIN_DC, 1);
        gpio_put(ST7789_PIN_CS, 0);
        for (uint8_t bit = 0; bit < 8; bit++) {
            uint8_t* out = lineBuffer;
            for (uint16_t x = 0; x < MAX_SCREEN_WIDTH; x++) {
                const uint16_t color = ((previous[x] >> bit) & 0x01) ? onColor : offColor;
                for (uint8_t i = 0; i < SCALE; i++) {
                    *out++ = color >> 8;
                    *out++ = color & 0xFF;
                }
            }
            for (uint8_t i = 0; i < SCALE; i++) {
                spi_write_blocking(ST7789_SPI_BLOCK, lineBuffer, MAX_SCREEN_WIDTH * SCALE * 2);
            }
        }
        gpio_put(ST7789_PIN_CS, 1);
    }

    lastFrameValid = true;
    lastTransferUs = time_us_32() - startedUs;
}

#endif
