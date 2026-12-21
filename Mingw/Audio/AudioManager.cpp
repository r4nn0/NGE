
#include "AudioManager.h"

AudioManager::~AudioManager()
{
    Shutdown();
}

bool AudioManager::Initialize()
{
    if (IsInitialized())
        return true;

    m_device = alcOpenDevice(nullptr);

    if (!m_device)
    {
        std::cerr << "AudioManager: Failed to open audio device!\n";
        return false;
    }

    m_context = alcCreateContext(m_device, nullptr);

    if (!m_context)
    {
        std::cerr << "AudioManager: Failed to create context!\n";

        alcCloseDevice(m_device);
        m_device = nullptr;

        return false;
    }

    if (alcMakeContextCurrent(m_context) == ALC_FALSE)
    {
        std::cerr << "AudioManager: Failed to activate context!\n";

        alcDestroyContext(m_context);
        alcCloseDevice(m_device);

        m_context = nullptr;
        m_device = nullptr;

        return false;
    }

    std::cout << "AudioManager initialized successfully!\n";

    std::cout << "OpenAL Version: "
              << alGetString(AL_VERSION) << '\n';

    std::cout << "Audio Renderer: "
              << alGetString(AL_RENDERER) << '\n';

    return true;
}

void AudioManager::Shutdown()
{
    
    alcMakeContextCurrent(nullptr);

    if (m_context)
    {
        alcDestroyContext(m_context);
        m_context = nullptr;
    }

    if (m_device)
    {
        alcCloseDevice(m_device);
        m_device = nullptr;
    }

    std::cout << "AudioManager shut down.\n";
}

bool AudioManager::IsInitialized() const
{
    return m_device != nullptr && m_context != nullptr;
}
