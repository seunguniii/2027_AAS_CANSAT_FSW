#include "app_runtime.hpp"

#include <iostream>

#include "MCU.hpp"
#include "Msg.hpp"
#include "CMD.hpp"

namespace App{
  namespace{
    constexpr char TAG[] = "[CommandTask]";
    constexpr MCU::ID CTR_MCU = MCU::ID::ESP1;
    
    const Msg::Node ctr_command_node{Node::Address{CTR_MCU, Node::ID::COMMAND}};
    const Msg::Node ctr_super_node{Node::Address{CTR_MCU, Node::ID::SUPER}};
    const Msg::Node ctr_sensor_node{Node::Address{CTR_MCU, Node::ID::SENSOR}};
    const Msg::Node ctr_actuator_node{Node::Address{CTR_MCU, Node::ID::ACTUATOR}};
    //TODO add more nodes if needed
  }
  
  bool distributeCMD(const CMD::CMD& cmd){
    Node::Address rx_addr;
    switch(cmd.verb){
      case CMD::Verb::START:
      case CMD::Verb::STOP:
      case CMD::Verb::KILL:
      case CMD::Verb::ENABLE:
        rx_addr = ctr_super_node.getAddress();
        break;
        
        
      case CMD::Verb::CALIBRATE:
        switch(cmd.noun){
          case CMD::Noun::ALTITUDE:
          case CMD::Noun::IMU:
            rx_addr = ctr_sensor_node.getAddress();
            break;
          
          case CMD::Noun::CLOCK:
            rx_addr = ctr_super_node.getAddress();
            break;
          
          default:
            return false;
        }
        break;
        
        
      case CMD::Verb::ACTIVATE:
        if(cmd.noun == CMD::Noun::FLIGHTMODE) rx_addr = ctr_super_node.getAddress();
        else if(cmd.noun == CMD::Noun::MECHANISM) rx_addr = ctr_actuator_node.getAddress();
        else return false;        
        break;


      default:
        return false;
    }
    
    //TODO instead of rebuilding whole cmd packet use CMD::Ack?
    return CMD::sendCMD(ctr_command_node, rx_addr, 
                        cmd.sequence_number, cmd.verb, cmd.noun, cmd.param);
  }
  
  void commandTask(void* parameter){
    auto* runtime = static_cast<RuntimeContext*>(parameter);
    
    std::cout << TAG << " CommandTask started." << std::endl;
    
    CmdSnapshot snapshot{};
    while(true){
      CMD::CMD rxCMD{};
      
      const CMD::RxResult result = CMD::getCMD(ctr_command_node, rxCMD);
      const int64_t now = nowMS();
      
      if(result != CMD::RxResult::NO_PACKET){//received something
        std::cout << TAG << " Command successfully parsed: \n"
                  << "             SQ #: " << rxCMD.sequence_number << "\n"
                  << "             Verb: " << static_cast<unsigned>(rxCMD.verb) << "\n"
                  << "             Noun: " << static_cast<unsigned>(rxCMD.noun) << std::endl;
        snapshot.cmd_rx = CMD::Ack{
          rxCMD.sequence_number,
          rxCMD.verb,
          rxCMD.noun,
          rxCMD.param
        };
        snapshot.rx_result = result;
        snapshot.captured_at_ms = now;
          
        if(xQueueOverwrite(runtime->cmd_snapshot_queue, &snapshot) == pdPASS)
        runtime->last_cmd_snapshot_published_ms.store(snapshot.captured_at_ms);
      }
      
      if(result == CMD::RxResult::ACCEPTED) distributeCMD(rxCMD); //TODO check distribution
      
      runtime->command_heartbeat_ms.store(nowMS());
      vTaskDelay(1);
    }//while
  }//commandTask()
  
}//namespace App
