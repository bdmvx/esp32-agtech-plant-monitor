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
#define BME280_REG_CALIB_00    0x88
#define BME280_REG_CALIB_26    0xE1
#define BME280_REG_DATA        0xF7

#define BME280_CHIP_ID         0x60

typedef struct{
        uint16_t dig_T1;
        int16_t dig_T2;
        int16_t dig_T3;

        uint16_t dig_P1;
        int16_t dig_P2;
        int16_t dig_P3;
        int16_t dig_P4;
        int16_t dig_P5;
        int16_t dig_P6;
        int16_t dig_P7;
        int16_t dig_P8;
        int16_t dig_P9;

        uint16_t dig_H1;
        int16_t dig_H2;
        int16_t dig_H3;
        int16_t dig_H4;
        int16_t dig_H5;
        int16_t dig_H6;
} bme280_calib_t;

typedef struct {
    i2c_master_dev_handle_t i2c_dev;
    bme280_calib_t calib;
    int32_t t_fine;//shared high-res temp value used to compensate P and H
} bme280_t;

esp_err_t bme280_init(bme280_t *dev, i2c_master_bus_handle_t bus, uint8_t addr);
esp_err_t bme280_read_id(bme280_t *dev, uint8_t *chip_id);

#endif