#include "uart_utils.h"
#include <string.h>

void UART_Print(const char *message)
{
    if (message == NULL)
    {
        return;
    }

    if (osMutexAcquire(uartMutex, osWaitForever) == osOK)
    {
        HAL_UART_Transmit(
            &huart2,
            (uint8_t *)message,
            strlen(message),
            HAL_MAX_DELAY
        );

        osMutexRelease(uartMutex);
    }
}
