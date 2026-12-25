#ifndef MATCHING_ALLOCATION_POINTER_API_H
#define MATCHING_ALLOCATION_POINTER_API_H

#include "file.h"

void *getDPtr(void *allocation);
void Alloc(int size, FileAllocation *block);

extern FileAllocation pEventScript;
extern FileAllocation pDialog[50];

#endif
