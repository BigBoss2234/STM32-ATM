#ifndef APP_SHARED_H
#define APP_SHARED_H

#include "cmsis_os.h"
#include "bank.h"

extern osMutexId_t accountsMutex;
extern osMutexId_t uartMutex;
extern osMessageQueueId_t uartQueue;
extern osSemaphoreId_t buttonSemaphore;

extern volatile uint8_t stressMode;

extern osSemaphoreId_t auditSemaphore;
extern osSemaphoreId_t buttonSemaphore;

extern osThreadId_t operatorTaskHandle;

#endif
