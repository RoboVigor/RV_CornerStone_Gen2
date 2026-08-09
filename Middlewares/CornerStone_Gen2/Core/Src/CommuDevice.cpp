/**
* Author: Rian
* Date: 3/24/26.
*/

#include "CommuDevice.h"

namespace CornerStone
{
  CommuDevice::CommuDevice(const CommuDeviceConfig& commuDeviceConfig)
    :protocolDataManager(commuDeviceConfig.protocolDataManager), protocolStack(commuDeviceConfig.protocolStack),
    commuPeripheral(commuDeviceConfig.commuPeripheral),deviceId(commuDeviceConfig.deviceId),SOF(commuDeviceConfig.SOF){
  }

  CommuDevice::~CommuDevice()
  {
    delete protocolDataManager;
    delete protocolStack;
  }
}
