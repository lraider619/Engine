#include <windows.h>
#include <xaudio2.h>

static IXAudio2 *Audio;

void ENGINE_AudioInitialise() {
	XAudio2Create(&Audio, 0, XAUDIO2_DEFAULT_PROCESSOR);
}
