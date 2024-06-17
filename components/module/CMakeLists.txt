file(GLOB_RECURSE SOURCES ./*.c
                          gui/*.c
                          http/*.c
                          sntp/*.c
                          audio/*.c
                          audio/http_mp3/*.c
                          audio/local_mp3/*.c
                          audio/local_wav/*.c
                          mem/*.c
                          font/*.c
                          nvs/*.c
                          recode/*.c
                          sdspi/*.c
                          spiffs/*.c
                          websocket/*.c)

idf_component_register(SRCS	${SOURCES}
                    INCLUDE_DIRS .
                                 gui/
                                 http/
                                 sntp/
                                 wifi/
                                 sdspi/
                                 recode/
                                 audio/
                                 audio/http_mp3/
                                 audio/local_mp3/
                                 audio/local_wav/
                                 font/
                                 nvs/
                                 spiffs/
                                 websocket/
                    REQUIRES lvgl
                             lvgl_esp32_drivers
                             nvs_flash
                             esp_http_server
                             esp_http_client
                             esp_websocket_client
                             spiffs
                             command_line
                             app
                             engine
                             esp_freetype
                             mbedtls
                             ringbuffer
                             helix)
