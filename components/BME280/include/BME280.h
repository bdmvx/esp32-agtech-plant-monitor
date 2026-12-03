#ifndef BME280_H
#define BME280_H

#include <stdint.h>
#include "driver/i2c_master.h"
#include "esp_err.h"

#define BME280_I2C_ADDR_LOW    0x76 
#define BME280_I2C_ADDR_HIGH   0x77

#define BME280_REG_ID          0xD0
#define BME280_REG_RESET       0xE0
#define BME280_REG_CTRL_HUM    0xF2
#define BME280_REG_STATUS      0xF3
#define BME280_REG_CTRL_MEAS   0xF4
#define BME280_REG_CONFIG      0xF5

#define BME280_CHIP_ID         0x60

typedef struct {
    i2c_master_dev_handle_t i2c_dev;
} bme280_t;

esp_err_t bme280_init(bme280_t *dev, i2c_master_bus_handle_t bus, uint8_t addr);
esp_err_t bme280_read_id(bme280_t *dev, uint8_t *chip_id);

#endif