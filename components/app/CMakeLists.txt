file(GLOB_RECURSE SOURCES ./*.c
                          home_page/*.c
                          weather_page/*.c
                          wifi_page/*.c
                          time_page/*.c
                          setting_page/*.c
                          mp3_page/*.c)

idf_component_register(SRCS	${SOURCES}
                    INCLUDE_DIRS .
                                 weather_page/
                                 home_page/
                                 wifi_page/
                                 time_page/
                                 setting_page/
                                 mp3_page/
                    REQUIRES lvgl
                             lvgl_esp32_drivers
                             module
                             esp_freetype
                             json)
