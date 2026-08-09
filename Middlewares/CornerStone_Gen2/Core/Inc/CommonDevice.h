/**
* Author: Rian
* Date: 3/24/26.
*/

#ifndef RV_CORNERSTONE_GEN2_COMMONDEVICE_H
#define RV_CORNERSTONE_GEN2_COMMONDEVICE_H
#include "Device.h"
#include "Peripheral.h"

namespace CornerStone
{
  class CommonDevice : public Device
  {
    public:
    CommonDevice(Peripheral* peripheral);
    ~CommonDevice() override = default;

    Peripheral* peripheral;

  };
}
#endif //RV_CORNERSTONE_GEN2_COMMONDEVICE_H
