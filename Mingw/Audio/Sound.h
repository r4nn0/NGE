
#pragma once

#include <string>

#include <AL/al.h>
#include <algorithm>
#include <cstdint>
#include <limits>
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <dr_wav.h>

class Sound
{
public:
    Sound() = default;
    ~Sound();

    Sound(const Sound&) = delete;
    Sound& operator=(const Sound&) = delete;

    bool Load(const std::string& path);

    void Play();
    void Stop();

    void SetPosition(glm::vec3);
    void Set3D(bool);
    void SetVolume(float volume);
    void SetLoop(bool);
    bool IsPlaying() const;

private:
    ALuint m_buffer = 0;
    std::vector<ALuint> m_sources;

    bool m_is3D = false;
    bool m_loaded = false;
    float m_volume = 1.0f;
    bool m_looping =false; 
    glm::vec3 m_Pos = glm::vec3(0.0f);
    ALuint GetAvailableSource();
};