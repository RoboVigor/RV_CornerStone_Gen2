/**
* Author: Rian
* Date: 3/24/26.
*/

#include "Can.h"

namespace CornerStone
{
  Can::Can(const ProtocolBus& protocolBus, FDCAN_HandleTypeDef* hfdcan, FDCAN_FilterTypeDef filterConfig)
    : CommuPeripheral(protocolBus), hfdcan(hfdcan)
  {
    HAL_FDCAN_ConfigFilter(hfdcan, &filterConfig);
  }

  void Can::send(uint8_t* data, const uint16_t len)
  {
    FDCAN_TxHeaderTypeDef txHeader;
    txHeader.Identifier = *(uint16_t*)data;
    txHeader.IdType = FDCAN_STANDARD_ID;
    txHeader.TxFrameType = FDCAN_DATA_FRAME;

    switch (len - 2)
    {
    case 0: txHeader.DataLength = FDCAN_DLC_BYTES_0;
      break;
    case 1: txHeader.DataLength = FDCAN_DLC_BYTES_1;
      break;
    case 2: txHeader.DataLength = FDCAN_DLC_BYTES_2;
      break;
    case 3: txHeader.DataLength = FDCAN_DLC_BYTES_3;
      break;
    case 4: txHeader.DataLength = FDCAN_DLC_BYTES_4;
      break;
    case 5: txHeader.DataLength = FDCAN_DLC_BYTES_5;
      break;
    case 6: txHeader.DataLength = FDCAN_DLC_BYTES_6;
      break;
    case 7: txHeader.DataLength = FDCAN_DLC_BYTES_7;
      break;
    case 8: txHeader.DataLength = FDCAN_DLC_BYTES_8;
      break;
    default: txHeader.DataLength = FDCAN_DLC_BYTES_8;
      break;
    }

    txHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    txHeader.BitRateSwitch  = FDCAN_BRS_OFF;
    txHeader.FDFormat = FDCAN_CLASSIC_CAN;
    txHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
    txHeader.MessageMarker = 0;
  }

  void Can::receive(uint8_t* data, const uint16_t len)
  {
  }

  void Can::push(uint8_t* txData, uint16_t len)
  {
    uint16_t id  = *(uint16_t*)txData;
    uint16_t cnt = len / sizeof(txBuffer) + (len % sizeof(txBuffer)) ? 1 : 0;
    for (uint16_t i = 0; i < cnt; i++)
    {

    }
  }
}
