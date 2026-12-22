
#pragma once

#include <Audio/Sound.h>
#include <Util/gmath.h>
#include <AL/al.h>
#include <AL/alc.h>
#include <iostream>
#include <string>
#include <memory>
#include <unordered_map>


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
    void SetGain(float);

    bool LoadSound(const std::string&, const std::string&);
    void PlaySound(const std::string&);
    void StopSound(const std::string&);
    void SetLoop(const std::string&, bool);
    bool IsPlaying(const std::string&);
    void SetPosition(const std::string&, glm::vec3);
    void Set3D(const std::string&, bool);
    static void SetListenerPos(glm::vec3);
    static void SetListenerOrientation(glm::vec3, glm::vec3);
    static void UpdateListener(float);
private:
    float m_gain = 0.5f;
    static glm::vec3 m_CurrentPos;
    static glm::vec3 m_Forward;
    static glm::vec3 m_Up;
    static glm::vec3 m_PrevPos;
    static glm::vec3 m_Velocity;
    ALCdevice* m_device = nullptr;
    ALCcontext* m_context = nullptr;
    std::unordered_map<std::string, std::unique_ptr<Sound>> m_sounds;
};
