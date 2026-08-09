/**
* Author: Rian
* Date: 3/22/26.
*/

#ifndef RV_CORNERSTONE_GEN2_PROTOCOLSTACK_H
#define RV_CORNERSTONE_GEN2_PROTOCOLSTACK_H

#include "ProtocolDataManager.h"

namespace CornerStone
{
  class ProtocolStack
  {
    public:
    ProtocolStack() = default;
    virtual ~ProtocolStack() = default;

    virtual bool pack(uint8_t type, ProtocolDataManager* protocolDataManager, uint8_t* txBuffer) = 0;
    virtual bool unpack(uint8_t type, ProtocolDataManager* protocolDataManager, uint8_t* rxBuffer) = 0;
  };
}
#endif //RV_CORNERSTONE_GEN2_PROTOCOLSTACK_H