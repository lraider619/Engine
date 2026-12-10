#include <windows.h>
#include <pathcch.h>
#include <ioringapi.h>
#include "eDebug.h"
#include "eIO.h"

static HIORING IORing;

void ENGINE_FileInitialise() {
	HRESULT hr;
	hr = CreateIoRing(IORING_VERSION_4, (IORING_CREATE_FLAGS){0}, 64, 128,
					  &IORing);
	ENGINE_ASSERT(SUCCEEDED(hr));
	{
		WCHAR path[32768];
		GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
		PathCchRemoveFileSpec(path, ARRAYSIZE(path));
		SetCurrentDirectoryW(path);
	}

}
