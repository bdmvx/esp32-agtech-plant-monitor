idf_component_register(SRCS "plant-monitor.c"
                    INCLUDE_DIRS "."
                    REQUIRES BME280 esp_driver_i2c esp_driver_gpio)