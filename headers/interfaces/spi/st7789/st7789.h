#ifndef _GPGFX_ST7789_H_
#define _GPGFX_ST7789_H_

#include <functional>

#include "BoardConfig.h"
#include "tiny_ssd1306.h"
#include "hardware/spi.h"

#ifndef HAS_ST7789_DISPLAY
#define HAS_ST7789_DISPLAY 0
#endif

#ifndef ST7789_SPI_BLOCK
#define ST7789_SPI_BLOCK spi0
#endif

#ifndef ST7789_SPI_SPEED
#define ST7789_SPI_SPEED (40 * 1000 * 1000)
#endif

#ifndef ST7789_PIN_BL
#define ST7789_PIN_BL -1
#endif

#ifndef ST7789_PIN_RST
#define ST7789_PIN_RST -1
#endif

#ifndef ST7789_PIN_DC
#define ST7789_PIN_DC -1
#endif

#ifndef ST7789_PIN_CS
#define ST7789_PIN_CS -1
#endif

#ifndef ST7789_PIN_SCK
#define ST7789_PIN_SCK -1
#endif

#ifndef ST7789_PIN_MOSI
#define ST7789_PIN_MOSI -1
#endif

#ifndef ST7789_BL_ACTIVE_LOW
#define ST7789_BL_ACTIVE_LOW 0
#endif

// Landscape size, and where the visible area starts in the controller's memory
#ifndef ST7789_WIDTH
#define ST7789_WIDTH 320
#endif

#ifndef ST7789_HEIGHT
#define ST7789_HEIGHT 172
#endif

#ifndef ST7789_OFFSET_X
#define ST7789_OFFSET_X 0
#endif

#ifndef ST7789_OFFSET_Y
#define ST7789_OFFSET_Y 34
#endif

#ifndef ST7789_COLOR_ON
#define ST7789_COLOR_ON 0xFFFF
#endif

#ifndef ST7789_COLOR_OFF
#define ST7789_COLOR_OFF 0x0000
#endif

// Draws the same 128x64 buffer as the OLED driver, doubled and centered on the panel
class GPGFX_ST7789 : public GPGFX_TinySSD1306 {
    public:
        GPGFX_ST7789() {}
        ~GPGFX_ST7789() {}

        void init(GPGFX_DisplayTypeOptions options) override;
        void setPower(bool isPowered) override;
        void drawBuffer(uint8_t *pBuffer) override;

        std::vector<uint8_t> getDeviceAddresses() const override { return {}; }

        // Full color, line by line. The callback fills one line of RGB565 pixels.
        typedef std::function<void(uint16_t x, uint16_t y, uint16_t width, uint16_t* out)> LineCallback;
        void drawColor(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const LineCallback& line);
        bool isShowingColor() const { return showingColor; }

        bool isSPI() override { return true; }
        bool isI2C() override { return false; }
    private:
        static const uint16_t SCALE = 2;
        static const uint16_t PAGE_COUNT = MAX_SCREEN_HEIGHT / 8;
        static const uint16_t LEFT = (ST7789_WIDTH - (MAX_SCREEN_WIDTH * SCALE)) / 2;
        static const uint16_t TOP = (ST7789_HEIGHT - (MAX_SCREEN_HEIGHT * SCALE)) / 2;

        void writeCommand(uint8_t command, const uint8_t* data = nullptr, size_t length = 0);
        void setWindow(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
        void fillScreen(uint16_t color);
        void setBacklight(uint8_t level);

        bool showingColor = false;
        uint8_t lineBuffer[ST7789_WIDTH * 2];
};

#endif
