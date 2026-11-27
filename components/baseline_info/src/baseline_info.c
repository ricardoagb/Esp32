#include "baseline_info.h"

#include "esp_log.h"
#include "esp_system.h"
#include "esp_psram.h"
#include "esp_heap_caps.h"
#include "esp_idf_version.h"
#include "sdkconfig.h"

static const char *TAG = "baseline";

static const char *reset_reason_to_str(esp_reset_reason_t reason)
{
    switch (reason) {
    case ESP_RST_POWERON:   return "POWERON";
    case ESP_RST_EXT:       return "EXT_PIN";
    case ESP_RST_SW:        return "SOFTWARE";
    case ESP_RST_PANIC:     return "PANIC";
    case ESP_RST_INT_WDT:   return "INT_WDT";
    case ESP_RST_TASK_WDT:  return "TASK_WDT";
    case ESP_RST_WDT:       return "OTHER_WDT";
    case ESP_RST_DEEPSLEEP: return "DEEPSLEEP";
    case ESP_RST_BROWNOUT:  return "BROWNOUT";
    case ESP_RST_USB:       return "USB";
    default:                return "UNKNOWN";
    }
}

void baseline_info_print(void)
{
    esp_reset_reason_t reason = esp_reset_reason();

    ESP_LOGI(TAG, "Firmware version : %s", CONFIG_BASELINE_FW_VERSION);
    ESP_LOGI(TAG, "ESP-IDF version  : %s", esp_get_idf_version());
    ESP_LOGI(TAG, "Reset reason     : %s (%d)", reset_reason_to_str(reason), (int)reason);
    ESP_LOGI(TAG, "Free heap        : %u bytes", (unsigned)esp_get_free_heap_size());
    ESP_LOGI(TAG, "PSRAM size       : %u bytes", (unsigned)esp_psram_get_size());

#if CONFIG_BASELINE_VERBOSE
    ESP_LOGI(TAG, "Min free heap    : %u bytes", (unsigned)esp_get_minimum_free_heap_size());
    ESP_LOGI(TAG, "Free internal RAM: %u bytes",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
    ESP_LOGI(TAG, "Free PSRAM       : %u bytes",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
#endif
}
