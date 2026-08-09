/**
* Author: Rian
* Date: 3/19/26.
*/

#ifndef RV_CORNERSTONE_GEN2_TASK_H
#define RV_CORNERSTONE_GEN2_TASK_H
#include "FreeRTOS.h"
#include "cmsis_os.h"

namespace CornerStone
{
  class Task
  {
    public:
    explicit Task( const char* taskName, uint16_t depth, osPriority_t priority, void* argument, void(* task)(void* argument));
    explicit Task(uint16_t depth, osPriority_t priority, void* argument, void(* task)(void* argument));
    ~Task();

    void start();

    private:
    osThreadId_t id;
    osThreadAttr_t attribute;
    void* argument;
    void (*task)(void* argument);
  };
}

#endif //RV_CORNERSTONE_GEN2_TASK_H