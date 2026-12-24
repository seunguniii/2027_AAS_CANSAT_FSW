#include <iostream>
#include <cstdio>
#include <cstdint>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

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

    const Msg::Node gcs_telemetry_node{Node::Address{GCS_MCU, Node::ID::TELEMETRY}};
    const Msg::Node ctr_command_node{Node::Address{CTR_MCU, Node::ID::COMMAND}};
    const Msg::Node pq_command_node{Node::Address{PQ_MCU, Node::ID::COMMAND}};
}

extern "C" void app_main()
{
    std::cout << TAG << "Initializing GCS..." << std::endl;

    if (!Msg::detail::beginESPNOW()) {
        std::cout << TAG << " ESP-NOW initialization failed." << std::endl;
        return;
    }
    std::cout << TAG << " ESP-NOW initialized." << std::endl;

    if (!Port::begin()) {
        std::cout << TAG << " USB Port initialization failed." << std::endl;
        return;
    }
    std::cout << TAG << " USB Port initialized." << std::endl;

    std::cout << TAG << " GCS MCU: " << static_cast<unsigned>(GCS_MCU) << std::endl;
    std::cout << TAG << "CTR command destination: \n"
                << "        MCU  = " << static_cast<unsigned>(CTR_MCU) << "\n"
                << "        Node = " << static_cast<unsigned>(Node::ID::COMMAND) << std::endl;
    std::cout << TAG << "PQ command destination: \n"
                << "        MCU  = " << static_cast<unsigned>(PQ_MCU) << "\n"
                << "        Node = " << static_cast<unsigned>(Node::ID::COMMAND) << std::endl;

    std::cout << TAG << " GCS started." << std::endl;

  while (true) {
    Bridge::forwardFromESPNOW(gcs_telemetry_node);
    Bridge::forwardFromUSB(ctr_command_node);
    //Bridge::forwardFromUSB(pq_command_node); TODO ctr/pq logic
    
    vTaskDelay(1);
  }
}
