#include "main.h"
#include "cmsis_os.h"
#include "bank.h"
#include "app_shared.h"
#include "uart_utils.h"
#include "operator_task.h"
#include <stdio.h>
#include <stdint.h>

void Operator_Task(void *argument)
{
    (void)argument;

    uint8_t receivedChar;
    uint8_t currentStress = 0;

    char message[100];

    int32_t balanceA;
    int32_t balanceB;
    int32_t balanceC;

    uint32_t tickFrequency = osKernelGetTickFreq();

    for (;;)
    {
        /* 1. Verificam comenzile UART */
        if (osMessageQueueGet(uartQueue,
                              &receivedChar,
                              NULL,
                              0) == osOK)
        {
            if (receivedChar == '\r' || receivedChar == '\n')
            {
                /* Ignoram Enter */
            }
            else if (receivedChar == 'r')
            {
                UART_Print("GENEREZ RAPORT...\r\n");

                uint32_t startTick = osKernelGetTickCount();

                /* Lucru continuu timp de 1000 ms */
                while ((uint32_t)(osKernelGetTickCount() - startTick)
                       < tickFrequency)
                {
                    /* Nu folosim osDelay */
                }

                osMutexAcquire(accountsMutex, osWaitForever);

                balanceA = accounts[0].balance;
                balanceB = accounts[1].balance;
                balanceC = accounts[2].balance;

                osMutexRelease(accountsMutex);

                snprintf(message, sizeof(message),
                         "RAPORT: A=%ld B=%ld C=%ld\r\n",
                         (long)balanceA,
                         (long)balanceB,
                         (long)balanceC);

                UART_Print(message);
            }
            else
            {
                UART_Print("COMANDA NECUNOSCUTA\r\n");
            }
        }

        /* 2. Verificam daca a fost apasat butonul */
        if (osSemaphoreAcquire(buttonSemaphore, 0) == osOK)
        {
            currentStress = !currentStress;
            stressMode = currentStress;

            if (currentStress)
            {
                UART_Print("STRES ON\r\n");
            }
            else
            {
                UART_Print("STRES OFF\r\n");
            }
        }

        /* 3. Asteptam pana la urmatoarea executie */
        osDelay(10);
    }
}
