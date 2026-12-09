# Bruce `dev` board profile — ESP32-D0WD

PlatformIO board profile used to build **Bruce (`dev` branch)** for a classic
ESP32-D0WD (4 MB). Drop this folder into a Bruce `dev` checkout under
`boards/esp32-d0wd-oled/` — `extra_configs = boards/*/*.ini` picks it up — then:

```
python -m platformio run -e esp32-d0wd-oled
```

Output: `Bruce-esp32-d0wd-oled.bin` (merged image, flash at `0x0`).

## Display

Bruce's full UI renders on the **128×64 I²C SSD1306 OLED** through Bruce's
**LovyanGFX** backend (`Panel_SSD1306` / `Bus_I2C`, set in the `.ini`). The panel
is monochrome, so colours map to on/off by luminance; `ROTATION=2` makes it read
upright and `TFT_INVERTION=true` matches the panel's polarity (both verified on
hardware). NRF24 and the serial interface also work over USB. NRF24 source is
shipped unmodified.

## NRF24L01 wiring (VSPI)

| NRF24 | ESP32 GPIO |
| --- | --- |
| SCK  | 18 |
| MISO | 19 |
| MOSI | 23 |
| CSN (CS/SS) | 5 |
| CE   | 4 |
| VCC  | V5 (adapter has its own 3V3 regulator) |
| GND  | GND |

`bruceConfigPins.NRF24_bus = {18, 19, 23, 5, 4}` — `{sck, miso, mosi, cs, ce}`.

## Buttons (to GND, internal pull-ups) — 3-button layout

| Button | GPIO | Bruce action |
| --- | --- | --- |
| OK   | 14 | Select |
| Up   | 32 | Prev |
| Down | 33 | Next |
| Up + Down | — | Back / Esc |

## Other pins

- OLED I²C (Bruce UI): SDA 21, SCL 22, addr 0x3C
- IR: TX 12 (strapping — keep LOW at boot), RX 13
- Free: 2, 15, 16, 17, 25, 26, 27
