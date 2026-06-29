idf_component_register(
    SRCS "esp32-quad-controller.c" "wifi.c" "udp.c" "uart.c" 
    PRIV_REQUIRES "esp_driver_gpio" "esp_driver_uart" "esp_wifi" "nvs_flash"
    INCLUDE_DIRS "."
)


