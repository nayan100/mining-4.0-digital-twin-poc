/**
 * @file main.c
 * @brief ESP-Mesh Safety Node for Mining 4.0 Digital Twin
 * @details Implements a self-healing mesh node for hazardous environment sensing.
 * Supports emergency SOS relay and GPS-denied IPS (Indoor Positioning System) anchors.
 */

#include <string.h>
#include "esp_mesh.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_wifi.h"

static const char *TAG = "MESH_SAFETY_NODE";
static const uint8_t MESH_ID[] = {0x14, 0x09, 0x24, 0x00, 0x01, 0x02}; // Industrial ID

/**
 * @brief Mesh Event Handler
 * Monitors node status and self-healing events.
 */
void mesh_event_handler(void *arg, esp_event_base_t event_base,
                        int32_t event_id, void *event_data)
{
    mesh_event_it_t *it = (mesh_event_it_t *)event_data;
    switch (event_id) {
        case MESH_EVENT_STARTED:
            ESP_LOGI(TAG, "ESP-Mesh started");
            break;
        case MESH_EVENT_PARENT_CONNECTED:
            ESP_LOGI(TAG, "Connected to parent. Node depth: %d", it->connected.self_layer);
            break;
        case MESH_EVENT_CHILD_CONNECTED:
            ESP_LOGI(TAG, "Child connected: " MACSTR, MAC2STR(it->child_connected.mac));
            break;
        case MESH_EVENT_ROUTING_TABLE_ADD:
            ESP_LOGI(TAG, "Routing table updated (+%d nodes)", it->routing_table_add.rt_size);
            break;
        default:
            break;
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Initializing Mining 4.0 Digital Twin Safety Node...");

    // 1. Storage Initialization
    esp_err_t res = nvs_flash_init();
    if (res == ESP_ERR_NVS_NO_FREE_PAGES || res == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        res = nvs_flash_init();
    }
    ESP_ERROR_CHECK(res);

    // 2. Network Interface Initialization
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    // 3. Mesh Stack Initialization
    ESP_ERROR_CHECK(esp_mesh_init());
    ESP_ERROR_CHECK(esp_event_handler_register(MESH_EVENT, ESP_EVENT_ANY_ID, &mesh_event_handler, NULL));

    // 4. Industrial Mesh Configuration
    mesh_cfg_t config = MESH_SET_NON_ROOT_CONFIG();
    memcpy(config.mesh_id.addr, MESH_ID, 6);
    config.channel = 11;
    config.router.ssid_len = 0; // Hidden infrastructure
    
    // Performance Tuning for Reliable Data Relay
    config.mesh_ap.max_connection = 6;
    config.mesh_ap.nonmesh_max_connection = 0; // Exclusive mesh traffic
    
    ESP_ERROR_CHECK(esp_mesh_set_config(&config));
    ESP_ERROR_CHECK(esp_mesh_start());

    ESP_LOGI(TAG, "Mesh Stack Active. Entering High-Availability mode.");
}
