
#include <Audio/AudioManager.h>
glm::vec3 AudioManager::m_CurrentPos = glm::vec3(0.0f);
glm::vec3 AudioManager::m_PrevPos = glm::vec3(0.0f);
glm::vec3 AudioManager::m_Velocity = glm::vec3(0.0f);
glm::vec3 AudioManager::m_Forward;
glm::vec3 AudioManager::m_Up;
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
    alDistanceModel(AL_INVERSE_DISTANCE_CLAMPED);
    std::cout << "AudioManager initialized successfully!\n";

    std::cout << "OpenAL Version: "
              << alGetString(AL_VERSION) << '\n';

    std::cout << "Audio Renderer: "
              << alGetString(AL_RENDERER) << '\n';

    return true;
}

void AudioManager::Shutdown() {
    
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
    m_sounds.clear();
    std::cout << "AudioManager shut down.\n";
}

bool AudioManager::IsInitialized() const
{
    return m_device != nullptr && m_context != nullptr;
}


bool AudioManager::LoadSound(const std::string& name, const std::string& path)
{
    if (!IsInitialized())
    {
        std::cerr << "AudioManager is not initialized.\n";
        return false;
    }

    // Don't load the same sound name twice.
    if (m_sounds.find(name) != m_sounds.end())
    {
        std::cerr << "Sound already exists: " << name << '\n';
        return false;
    }

    auto sound = std::make_unique<Sound>();

    if (!sound->Load(path))
        return false;
    sound->SetVolume(m_gain);
    m_sounds.emplace(name, std::move(sound));

    return true;
}

void AudioManager::PlaySound(const std::string& name)
{
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
    {
        std::cerr << "Sound not found: " << name << '\n';
        return;
    }

    it->second->Play();
}

void AudioManager::StopSound(const std::string& name)
{
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
    {
        std::cerr << "Sound not found: " << name << '\n';
        return;
    }

    it->second->Stop();
}
void AudioManager::SetGain(float val){
    m_gain = gmath::clamp(val, 0.0f, 1.0f);
    for (auto& [name, sound] : m_sounds){
        sound->SetVolume(m_gain);
    }
}
void AudioManager::SetLoop(const std::string& name, bool loopVal){
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
    {
        std::cerr << "Sound not found: " << name << '\n';
        return;
    }
    it->second->SetLoop(loopVal);
}
bool AudioManager::IsPlaying(const std::string& name){
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
    {
        std::cerr << "Sound not found: " << name << '\n';
        return false;
    }
    return it->second->IsPlaying();
}
void AudioManager::SetPosition(const std::string& name, glm::vec3 pos){
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
    {
        std::cerr << "Sound not found: " << name << '\n';
        return;
    }
    it->second->SetPosition(pos);
}
void AudioManager::Set3D(const std::string& name, bool enable){
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
    {
        std::cerr << "Sound not found: " << name << '\n';
        return;
    }
    it->second->Set3D(enable);
}
void AudioManager::SetListenerPos(glm::vec3 pos){
    m_CurrentPos = pos;
}
void AudioManager::SetListenerOrientation(glm::vec3 forward, glm::vec3 up){
    m_Forward = forward;
    m_Up = up;
}
void AudioManager::UpdateListener(float dt){
    if(dt <= 0.0f) return;
    ALfloat orientation [] = {
        m_Forward.x, m_Forward.y, m_Forward.z,
        m_Up.x, m_Up.y, m_Up.z
    };
    
    m_Velocity = (m_CurrentPos - m_PrevPos) / dt;
    alListenerfv(AL_ORIENTATION, orientation);
    alListener3f(AL_POSITION, m_CurrentPos.x, -m_CurrentPos.y, m_CurrentPos.z);
    alListener3f(AL_VELOCITY, m_Velocity.x, -m_Velocity.y, m_Velocity.z);
    m_PrevPos = m_CurrentPos;
    
}