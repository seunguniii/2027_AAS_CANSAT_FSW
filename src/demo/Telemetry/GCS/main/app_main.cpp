#include <iostream>
#include <cstdio>
#include <cstdint>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

#include "MCU.hpp"
#include "Msg.hpp"
#include "MsgESPNOW.hpp"
#include "Port.hpp"
#include "Bridge.hpp"

namespace {
    constexpr char TAG[] = "[GCS]";

    constexpr MCU::ID GCS_MCU = MCU::ID::ESP_CAM_0;
    constexpr MCU::ID CTR_MCU = MCU::ID::ESP1;
    constexpr MCU::ID PQ_MCU = MCU::ID::ESP_CAM_1;

    const Msg::Node gcs_telemetry_node{
        Node::Address{GCS_MCU, Node::ID::TELEMETRY}
    };

    const Msg::Node ctr_command_node{
        Node::Address{CTR_MCU, Node::ID::COMMAND}
    };

    const Msg::Node pq_command_node{
        Node::Address{PQ_MCU, Node::ID::COMMAND}
    };
}

extern "C" void app_main()
{
    ESP_LOGI(TAG, "Initializing GCS...");

    // Initialize ESP-NOW.
    if (!Msg::detail::beginESPNOW()) {
        ESP_LOGE(TAG, "ESP-NOW initialization FAILED.");
        return;
    }

    ESP_LOGI(TAG, "ESP-NOW initialized.");

    // Initialize USB Serial/JTAG.
    if (!Port::begin()) {
        ESP_LOGE(TAG, "USB Port initialization FAILED.");
        return;
    }

    ESP_LOGI(TAG, "USB Port initialized.");

    ESP_LOGI(TAG, "GCS MCU: %u",
             static_cast<unsigned>(GCS_MCU));

    ESP_LOGI(TAG, "CTR command destination: MCU=%u, Node=%u",
             static_cast<unsigned>(CTR_MCU),
             static_cast<unsigned>(Node::ID::COMMAND));

    ESP_LOGI(TAG, "PQ command destination: MCU=%u, Node=%u",
             static_cast<unsigned>(PQ_MCU),
             static_cast<unsigned>(Node::ID::COMMAND));

    ESP_LOGI(TAG, "Starting bridge main loop.");

    uint32_t loop_count = 0;
    TickType_t last_report = xTaskGetTickCount();

    while (true) {

        // ESP-NOW -> USB telemetry
        Bridge::forwardFromESPNOW(gcs_telemetry_node);

        // USB -> ESP-NOW commands (CTR)
        Bridge::forwardFromUSB(ctr_command_node);

        loop_count++;

        // Report main-loop activity once per second.
        const TickType_t now = xTaskGetTickCount();

        if ((now - last_report) >= pdMS_TO_TICKS(1000)) {
            ESP_LOGI(TAG,
                     "Main loop alive. Iterations in last second: %lu",
                     static_cast<unsigned long>(loop_count));

            loop_count = 0;
            last_report = now;
        }

        vTaskDelay(1);
    }
}
