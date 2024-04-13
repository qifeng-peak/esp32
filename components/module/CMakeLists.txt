file(GLOB_RECURSE SOURCES ./*.c
                          gui/*.c
                          http/*.c
                          sntp/*.c
                          wifi/*.c)

idf_component_register(SRCS	${SOURCES}
                    INCLUDE_DIRS .
                                 gui/
                                 http/
                                 sntp/
                                 wifi/
                                 sdspi/
                                 recode/
                                 audio/
                    REQUIRES lvgl
                             lvgl_esp32_drivers
                             char_conversion
                             nvs_flash
                             esp_http_server
                             esp_http_client
                             spiffs
                             command_line
                             app
                             engine
                             esp_freetype)
