idf_component_register(SRCS "main.cpp" "softap.cpp" "udp_client.cpp"
                    PRIV_REQUIRES esp_wifi nvs_flash
                    INCLUDE_DIRS ".")
