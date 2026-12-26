#include "Ssd1309ScreenDriver.h"
#include "config/ScreenDriverConfig.h"

#if ACTIVE_SCREEN_PROTOCOL == SCREEN_PROTOCOL_SSD1309
#include "config/controller/Esp32Pins.h"
#include <U8g2lib.h>

// U8G2_R0 = no rotation; last two args are SCL and SDA pins. NONAME0 and NONAME2 send
// the same init sequence and differ only in where the picture starts: NONAME2 begins
// two columns further right, which on this 2.42" module cuts the last two columns off
// every screen. Use NONAME2 only for a panel that loses its first two columns here.
static U8G2_SSD1309_128X64_NONAME0_F_HW_I2C ssd1309Display(U8G2_R0, U8X8_PIN_NONE, SCREEN_SCL_PIN, SCREEN_SDA_PIN);

Ssd1309ScreenDriver::Ssd1309ScreenDriver() : U8g2ScreenDriver(ssd1309Display) {}
#endif
