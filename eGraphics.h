#pragma once
#include "eTypes.h"
typedef enum {
	ENGINE_GRAPHICS_COLOUR_FORMAT_RGBA8888_UNORM
} ENGINE_GRAPHICS_COLOUR_FORMAT;

typedef struct {
	ENGINE_SIZE BufferCount;
	ENGINE_GRAPHICS_COLOUR_FORMAT ColourFormat;
	void *Window;
	ENGINE_SIZE Width, Height;

} ENGINE_GRAPHICS_CONFIGURATION;

void ENGINE_GraphicsInitialise(const ENGINE_GRAPHICS_CONFIGURATION *Config);
void ENGINE_GraphicsSwapBuffers();
void ENGINE_GraphicsVBLANK();
