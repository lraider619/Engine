#include <windows.h>
#include <gameinput.h>
#include "eInput.h"

static IGameInput *gi;

void ENGINE_InputInitialise() { GameInputCreate(&gi); }
