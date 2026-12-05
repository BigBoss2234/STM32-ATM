#ifndef UART_UTILS_H
#define UART_UTILS_H

#include "main.h"
#include "cmsis_os.h"

extern osMutexId_t uartMutex;
extern UART_HandleTypeDef huart2;

void UART_Print(const char *message);

#endif
