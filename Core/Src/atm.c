#include "main.h"
#include "cmsis_os.h"
#include "bank.h"
#include "app_shared.h"
#include "uart_utils.h"
#include "atm.h"
#include <stdio.h>
#include <stdlib.h>


static uint32_t ATM_Random(uint32_t *seed)
{
    *seed = (*seed * 1664525U) + 1013904223U;
    return *seed;
}

static void ATM_Run(uint8_t atmNumber, void *argument)
{
    char message[100];
    (void)argument;

    // Generator separat pentru fiecare bancomat
    uint32_t seed = 12345U + ((uint32_t)atmNumber * 98765U);

    for (;;)
    {
        uint32_t delay;

        if (stressMode)
            delay = 5U + (ATM_Random(&seed) % 16U);
        else
            delay = 500U + (ATM_Random(&seed) % 1501U);

        osDelay(delay);

        uint8_t source = ATM_Random(&seed) % 3U;
        uint8_t destination;

        do
        {
            destination = ATM_Random(&seed) % 3U;
        }
        while (destination == source);

        int32_t amount = 10 + (ATM_Random(&seed) % 341U);

        osMutexAcquire(accountsMutex, osWaitForever);

        GPIO_TypeDef *ports[] = {
            LED_A_GPIO_Port,
            LED_B_GPIO_Port,
            LED_C_GPIO_Port
        };

        uint16_t pins[] = {
            LED_A_Pin,
            LED_B_Pin,
            LED_C_Pin
        };

        HAL_GPIO_WritePin(ports[source], pins[source], GPIO_PIN_SET);
        HAL_GPIO_WritePin(ports[destination], pins[destination], GPIO_PIN_SET);

        if (accounts[source].balance >= amount)
        {
            osDelay(100);

            accounts[source].balance -= amount;
            accounts[destination].balance += amount;

            snprintf(message, sizeof(message),
                     "BANCOMAT%u: %c%c %ld LEI OK\r\n",
                     atmNumber,
                     accounts[source].name,
                     accounts[destination].name,
                     (long)amount);
        }
        else
        {
            snprintf(message, sizeof(message),
                     "BANCOMAT%u: %c%c %ld LEI REFUZAT\r\n",
                     atmNumber,
                     accounts[source].name,
                     accounts[destination].name,
                     (long)amount);
        }

        HAL_GPIO_WritePin(ports[source], pins[source], GPIO_PIN_RESET);
        HAL_GPIO_WritePin(ports[destination], pins[destination], GPIO_PIN_RESET);

        osMutexRelease(accountsMutex);

        UART_Print(message);
    }
}


void ATM1_Task(void *argument)
{
    ATM_Run(1, argument);
}

void ATM2_Task(void *argument)
{
    ATM_Run(2, argument);
}
