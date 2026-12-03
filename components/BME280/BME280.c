#include "BME280.h"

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

    return i2c_master_bus_add_device(bus, &dev_cfg, &dev->i2c_dev);

}
esp_err_t bme280_read_id(bme280_t *dev, uint8_t *chip_id)
{
    if (dev==NULL || chip_id ==NULL){
        return ESP_ERR_INVALID_ARG;
    }
    
    uint8_t reg= BME280_REG_ID;
    return i2c_master_transmit_receive(dev->i2c_dev, &reg, 1, chip_id, 1, 1000);
}