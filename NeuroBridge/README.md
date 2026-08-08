# NeuroBridge Firmware V1

Modular ESP32 Arduino firmware for the NeuroBridge EMG assistive-mobility controller.

## Arduino IDE dependencies

- ESP32 board package 2.x or newer
- Adafruit GFX Library
- Adafruit SSD1306
- TensorFlow Lite Micro, when deploying an exported model

Open `main.ino` from this directory. The project uses the ESP32 Arduino FreeRTOS runtime and creates independent EMG, inference, sensor, motor, safety, display, and button tasks. All queues are single-writer/single-reader or overwrite queues so stale actuator commands do not accumulate.

The checked-in `platformio.ini` is a reproducible ESP32 compile configuration. It requires only Adafruit GFX and Adafruit SSD1306 beyond the ESP32 Arduino core; `Wire.h` and `Preferences.h` are provided by the core.

## Required Arduino IDE libraries

Install these through Library Manager:

1. Adafruit GFX Library
2. Adafruit SSD1306

Adafruit BusIO is installed automatically as an Adafruit SSD1306 dependency. No separate MPU6050 library is required by the current I2C health-check driver. TensorFlow Lite Micro is not required while `model_data.h` is absent because the built-in dummy classifier remains active.

## Model deployment

The current workspace contains Keras models and normalization metadata but no exported `.tflite` byte array. The firmware therefore builds and runs with a conservative signal-envelope classifier and reports `modelLoaded() == false`. To deploy the trained model, convert it to a C byte array named `model_data.h`; the TinyML module is the only module that needs to be updated to invoke the chosen TFLM interpreter and arena.

## Hardware assumptions

Pin assignments are centralized in `pins.h`. The battery input assumes a divider with an 8:1 effective scale and a 0–3.3 V ADC range. Validate the divider, motor polarity, BTS7960 enable wiring, and emergency-stop circuitry on the actual wheelchair before connecting a driven mechanism.

This firmware is not a certified medical or mobility-safety product. Hardware emergency-stop circuitry, current limiting, redundant obstacle sensing, supervised validation, and a formal risk-management process are required before human use.
