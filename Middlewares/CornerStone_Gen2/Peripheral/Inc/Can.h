/**
* Author: Rian
* Date: 3/24/26.
*/

#ifndef RV_CORNERSTONE_GEN2_CAN_H
#define RV_CORNERSTONE_GEN2_CAN_H
#include "CommuPeripheral.h"
#include "stm32h7xx_hal_fdcan.h"

namespace CornerStone
{
  class Can : public CommuPeripheral
  {
  public:
    Can(const ProtocolBus& protocolBus, FDCAN_HandleTypeDef* hfdcan, FDCAN_FilterTypeDef filterConfig);
    ~Can() override = default;

    void push(uint8_t* txData, uint16_t len) override;
    void send(uint8_t* txData, uint16_t len) override;
    void receive(uint8_t* rxData, uint16_t len) override;

  private:
    FDCAN_HandleTypeDef* hfdcan;
    void txTask() override;
    void rxTask() override;
  };
}

#endif //RV_CORNERSTONE_GEN2_CAN_H