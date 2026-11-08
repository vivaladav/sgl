#pragma once

#include <functional>
#include <string>
#include <unordered_map>

namespace sgl
{

namespace core { class DataPackage; }

namespace media
{

class AudioPlayer;
class Music;
class Sound;

class AudioManager
{
public:
    static AudioManager * Create();
    static AudioManager * Instance();
    static void Destroy();

    bool IsValid() const;

    std::size_t GetFileId(const std::string & filename);

    AudioPlayer * GetPlayer() const;

    void Update(float delta);

    void RegisterDataPackage(const char * file);

    // -- SFX --
    Sound * CreateSound(const char * filename);
    Sound * CreateSound(const char * package, const char * filename);
    Sound * CreateSound(const core::DataPackage * package, const char * filename);

    Sound * GetSound(const char * filename);
    Sound * GetSound(std::size_t fileId);

    int GetNumSoundTracks() const;

    // -- MUSIC --
    Music * CreateMusic(const char * filename);
    Music * CreateMusic(const char * package, const char * filename);
    Music * CreateMusic(const core::DataPackage * package, const char * filename);

    Music * GetMusic(const char * filename);
    Music * GetMusic(std::size_t fileId);

    // -- VOLUME --
    unsigned int GetVolumeAudio() const;
    unsigned int GetVolumeMusic() const;
    unsigned int GetVolumeSound() const;

    void SetVolumeAudio(unsigned int perc);
    void SetVolumeMusic(unsigned int perc);
    void SetVolumeSound(unsigned int perc);

private:
    AudioManager();
    ~AudioManager();

private:
    static AudioManager * mInstance;

private:
    std::unordered_map<std::string, core::DataPackage *> mDataPackages;
    std::unordered_map<std::size_t, Music *> mMusic;
    std::unordered_map<std::size_t, Sound *> mSounds;

    AudioPlayer * mPlayer = nullptr;

    int mSoundtracks = 16;

    unsigned int mVolumeAudio;
    unsigned int mVolumeMusic;
    unsigned int mVolumeSound;

    bool mValid = false;
};

inline AudioManager * AudioManager::Instance() { return mInstance; }

inline bool AudioManager::IsValid() const { return mValid; }

inline std::size_t AudioManager::GetFileId(const std::string & filename)
{
    return std::hash<std::string>{}(std::string(filename));
}

inline AudioPlayer * AudioManager::GetPlayer() const { return mPlayer; }

inline int AudioManager::GetNumSoundTracks() const { return mSoundtracks; }

inline unsigned int AudioManager::GetVolumeAudio() const { return mVolumeAudio; }
inline unsigned int AudioManager::GetVolumeMusic() const { return mVolumeMusic; }
inline unsigned int AudioManager::GetVolumeSound() const { return mVolumeSound; }

} // namespace media
} // namespace sgl
