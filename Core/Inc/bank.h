#ifndef BANK_H
#define BANK_H

#include <stdint.h>

typedef struct
{
    char name;
    int32_t balance;
} Account;

extern Account accounts[3];

void Bank_Init(void);
int32_t Bank_GetTotal(void);

#endif
