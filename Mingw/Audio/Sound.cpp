
#include "Sound.h"



Sound::~Sound()
{
    Stop();

    if (!m_sources.empty())
    {
        alDeleteSources(
            static_cast<ALsizei>(m_sources.size()),
            m_sources.data()
        );

        m_sources.clear();
    }

    if (m_buffer != 0)
    {
        alDeleteBuffers(1, &m_buffer);
        m_buffer = 0;
    }
}

bool Sound::Load(const std::string& path)
{
    Stop();

    if (!m_sources.empty())
    {
        alDeleteSources(
            static_cast<ALsizei>(m_sources.size()),
            m_sources.data()
        );

        m_sources.clear();
    }

    if (m_buffer != 0)
    {
        alDeleteBuffers(1, &m_buffer);
        m_buffer = 0;
    }

    m_loaded = false;

    // WAV information.
    unsigned int channels = 0;
    unsigned int sampleRate = 0;
    drwav_uint64 frameCount = 0;

    // Decode WAV into signed 16-bit PCM.
    drwav_int16* audioData =
        drwav_open_file_and_read_pcm_frames_s16(
            path.c_str(),
            &channels,
            &sampleRate,
            &frameCount,
            nullptr
        );

    if (audioData == nullptr)
    {
        std::cerr << "Failed to load WAV file: " << path << '\n';
        return false;
    }

    // OpenAL supports mono and stereo in this implementation.
    ALenum format = 0;

    if (channels == 1)
    {
        format = AL_FORMAT_MONO16;
    }
    else if (channels == 2)
    {
        format = AL_FORMAT_STEREO16;
    }
    else
    {
        std::cerr << "Unsupported WAV channel count: "
                  << channels << '\n';

        drwav_free(audioData, nullptr);
        return false;
    }

    // Calculate audio size in bytes.
    const std::uint64_t dataSize =
        frameCount * channels * sizeof(drwav_int16);

    if (frameCount == 0 ||
        sampleRate == 0 ||
        dataSize > static_cast<std::uint64_t>(
            std::numeric_limits<ALsizei>::max()))
    {
        std::cerr << "Invalid or oversized WAV file: " << path << '\n';

        drwav_free(audioData, nullptr);
        return false;
    }

    // Create OpenAL buffer.
    alGenBuffers(1, &m_buffer);

    if (alGetError() != AL_NO_ERROR)
    {
        std::cerr << "Failed to create OpenAL buffer.\n";

        m_buffer = 0;
        drwav_free(audioData, nullptr);
        return false;
    }

    // Upload audio data to OpenAL.
    alBufferData(
        m_buffer,
        format,
        audioData,
        static_cast<ALsizei>(dataSize),
        static_cast<ALsizei>(sampleRate)
    );

    // OpenAL copies the data, so we can free it now.
    drwav_free(audioData, nullptr);

    if (alGetError() != AL_NO_ERROR)
    {
        std::cerr << "Failed to upload audio data to OpenAL.\n";

        alDeleteBuffers(1, &m_buffer);
        m_buffer = 0;
        return false;
    }

    m_loaded = true;

    std::cout << "Loaded sound: " << path << '\n';

    return true;
}

void Sound::Play()
{
    if (!m_loaded)
        return;

    ALuint source = GetAvailableSource();

    if (source == 0)
        return;

    alSourceRewind(source);
    alSourcePlay(source);
}

void Sound::Stop()
{
    for (ALuint source : m_sources)
        alSourceStop(source);
}

void Sound::SetVolume(float volume)
{
    m_volume = std::clamp(volume, 0.0f, 1.0f);

    for (ALuint source : m_sources)
        alSourcef(source, AL_GAIN, m_volume);
}
void Sound::SetLoop(bool loopVal){
    m_looping = loopVal;
    for(unsigned source: m_sources){
        alSourcei(source, AL_LOOPING, m_looping ? AL_TRUE: AL_FALSE);
    }
}
void Sound::SetPosition(glm::vec3 pos){
    m_Pos = pos;
    for(unsigned source: m_sources){
        alSource3f(source, AL_POSITION, pos.x, -pos.y, pos.z);
    }
}
void Sound::Set3D(bool enable){
    m_is3D = enable;
    for(unsigned source: m_sources){
        alSourcei(source, AL_SOURCE_RELATIVE, m_is3D ? AL_FALSE: AL_TRUE);
        //alSource3f(source, AL_POSITION, 0.0f, 0.0f, 0.0f);
    }
}
bool Sound::IsPlaying() const
{
    for (ALuint source : m_sources)
    {
        ALint state = 0;
        alGetSourcei(source, AL_SOURCE_STATE, &state);

        if (state == AL_PLAYING)
            return true;
    }

    return false;
}
ALuint Sound::GetAvailableSource()
{
    for (ALuint source : m_sources)
    {
        ALint state = 0;
        alGetSourcei(source, AL_SOURCE_STATE, &state);

        if (state != AL_PLAYING && state != AL_PAUSED)
            return source;
    }

    ALuint source = 0;
    alGenSources(1, &source);

    if (alGetError() != AL_NO_ERROR)
    {
        std::cerr << "Failed to create OpenAL source.\n";
        return 0;
    }

    alSourcei(source, AL_BUFFER, static_cast<ALint>(m_buffer));
    alSourcef(source, AL_GAIN, m_volume);
    alSourcei(source, AL_LOOPING, m_looping ? AL_TRUE : AL_FALSE);
    alSourcei(source, AL_SOURCE_RELATIVE, m_is3D ? AL_FALSE : AL_TRUE);
    alSourcef(source, AL_REFERENCE_DISTANCE, 1.0f);
    alSourcef(source, AL_MAX_DISTANCE, 50.0f);
    alSourcef(source, AL_ROLLOFF_FACTOR, 1.0f);
    alSource3f(source, AL_POSITION, m_Pos.x, -m_Pos.y, m_Pos.z);
    if (alGetError() != AL_NO_ERROR)
    {
        alDeleteSources(1, &source);
        return 0;
    }

    m_sources.push_back(source);

    return source;
}