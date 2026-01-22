# ESP32-C3 Thermistor Temperature Monitor with OLED Display and PID Heater Control

## Overview

This project reads the temperature from a thermistor connected to the ESP32-C3's ADC, calculates the temperature using the Steinhart–Hart equation, and displays the current temperature on an SSD1306 OLED display.  
A PID controller regulates a heating element (heater bed) to maintain a target temperature of 25 °C.

![ESP32-C3](images/image.png)

## Features

- Steinhart–Hart thermistor temperature calculation for accuracy.
- Support for ESP32-C3 12-bit ADC resolution (0–4095).
- OLED display output using the U8g2 library.
- PID control for maintaining a constant temperature.
- Works at 3.3 V supply voltage.
- Displays both current and target temperature.

## Hardware Requirements

- **ESP32-C3** development board.
- **SSD1306 I2C OLED Display** (128×64, using U8g2 library).
- **NTC Thermistor** (e.g. 100kΩ).
- **Fixed resistor** (100kΩ, pull-up resistor for voltage divider).
- **Heating element** (heater bed or similar) controlled via PWM output and MOSFET or relay.

![voltage_divider](https://i.sstatic.net/y3Pk4.gif)

## Wiring Diagram

1. **Thermistor + resistor voltage divider:**
   - Connect one leg of the thermistor to **3.3 V**.
   - Connect the other leg of the thermistor to **ADC pin** (e.g., `GPIO1`) AND one leg of the 100kΩ fixed resistor.
   - Connect the other leg of the fixed resistor to **GND**.

   This forms:  
   `3.3V --[Thermistor]-- ADC --[Resistor]-- GND`

2. **OLED Display (SSD1306 I2C):**
   - **VCC** → 3.3 V
   - **GND** → GND
   - **SCL** → ESP32-C3 GPIO6 (SCL)
   - **SDA** → ESP32-C3 GPIO5 (SDA)

3. **Heater Output:**
   - **GPIO0** → PWM input of MOSFET driver module / relay.
   - Heater element connected to power source via driver module.

## Software Setup

1. Install the **Arduino IDE** or PlatformIO.
2. Add **ESP32 board support** to the Arduino IDE boards manager.
3. Install required libraries:
   - [`U8g2`](https://github.com/olikraus/u8g2)
   - [`PID_v1`](https://playground.arduino.cc/Code/PIDLibrary/)

4. Load the provided code to your ESP32-C3:
   - `ThermistorPin` set to your ADC GPIO.
   - `HeaterPin` set to your chosen heater PWM output pin (GPIO0 in example).
   - Adjust `Kp`, `Ki`, `Kd` PID parameters for your hardware response.

## Operation

- The ESP32-C3 reads the thermistor voltage, calculates current temperature in °C.
- OLED displays:
  - Current (measured) temperature.
  - Target temperature (25 °C).
- PID logic updates PWM output to the heater to keep temperature stable.
- Serial monitor logs readings and PWM output.
