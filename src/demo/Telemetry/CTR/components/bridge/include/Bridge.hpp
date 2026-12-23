#pragma once

#include "Msg.hpp"

namespace Bridge{
  bool forwardFromESPNOW(const Msg::Node& this_node);
  bool forwardFromUSB(const Msg::Node& that_node);
}
