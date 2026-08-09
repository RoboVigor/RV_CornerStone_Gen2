/**
* Author: Rian
* Date: 3/24/26.
*/

#ifndef RV_CORNERSTONE_GEN2_COMMUDEVICE_H
#define RV_CORNERSTONE_GEN2_COMMUDEVICE_H
#include "Device.h"
#include "CommuPeripheral.h"
#include "ProtocolDataManager.h"
#include "ProtocolStack.h"

namespace CornerStone
{
  class CommuDevice : public Device
  {
    public:
    struct CommuDeviceConfig
    {
      ProtocolDataManager* protocolDataManager{};
      ProtocolStack* protocolStack{};
      CommuPeripheral* commuPeripheral{};
      uint16_t deviceId = 0;
      uint16_t SOF = 0;
    };
    CommuDevice() = delete;
    explicit CommuDevice(const CommuDeviceConfig& commuDeviceConfig);

    ~CommuDevice() override;

    ProtocolDataManager* protocolDataManager;
    ProtocolStack* protocolStack;
    CommuPeripheral* commuPeripheral;

    protected:
    uint16_t deviceId = 0;
    uint16_t SOF = 0;
    uint8_t rxBuffer [128] = {};
    uint8_t txBuffer [128] = {};
  };
}
#endif //RV_CORNERSTONE_GEN2_COMMUDEVICE_H