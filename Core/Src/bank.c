#include "bank.h"

Account accounts[3];

void Bank_Init(void)
{
    accounts[0].name = 'A';
    accounts[1].name = 'B';
    accounts[2].name = 'C';

    accounts[0].balance = 1000;
    accounts[1].balance = 1000;
    accounts[2].balance = 1000;
}

int32_t Bank_GetTotal(void)
{
    return accounts[0].balance
         + accounts[1].balance
         + accounts[2].balance;
}
