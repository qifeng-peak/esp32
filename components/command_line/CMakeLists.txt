file(GLOB_RECURSE SOURCES ./*.c
                          cmd/*.c)

idf_component_register(SRCS	${SOURCES}
                    INCLUDE_DIRS .
                                 cmd/
                    REQUIRES console
                             nvs_flash
                             spi_flash
                             fatfs
                             module)
