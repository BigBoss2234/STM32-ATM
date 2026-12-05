#include "main.h"
#include "cmsis_os.h"
#include "bank.h"
#include "app_shared.h"
#include "uart_utils.h"
#include "audit.h"
#include <stdio.h>
#include <stdint.h>

#define AUDIT_PERIOD_MS 1000U
#define EXPECTED_TOTAL  3000


void Audit_Task(void *argument)
{
    (void)argument;

    char message[100];

    uint32_t tickFreq = osKernelGetTickFreq();
    uint32_t periodTicks = (AUDIT_PERIOD_MS * tickFreq) / 1000U;

    // Primul audit este programat peste 1000 ms
    uint32_t nextAudit = osKernelGetTickCount() + periodTicks;

    for (;;)
    {
        uint32_t now = osKernelGetTickCount();
        int32_t remaining = (int32_t)(nextAudit - now);

        osStatus_t waitStatus;

        if (remaining > 0)
        {
            // Asteptam fie solicitarea butonului,
            // fie urmatorul moment al auditului periodic.
            waitStatus = osSemaphoreAcquire(
                auditSemaphore,
                (uint32_t)remaining
            );
        }
        else
        {
            // A sosit momentul auditului periodic.
            waitStatus = osErrorTimeout;
        }

        // Daca semaforul a fost eliberat, auditul
        // a fost solicitat de la buton.
        uint8_t buttonAudit = (waitStatus == osOK);

        uint32_t auditStart = osKernelGetTickCount();

        // Citim toate soldurile sub protectia mutexului
        osMutexAcquire(accountsMutex, osWaitForever);

        int32_t total = Bank_GetTotal();

        osMutexRelease(accountsMutex);

        // Calculam intarzierea auditului periodic.
        // Pentru auditul solicitat de buton, raportam 0 aici.
        uint32_t delay = 0;

        if (!buttonAudit)
        {
            int32_t delayTicks =
                (int32_t)(auditStart - nextAudit);

            if (delayTicks > 0)
            {
                delay = ((uint32_t)delayTicks * 1000U) / tickFreq;
            }
        }

        if (total == EXPECTED_TOTAL)
        {
            HAL_GPIO_WritePin(
                LED_AUDIT_GPIO_Port,
                LED_AUDIT_Pin,
                GPIO_PIN_RESET
            );

            snprintf(
                message,
                sizeof(message),
                "AUDIT OK %ld INTARZIERE %lu MS\r\n",
                (long)total,
                (unsigned long)delay
            );
        }
        else
        {
            HAL_GPIO_WritePin(
                LED_AUDIT_GPIO_Port,
                LED_AUDIT_Pin,
                GPIO_PIN_SET
            );

            snprintf(
                message,
                sizeof(message),
                "AUDIT EROARE %ld INTARZIERE %lu MS\r\n",
                (long)total,
                (unsigned long)delay
            );
        }

        UART_Print(message);

        // Pastram programarea absoluta a auditului periodic.
        // Daca auditul a fost declansat de buton inainte
        // de termen, nu modificam urmatorul termen.
        now = osKernelGetTickCount();

        while ((int32_t)(now - nextAudit) >= 0)
        {
            nextAudit += periodTicks;
        }
    }
}
