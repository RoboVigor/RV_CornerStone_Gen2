/**
* Author: Rian
* Date: 3/22/26.
*/
#include "ProtocolDataManager.h"

namespace CornerStone
{
  template <typename T>
  T* ProtocolDataManager::getData(uint8_t type)
  {
    ProtocolDataBase* protocolDataBase = protocolDataMap[type].get();
#if AutoRegisterProtocolData
    protocolDataBase = new T data();
    if (protocolDataBase == nullptr) registerProtocolData(type, protocolDataBase);
    return protocolDataBase;
#else
    if (protocolDataBase == nullptr) return nullptr;
#endif
    return dynamic_cast<T*>(protocolDataBase);
  }

  void ProtocolDataManager::registerProtocolData(uint8_t type, ProtocolDataBase* protocolDataBase)
  {
    protocolDataMap.emplace(type, std::unique_ptr<ProtocolDataBase>(protocolDataBase));
  }
}
