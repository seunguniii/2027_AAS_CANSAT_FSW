#include "Bridge.hpp"
#include "Port.hpp"

namespace Bridge{
  bool forwardFromESPNOW(const Msg::Node& this_node){
    /*
    forwards packet from esp to gcs port
    gets packet directed for my node
    input: my node
    output: received packet
    */
    
    Msg::Packet packet{};
    
    if(!Msg::detail::getPacket(packet, this_node.getAddress())) return false;
    
    Port::FrameType type;
    
    switch(packet.header.msg_type){
      case Msg::MsgType::CTR_TELEMETRY:
        type = Port::FrameType::CTR_TELEMETRY;
        break;
        
      case Msg::MsgType::PQ_TELEMETRY:
        type = Port::FrameType::PQ_TELEMETRY;
        break;
        
      default:
        return false;
    }
    
    return Port::sendPacket(type, packet);
  }
  
  bool forwardFromUSB(const Msg::Node& that_node){
    /*
    gets packet from gs port to esp
    forwards it to cansat mcu
    input: target node
    output: packet sent?
    */
    
    Msg::Packet packet{};
    Port::FrameType type{};
    
    if(!Port::getPacket(type, packet)) return false;
    if(type != Port::FrameType::CMD) return false;
    if(packet.header.msg_type != Msg::MsgType::CMD) return false;
    
    return Msg::detail::sendPacket(packet);
  }
}
