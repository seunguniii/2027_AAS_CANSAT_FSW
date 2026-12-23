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
  }
  
  void commandTask(void* parameter){
    auto* runtime = static_cast<RuntimeContext*>(parameter);
    
    std::cout << TAG << " CommandTask started." << std::endl;
    
    CmdSnapshot snapshot{};
    while(true){
      CMD::CMD rxCMD{};
      
      const CMD::RxResult result = CMD::getCMD(ctr_command_node, rxCMD);
      const int64_t now = nowMS();
      
      if(result != CMD::RxResult::NO_PACKET){//received valid cmd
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
      runtime->command_heartbeat_ms.store(nowMS());
      vTaskDelay(1);
    }//while
  } //commandTask()
  
}//namespace App
