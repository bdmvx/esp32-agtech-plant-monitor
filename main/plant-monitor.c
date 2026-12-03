#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "BME280.h"

#define I2C_SDA GPIO_NUM_21
#define I2C_SCL GPIO_NUM_22

static const char *TAG = "PLANT_MONITOR";

void app_main(void)
{  
    ESP_LOGI(TAG, "Plant Monitor Starting..");
    i2c_master_bus_config_t bus_cfg ={
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_NUM_0,
        .scl_io_num= I2C_SCL,
        .sda_io_num = I2C_SDA,
        .glitch_ignore_cnt =7,
        .flags.enable_internal_pullup =true,
    };

    i2c_master_bus_handle_t bus_handle = NULL;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus_handle));

    //initializing bme
    bme280_t bme;
    ESP_ERROR_CHECK(bme280_init(&bme, bus_handle, BME280_I2C_ADDR_LOW));
    
    //Verify id
    uint8_t id=0;
    ESP_ERROR_CHECK(bme280_read_id(&bme, &id));

    if(id==BME280_CHIP_ID){
        ESP_LOGI(TAG, "BME280 FOUND! CHIP ID: 0x%02X",id );
    } else{
        ESP_LOGE(TAG, "Unexpected Chip ID: 0x%02X (expected 0x60)", id);
    }
}
