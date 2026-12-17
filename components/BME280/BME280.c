#include "BME280.h"

static esp_err_t bme280_read_calibration(bme280_t *dev)
{
    uint8_t reg1 = BME280_REG_CALIB_00;
    uint8_t buf1[26] = {0};
    esp_err_t err = i2c_master_transmit_receive(dev->i2c_dev, &reg1, 1, buf1, sizeof(buf1), 1000);
    if (err != ESP_OK) return err; 

    uint8_t reg2 = BME280_REG_CALIB_26;
    uint8_t buf2[7]={0};
    err = i2c_master_transmit_receive(dev->i2c_dev, &reg2, 1, buf2, sizeof(buf2), 1000);
    if(err!=ESP_OK) return err;

    dev->calib.dig_T1 = (uint16_t)((buf1[1]<< 8) | buf1[0]);
    dev->calib.dig_T2 = (int16_t)((buf1[3]<< 8) | buf1[2]);
    dev->calib.dig_T3 = (int16_t)((buf1[5]<< 8) | buf1[4]);

    dev->calib.dig_P1 = (uint16_t)((buf1[7]<< 8) | buf1[6]);
    dev->calib.dig_P2 = (int16_t)((buf1[9]<< 8) | buf1[8]);
    dev->calib.dig_P3 = (int16_t)((buf1[11]<< 8) | buf1[10]);
    dev->calib.dig_P4 = (int16_t)((buf1[13]<< 8) | buf1[12]);
    dev->calib.dig_P5 = (int16_t)((buf1[15]<< 8) | buf1[14]);
    dev->calib.dig_P6 = (int16_t)((buf1[17]<< 8) | buf1[16]);
    dev->calib.dig_P7 = (int16_t)((buf1[19]<< 8) | buf1[18]);
    dev->calib.dig_P8 = (int16_t)((buf1[21]<< 8) | buf1[20]);
    dev->calib.dig_P9 = (int16_t)((buf1[23]<< 8) | buf1[22]);

    dev->calib.dig_H1 = buf1[25];
    dev->calib.dig_H2 = (int16_t)((buf2[1]<< 8) | buf2[0]);
    dev->calib.dig_H3 = buf2[2];
    dev->calib.dig_H4 = (int16_t)(((int8_t)buf2[3]*16)+(buf2[4]& 0x0F));
    dev->calib.dig_H5 = (int16_t)(((int8_t)buf2[5] *16)+(buf2[4] >> 4));
    dev->calib.dig_H6 = (int8_t)buf2[6];


    return ESP_OK;
}

static esp_err_t bme280_write_register(bme280_t *dev, uint8_t reg, uint8_t value)
{
    uint8_t buf[2] = { reg, value };
    return i2c_master_transmit(dev->i2c_dev, buf, sizeof(buf), 1000);
}

esp_err_t bme280_set_config(bme280_t *dev)
{
    if (dev==NULL){
        return ESP_ERR_INVALID_ARG;
    }

    //HUMIDITY 1X
    esp_err_t err=bme280_write_register(dev, BME280_REG_CTRL_HUM, BME280_OSRS_X1);
    if (err != ESP_OK) return err;

    //IIR Filter Off
    err= bme280_write_register(dev, BME280_REG_CONFIG, (BME280_FILTER_OFF << 2));
    if (err != ESP_OK) return err;

    //TEMPERATURE 1X, PRESSURE 1X, SLEEP MODE
    uint8_t ctrl_meas = (BME280_OSRS_X1<<5) | 
                        (BME280_OSRS_X1<<2) |
                         BME280_MODE_SLEEP;
    return bme280_write_register(dev, BME280_REG_CTRL_MEAS, ctrl_meas);
}

esp_err_t bme280_init(bme280_t *dev, i2c_master_bus_handle_t bus, uint8_t addr)
{
    if (dev == NULL || bus ==NULL){
        return ESP_ERR_INVALID_ARG;
    }
    i2c_device_config_t dev_cfg ={
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = addr,
        .scl_speed_hz = 100000
    };

    esp_err_t err = i2c_master_bus_add_device(bus, &dev_cfg, &dev->i2c_dev);
    if(err!=ESP_OK){
        return err;
    }

    err=bme280_read_calibration(dev);
    if(err!=ESP_OK){
        return err;
    }

    return bme280_set_config(dev);
}
esp_err_t bme280_read_id(bme280_t *dev, uint8_t *chip_id)
{
    if (dev==NULL || chip_id ==NULL){
        return ESP_ERR_INVALID_ARG;
    }
    
    uint8_t reg= BME280_REG_ID;
    return i2c_master_transmit_receive(dev->i2c_dev, &reg, 1, chip_id, 1, 1000);
}

