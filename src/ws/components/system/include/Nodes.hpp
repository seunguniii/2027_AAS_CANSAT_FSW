#pragma once

#include <cstdint>

namespace MCU{enum class ID: std::uint8_t;}

namespace Node{

  //ADD NODES HERE
  enum class ID : uint8_t {
    //flight logic (0-16)
    SUPER = 0,
    TELEMETRY = 1,
    COMMAND = 2,
    SENSOR = 3,
    ACTUATOR = 4,
    GIMBAL = 5,
    //TODO actuator, logger etc
    
    //TODO gcs
    
    //test (200-255)
    HEADER_TEST = 200,
    
    MSG_LOCAL_NODE0_TEST = 201,
    MSG_LOCAL_NODE1_TEST = 202,
    
    MSG_ESPNOW_TEST = 203,
  };
  
  struct Address {
    MCU::ID mcu;
    Node::ID node;
  };
  
  static_assert(sizeof(Address) == 2);
}
