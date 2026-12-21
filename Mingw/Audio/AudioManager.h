
#pragma once

#include <AL/al.h>
#include <AL/alc.h>
#include <iostream>

class AudioManager
{
public:
    AudioManager() = default;
    ~AudioManager();

    // Prevent copying
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    bool Initialize();
    void Shutdown();

    bool IsInitialized() const;

private:
    ALCdevice* m_device = nullptr;
    ALCcontext* m_context = nullptr;
};
