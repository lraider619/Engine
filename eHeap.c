#include <windows.h>
#include "eHeap.h"

static HANDLE *Regions; 
static ENGINE_SIZE GeneralRegion;
static ENGINE_SIZE CurrentRegion;

void ENGINE_HeapCreate(ENGINE_SIZE RegionCount,
	[[maybe_unused]] const ENGINE_SIZE *RegionSizes) {
	Regions = malloc((RegionCount + 1) * sizeof(HANDLE));
	ENGINE_SIZE i = 0;
	for (; i < RegionCount;i++) {
		Regions[i] = HeapCreate(0, 0, 0);
	}
	Regions[i] = GetProcessHeap();
	CurrentRegion = GeneralRegion = i;

}

void *ENGINE_HeapAllocate(ENGINE_SIZE Size) {
	return HeapAlloc(Regions[CurrentRegion], 0, Size);
}
void ENGINE_HeapFree(void *block) {
	HeapFree(Regions[CurrentRegion], 0, block);
}
ENGINE_SIZE ENGINE_HeapGetGeneralRegion() { return GeneralRegion; }
ENGINE_SIZE ENGINE_HeapGetCurrentRegion() { return CurrentRegion; }
void ENGINE_HeapSetRegion(ENGINE_SIZE Region) { CurrentRegion = Region; }
