file(GLOB_RECURSE SOURCES ./*.c)

idf_component_register(SRCS	${SOURCES}
                    INCLUDE_DIRS .
                    REQUIRES  lvgl
                              lvgl_esp32_drivers
                              char_conversion
                              nvs_flash
                              esp_http_server
                              esp_http_client
                              spiffs)
