#pragma once
#include "eTypes.h"

void ENGINE_HeapCreate(ENGINE_SIZE RegionCount, const ENGINE_SIZE *RegionSizes);
void *ENGINE_HeapAllocate(ENGINE_SIZE Size);
void ENGINE_HeapFree(void *block);
ENGINE_SIZE ENGINE_HeapGetGeneralRegion();
ENGINE_SIZE ENGINE_HeapGetCurrentRegion();
void ENGINE_HeapSetRegion(ENGINE_SIZE Region);
