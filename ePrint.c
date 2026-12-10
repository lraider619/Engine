#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include "ePrint.h"

void ENGINE_Print(const ENGINE_CHAR *Format, ...) {
	static ENGINE_CHAR Buffer[64ULL * 1024ULL] = {0};
	va_list arg;
	va_start(arg, Format);
	vsnprintf(Buffer, sizeof(Buffer), Format, arg);
	OutputDebugStringA(Buffer);
	va_end(arg);
}

