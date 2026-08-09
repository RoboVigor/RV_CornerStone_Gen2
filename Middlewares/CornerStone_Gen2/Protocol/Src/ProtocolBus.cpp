/**
* Author: Rian
* Date: 3/21/26.
*/

#include "ProtocolBus.h"

namespace CornerStone
{
  ProtocolBus::ProtocolBus( const BusType busType)
    :busType(busType){
  }

  ProtocolBus::ProtocolBus(const BusType busType, const SOFType sofType)
    :busType(busType), sofType(sofType){
  }

  uint32_t ProtocolBus::getVid(VidArgument vidArgument)
  {
    return ((vidArgument.SOF << 16) | vidArgument.deviceId);
  }

  void ProtocolBus::registerVid(uint32_t vid, uint8_t* bufferAddr)
  {
    busMap.emplace(vid, bufferAddr);
  }

  uint8_t* ProtocolBus::getBufferAddr(const uint16_t* idData)
  {
    switch (busType)
    {
    case BusType::Id:
      return busMap[getVid({.deviceId = *idData})];

    case BusType::Sof:
      return busMap[getVid({.SOF = static_cast<uint16_t>(*idData & (0xFFFF >> static_cast<uint8_t>(sofType)))})];

    case BusType::SofId:
      const uint16_t id = static_cast<uint16_t>(static_cast<uint16_t>(*(idData + 1) & (0xFFFF >> static_cast<uint8_t>(sofType))) << static_cast<uint8_t>(sofType)) | static_cast<uint16_t>(static_cast<uint16_t>(*idData & ~(0xFFFF >> static_cast<uint8_t>(sofType))) >> static_cast<uint8_t>(sofType));
      return busMap[getVid({.deviceId = id,
                          .SOF = static_cast<uint16_t>(*idData & (0xFFFF >> static_cast<uint8_t>(sofType))),})];
    }
    return nullptr;
  }
}
