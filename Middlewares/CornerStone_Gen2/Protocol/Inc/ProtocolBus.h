/**
* Author: Rian
* Date: 3/21/26.
*/

#ifndef RV_CORNERSTONE_GEN2_PROTOCOLBUS_H
#define RV_CORNERSTONE_GEN2_PROTOCOLBUS_H
#include <unordered_map>
#include <sys/_stdint.h>

namespace CornerStone
{
  class ProtocolBus
  {
    public:
    enum class BusType
    {
      Id = 0,
      Sof,
      SofId,
    };

    enum class SOFType:uint8_t
    {
      SofTwoByte = 0,
      SofOneByte,
    };

    struct VidArgument
    {
      uint16_t deviceId = 0;
      uint16_t SOF = 0;
    };

    explicit ProtocolBus(BusType busType);
    explicit ProtocolBus(BusType busType, SOFType sofType);
    ~ProtocolBus() = default;

    static uint32_t getVid(VidArgument vidArgument);
    void registerVid(uint32_t vid, uint8_t* bufferAddr);
    uint8_t* getBufferAddr(const uint16_t* idData);
    private:
    BusType busType;
    SOFType sofType = SOFType::SofOneByte;
    std::unordered_map<uint32_t, uint8_t*> busMap;
  };
}

#endif //RV_CORNERSTONE_GEN2_PROTOCOLBUS_H