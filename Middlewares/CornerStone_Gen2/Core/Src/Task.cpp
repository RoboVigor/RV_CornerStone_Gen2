/**
* Author: Rian
* Date: 3/19/26.
*/

#include "Task.h"

namespace CornerStone
{
  Task::Task(const char* taskName, const uint16_t depth, const osPriority_t priority, void* argument, void (*task)(void* argument))
    :argument(argument), task(task)
  {
    this->attribute.name = taskName;
    this->attribute.priority = priority;
    this->attribute.stack_size = depth;
  }

  Task::Task(const uint16_t depth, osPriority_t priority, void* argument, void (*task)(void* argument))
    :argument(argument), task(task)
  {
    this->attribute.priority = priority;
    this->attribute.stack_size = depth;
  }

  Task::~Task()
  {
    osThreadTerminate(this->id);
  }

  void Task::start()
  {
    this->id = osThreadNew(task, argument, &this->attribute);
  }
}
