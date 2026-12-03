# ESP32 Plant & Microclimate Monitor

An ESP32-based environmental monitoring system built with **ESP-IDF (C)** and **FreeRTOS**, using the **BME280** and **BH1750** over I2C to track temperature, humidity, barometric pressure, and ambient light levels over time.

## Engineering Goals & Roadmap
- [x] **I2C Bus Bring-Up:** Configure the ESP-IDF `i2c_master` driver and verify sensor communication
- [ ] **Datasheet-Driven Drivers:** Implement custom register-level drivers for the BME280 (calibration compensation) and BH1750 (lux measurement)
- [ ] **Agronomic Telemetry:** Calculate Vapor Pressure Deficit (VPD) and light exposure metrics on-chip
- [ ] **RTOS Architecture:** Decouple sensor sampling and data logging using FreeRTOS tasks and queues
- [ ] **Power Optimization:** Implement ESP32 Deep Sleep duty cycling and sensor power gating for battery operation

## Hardware & Wiring
* **MCU:** ESP32
* **Temp / Humidity / Pressure Sensor:** Bosch BME280 (I2C)
* **Ambient Light Sensor:** ROHM BH1750 (I2C)
* **Prototyping:** Breadboard & jumper wires

| Sensor Pin | ESP32 GPIO | Notes |
| :--- | :--- | :--- |
| VCC | 3.3V | Shared power rail |
| GND | GND | Common ground |
| SDA | GPIO 21 | Shared I2C data line |
| SCL | GPIO 22 | Shared I2C clock line |
