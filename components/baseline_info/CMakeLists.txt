idf_component_register(
    SRCS "src/baseline_info.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES esp_system esp_psram heap log
)
