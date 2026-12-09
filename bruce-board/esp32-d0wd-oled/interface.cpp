// =====================================================================================
//  boards/esp32-d0wd-oled/interface.cpp
//
//  ESP32-D0WD (classic, 4 MB) with an NRF24L01 on VSPI and 3 push buttons.
//  Display is a 128x64 I2C SSD1306 OLED, driven via Bruce's LovyanGFX backend
//  (Panel_SSD1306 / Bus_I2C, see the .ini). The real Bruce UI renders on it,
//  monochrome. NRF24 runs on VSPI.
//
//  NRF24 (VSPI):  SCK=18  MISO=19  MOSI=23  CSN=5  CE=4  VCC=V5
//  Buttons (GND): Up=32 (Prev)  Down=33 (Next)  OK=14 (Sel)  Up+Down=Esc
//  I2C OLED:      SDA=21  SCL=22  0x3C
// =====================================================================================

#include "core/powerSave.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <interface.h>

#define BTN_PREV 32 // Up
#define BTN_NEXT 33 // Down
#define BTN_SEL 14  // OK

// 3-button layout: btn1=Prev, btn2=Next, btn3=Sel; Prev+Next together = Esc.
static DeviceButtons buttonsCfg() {
    DeviceButtons cfg;
    cfg.btn1 = BTN_PREV;
    cfg.btn2 = BTN_NEXT;
    cfg.btn3 = BTN_SEL;
    cfg.pullup = true;       // buttons wired to GND, internal pull-ups
    cfg.activeHigh = false;
    return cfg;
}

/***************************************************************************************
** _setup_gpio() -- pins + input HAL. Runs before display and filesystem.
***************************************************************************************/
void _setup_gpio() {
    // I2C (Grove / external) -- same pins as the OLED bus
    bruceConfigPins.i2c_bus = {(gpio_num_t)21, (gpio_num_t)22}; // sda, scl

    // Single-pin IR
    bruceConfigPins.irTx = 12;
    bruceConfigPins.irRx = 13;

    // One-pin 433 MHz (no dedicated HW -- parked on free pins)
    bruceConfigPins.rfTx = 25;
    bruceConfigPins.rfRx = 26;

    // UART / GPS / BadUSB on the free UART0-adjacent pins
    bruceConfigPins.uart_bus = {(gpio_num_t)3, (gpio_num_t)1};   // rx, tx
    bruceConfigPins.gps_bus = {(gpio_num_t)3, (gpio_num_t)1};    // rx, tx
    bruceConfigPins.badusb_bus = {(gpio_num_t)3, (gpio_num_t)1}; // rx, tx

    // VSPI bus shared by NRF24 (and the phantom TFT). sck=18, miso=19, mosi=23.
    bruceConfigPins.outer_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};
    bruceConfigPins.PN532_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, GPIO_NUM_NC};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)26, (gpio_num_t)25, GPIO_NUM_NC
    }; // sck,miso,mosi,cs,gdo0,gdo2 (no CC1101 HW on this board)

    // NRF24L01 -- the point of this board.
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)5, (gpio_num_t)4
    }; // sck,miso,mosi,cs(ss),ce

    // Keep the NRF24 chip-select (CSN=5) parked HIGH so the VSPI bus is quiet at boot.
    pinMode(5, OUTPUT);
    digitalWrite(5, HIGH);

    // 3 physical buttons
    hal_buttons_init(buttonsCfg(), 3);

    Serial.begin(115200);
}

/***************************************************************************************
** _post_setup_gpio() -- display + storage are up.
***************************************************************************************/
void _post_setup_gpio() {
    // SSD1306 has no backlight pin; nothing to attach.
}

void _setBrightness(uint8_t brightval) { (void)brightval; }

/***************************************************************************************
** InputHandler() -- no weak default; every board must provide one.
***************************************************************************************/
void InputHandler(void) { hal_buttons_poll_3(buttonsCfg()); }

void powerOff() { esp_deep_sleep_start(); }

void goToDeepSleep() { esp_deep_sleep_start(); }

void checkReboot() {}
