#pragma once

#include <cstdint>
#include <cstring>

#include "States.hpp"
#include "Nodes.hpp"
#include "CRC.hpp"
#include "Msg.hpp"


namespace CMD{
  enum class Verb: uint8_t{
    START = 0,
    STOP = 1,
    KILL = 2,
    
    REBOOT = 5,
    
    CALIBRATE = 50,
    
    ENABLE = 100,
    ACTIVATE = 101,
    
    SEND = 200,
    
    TEST = 254,
    INITIAL = 255,
  };
  
  
  enum class Noun: uint8_t{
    TASK = 0,
    MCU = 1,
    
    ALTITUDE = 50,
    IMU = 51,
    CLOCK = 52,
    
    FLIGHTMODE = 100,
    MECHANISM = 150,
    
    SIMALT = 200,
    
    TEST = 254,
    INITIAL = 255,
  };
  
  //FreeRTOS ID, different from Node::ID
  enum class TaskID: uint32_t{
    SENSORS = 50,
    TELEMETRY = 60
    //COMMAND
  };
  
  
  struct __attribute__((__packed__)) CMD{//12 bytes
    Node::Address rx_addr;	//2 bytes	final destination of cmd
    				//		packet.header.receiver will have immediate destination(cmd parser etc)
    uint16_t sequence_number;	//2 bytes
    
    Verb verb;			//1 byte
    Noun noun;			//1 byte
    uint32_t param;		//4 bytes
    
    uint16_t crc;		//2 bytes
  };
  
  
  struct __attribute__((__packed__)) Ack{//8bytes
    uint16_t sequence_number;	//2 bytes
    Verb verb;			//1 byte
    Noun noun;			//1 byte
    uint32_t param;		//4 bytes
  };
  
  
  struct __attribute__((__packed__)) SCI{//4bytes
    uint16_t sequence_number;	//2 bytes
    uint16_t param;		//2 bytes
  };
  
  enum class RxResult: uint8_t{
    ACCEPTED = 0,
    
    NO_PACKET = 1,
    INVALID_CRC = 2,
    INVALID_CMD = 3,
    INVALID_DESTINATION = 4,
  };
  
  RxResult getCMD(const Msg::Node& my_node, CMD& cmd);
  bool validateCMD(const CMD& cmd);
  
  CMD buildCMD(Node::Address rx_addr, uint16_t sq_num, 
               Verb verb, Noun noun, uint32_t param);
  bool sendCMD(const Msg::Node this_node, const Node::Address rx_addr, const uint16_t sq_num,
               const Verb verb, const Noun noun, const uint32_t param);
  
  static_assert(sizeof(Node::Address) == 2);
  static_assert(sizeof(CMD) == 12);
  static_assert(sizeof(Ack) == 8);
  static_assert(sizeof(SCI) == 4);
  
  
}
    
