# For only ESP IDF framewor
idf_component_register(SRCS "main-idf.cpp" "motor.cpp" "softap.cpp" "udp_client.cpp"
                      INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/include"
                      REQUIRES esp_wifi lwip nvs_flash
                      )