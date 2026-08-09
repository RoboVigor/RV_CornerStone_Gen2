//
// Created by rian on 1/6/26.
//

#include "CommuPeripheral.h"

namespace CornerStone
{
  CommuPeripheral::CommuPeripheral(const ProtocolBus& protocolBus)
    : protocolBus(protocolBus), rxTaskHandle(sizeof(rxBuffer) * 2, osPriorityRealtime, this, CommuPeripheral::rxTaskEntry),
      txTaskHandle(sizeof(txBuffer) * 2, osPriorityRealtime, this, CommuPeripheral::txTaskEntry)
  {
  }
}

