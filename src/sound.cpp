#include "sound.hpp"
#include "raylib.h"

SoundManager::SoundManager()
{
	InitAudioDevice();
}

SoundManager::~SoundManager()
{
	CloseAudioDevice();
}
