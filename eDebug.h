#pragma once
#define ENGINE_ASSERT(expr) if (!(expr)) {__builtin_debugtrap();}