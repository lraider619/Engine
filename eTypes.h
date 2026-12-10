#pragma once
#include <stdint.h>
#include <stddef.h>

typedef uint8_t ENGINE_UINT8;
typedef uint16_t ENGINE_UINT16;
typedef uint32_t ENGINE_UINT32;
typedef uint64_t ENGINE_UINT64;

typedef int8_t ENGINE_INT8;
typedef int16_t ENGINE_INT16;
typedef int32_t ENGINE_INT32;
typedef int64_t ENGINE_INT64;

typedef float ENGINE_FLOAT;
typedef double ENGINE_DOUBLE;
typedef size_t ENGINE_SIZE;

typedef unsigned char ENGINE_UCHAR;
typedef unsigned short ENGINE_USHORT;
typedef unsigned int ENGINE_UINT;
typedef unsigned long ENGINE_ULONG;
typedef unsigned long long ENGINE_ULONGLONG;

typedef signed char ENGINE_SCHAR;
typedef signed short ENGINE_SSHORT;
typedef signed int ENGINE_SINT;
typedef signed long ENGINE_SLONG;
typedef signed long long ENGINE_SLONGLONG;
typedef bool ENGINE_BOOL;
constexpr ENGINE_BOOL ENGINE_TRUE = true, ENGINE_FALSE = false;

typedef char ENGINE_CHAR;
typedef short ENGINE_SHORT;
typedef int ENGINE_INT;
typedef long ENGINE_LONG;
typedef long long ENGINE_LONGLONG;
