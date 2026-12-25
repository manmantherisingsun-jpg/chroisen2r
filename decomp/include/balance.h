#ifndef MATCHING_BALANCE_H
#define MATCHING_BALANCE_H

#include "primitive.h"

typedef union BalanceTable {
    int values[70];
    Byte bytes[280];
} BalanceTable;

_Static_assert(sizeof(BalanceTable) == 280, "balance table storage");

extern BalanceTable BAL_T;

#endif
