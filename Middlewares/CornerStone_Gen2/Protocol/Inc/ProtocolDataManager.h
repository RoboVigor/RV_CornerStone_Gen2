/**
* Author: Rian
* Date: 3/22/26.
*/

#ifndef RV_CORNERSTONE_GEN2_PROTOCOLDATAMANAGER_H
#define RV_CORNERSTONE_GEN2_PROTOCOLDATAMANAGER_H
#include <unordered_map>
#include <sys/_stdint.h>
#include <memory>

#define AutoRegisterProtocolData 0

namespace CornerStone
{
  struct ProtocolDataBase
  {
    ProtocolDataBase() = default;
    virtual ~ProtocolDataBase() =default;

    uint16_t cmdId = 0;
    uint16_t dataLength = 0;
  };

  class ProtocolDataManager
  {
    public:
    ProtocolDataManager() = default;
    ~ProtocolDataManager() = default;

    template<typename T>
    T* getData(uint8_t type);

    void registerProtocolData(uint8_t type, ProtocolDataBase* protocolDataBase);
    protected:

    private:
    std::unordered_map<uint8_t, std::unique_ptr<ProtocolDataBase>> protocolDataMap;

  };
}
#endif //RV_CORNERSTONE_GEN2_PROTOCOLDATAMANAGER_H