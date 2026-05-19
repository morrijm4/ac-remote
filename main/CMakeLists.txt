set(requires esp-tls nvs_flash esp_netif esp_http_server esp_driver_rmt)
idf_build_get_property(target IDF_TARGET)

if(${target} STREQUAL "linux")
    list(APPEND requires esp_stubs protocol_examples_common)
else()
    list(APPEND requires esp_wifi esp_eth)
endif()

idf_component_register(
    SRCS 
        "main.c" 
        "src/uri.c" 
        "src/ir.c"
        "src/handlers/hello.c"
        "src/handlers/echo.c"
        "src/handlers/transmit.c"
    INCLUDE_DIRS "./include"
    PRIV_REQUIRES ${requires})
