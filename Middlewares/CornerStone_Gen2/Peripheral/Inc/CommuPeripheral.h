//
// Created by rian on 1/6/26.
//

#ifndef RV_CORNERSTONE_GEN2_COMMUPERIPHERAL_H
#define RV_CORNERSTONE_GEN2_COMMUPERIPHERAL_H
#include "cmsis_os2.h"
#include "Peripheral.h"
#include "Task.h"
#include "ProtocolBus.h"

namespace CornerStone
{
  class CommuPeripheral : public Peripheral
  {
    public:
    CommuPeripheral() = delete;
    explicit CommuPeripheral(const ProtocolBus& protocolBus);
    ~CommuPeripheral() override = default;

    ProtocolBus protocolBus;

    /**
     * push the tx data into tx queue task
     * @param txData pointer of tx data
     * @param len length of data
     */
    virtual void push(uint8_t* txData, uint16_t len) = 0;
    /**
     * manual send
     * @param data pointer of data
     * @param len  length of data
     * @note it's manual operation, maybe cause the issues when the tx queue task running
     */
    virtual void send(uint8_t* data, uint16_t len) = 0;
    /**
     * manual receive
     * @param data pointer of data
     * @param len length of data
     * @note  it's manual operation, maybe cause the issues when the rx queue task running
     */
    virtual void receive(uint8_t* data, uint16_t len) = 0;

    void startTask()
    {
      rxTaskHandle.start();
      txTaskHandle.start();
    }

    protected:
    uint8_t rxBuffer[128] = {0};
    uint8_t txBuffer[128] = {0};

    osMessageQueueId_t rxQueueId = osMessageQueueNew(10, sizeof(rxBuffer) + 4, nullptr);
    osMessageQueueId_t txQueueId = osMessageQueueNew(10, sizeof(txBuffer) + 4, nullptr);

    Task rxTaskHandle;
    Task txTaskHandle;


    /**
     * static rx task function
     * @param argument Peripheral Object's pointer
     */
    static void rxTaskEntry(void* argument)
    {
      auto* self = static_cast<CommuPeripheral*>(argument);
      self->rxTask();
    };
    virtual void rxTask() = 0;

    /**
     * static tx task function
     * @param argument Peripheral Object's pointer
     */
    static void txTaskEntry(void* argument)
    {
      auto* self = static_cast<CommuPeripheral*>(argument);
      self->txTask();
    }
    virtual void txTask() = 0;
  };
}
#endif //RV_CORNERSTONE_GEN2_COMMUPERIPHERAL_H