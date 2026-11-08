#include "sgl/media/AudioManager.h"

#include "sgl/core/DataPackage.h"
#include "sgl/media/AudioPlayer.h"
#include "sgl/media/Music.h"
#include "sgl/media/Sound.h"

#ifdef LINUX
    #include <SDL2/SDL.h>
    #include <SDL2/SDL_mixer.h>
#else
    #include <SDL.h>
    #include <SDL_mixer.h>
#endif

#include <iostream>
#include <cmath>

namespace
{
const int maxPerc = 100;
}

namespace sgl
{
namespace media
{

AudioManager * AudioManager::mInstance = nullptr;

AudioManager * AudioManager::Create()
{
    if(!mInstance)
        mInstance = new AudioManager;

    return mInstance;
}

void AudioManager::Destroy()
{
    delete mInstance;
    mInstance = nullptr;
}

void AudioManager::Update(float delta)
{
    mPlayer->Update(delta);
}

void AudioManager::RegisterDataPackage(const char * file)
{
    // data package already registered
    if(mDataPackages.find(file) != mDataPackages.end())
        return ;

    auto package = new core::DataPackage(file);

    if(!package->IsValid())
    {
        delete package;
        return ;
    }

    const std::string strFile(file);
    mDataPackages.emplace(strFile, package);
}

// -- SFX --
Sound * AudioManager::CreateSound(const char * filename)
{
    // check if sound is already available
    const std::string strFile(filename);
    const std::size_t fileId = GetFileId(strFile);

    Sound * sound = GetSound(fileId);

    if(sound != nullptr)
        return sound;

    // sound not found -> create it
    sound = new Sound(filename);

    if(sound->IsValid())
    {
        mSounds.emplace(fileId, sound);
        return sound;
    }
    else
    {
        delete sound;
        return nullptr;
    }
}

Sound * AudioManager::CreateSound(const char * package, const char * filename)
{
    const std::string strPackage(package);
    auto res = mDataPackages.find(strPackage);

    if(res != mDataPackages.end())
        return CreateSound(res->second, filename);
    else
        return nullptr;
}

Sound * AudioManager::CreateSound(const core::DataPackage * package, const char * filename)
{
    // check if sound is already available
    const std::string strFile(filename);
    const std::size_t fileId = GetFileId(strFile);

    Sound * sound = GetSound(fileId);

    if(sound != nullptr)
        return sound;

    // sound not found -> create it
    sound = new Sound(package, filename);

    if(sound->IsValid())
    {
        mSounds.emplace(fileId, sound);
        return sound;
    }
    else
    {
        delete sound;
        return nullptr;
    }
}

Sound * AudioManager::GetSound(const char * filename)
{
    const std::string strFile(filename);
    const std::size_t fileId = GetFileId(strFile);

    return GetSound(fileId);
}

Sound * AudioManager::GetSound(std::size_t fileId)
{
    auto it = mSounds.find(fileId);

    if(it != mSounds.end())
        return it->second;
    else
        return nullptr;
}

// -- MUSIC --
Music * AudioManager::CreateMusic(const char * filename)
{
    // check if music is already available
    const std::string strFile(filename);
    const std::size_t fileId = GetFileId(strFile);

    Music * music = GetMusic(fileId);

    if(music != nullptr)
        return music;

    // music not found -> create it
    music = new Music(filename);

    if(music->IsValid())
    {
        mMusic.emplace(fileId, music);
        return music;
    }
    else
    {
        delete music;
        return nullptr;
    }
}

Music * AudioManager::CreateMusic(const char * package, const char * filename)
{
    const std::string strPackage(package);
    auto res = mDataPackages.find(strPackage);

    if(res != mDataPackages.end())
        return CreateMusic(res->second, filename);
    else
        return nullptr;
}

Music * AudioManager::CreateMusic(const core::DataPackage * package, const char * filename)
{
    // check if music is already available
    const std::string strFile(filename);
    const std::size_t fileId = GetFileId(strFile);

    Music * music = GetMusic(fileId);

    if(music != nullptr)
        return music;

    // music not found -> create it
    music = new Music(package, filename);

    if(music->IsValid())
    {
        mMusic.emplace(fileId, music);
        return music;
    }
    else
    {
        delete music;
        return nullptr;
    }
}

Music * AudioManager::GetMusic(const char * filename)
{
    const std::string strFile(filename);
    const std::size_t fileId = GetFileId(strFile);

    return GetMusic(fileId);
}

Music * AudioManager::GetMusic(std::size_t fileId)
{
    auto it = mMusic.find(fileId);

    if(it != mMusic.end())
        return it->second;
    else
        return nullptr;
}

void AudioManager::SetVolumeAudio(unsigned int perc)
{
    if(perc > maxPerc)
        perc = maxPerc;

    mVolumeAudio = perc;

    // update other volumes accordingly
    SetVolumeMusic(mVolumeMusic);
    SetVolumeSound(mVolumeSound);
}

void AudioManager::SetVolumeMusic(unsigned int perc)
{
    if(perc > maxPerc)
        perc = maxPerc;

    mVolumeMusic = perc;

    const float fperc = (mVolumeAudio * mVolumeMusic) / static_cast<float>(maxPerc * maxPerc);
    const int vol = static_cast<int>(roundf(MIX_MAX_VOLUME * fperc));
    Mix_VolumeMusic(vol);
}

void AudioManager::SetVolumeSound(unsigned int perc)
{
    if(perc > maxPerc)
        perc = maxPerc;

    mVolumeSound = perc;

    const float fperc = (mVolumeAudio * mVolumeSound) / static_cast<float>(maxPerc * maxPerc);
    const int vol = static_cast<int>(roundf(MIX_MAX_VOLUME * fperc));
    Mix_Volume(-1, vol);
}

AudioManager::AudioManager()
    : mPlayer(new AudioPlayer(this))
    , mVolumeAudio(maxPerc)
    , mVolumeMusic(maxPerc)
    , mVolumeSound(maxPerc)
{
    // init audio system
    const int frequency = 44100;
    const unsigned short format = AUDIO_S32SYS;
    const int channels = 2;
    const int bufferSize = 2048;

    if(Mix_OpenAudio(frequency, format, channels, bufferSize) == -1)
    {
        std::cout << "AudioManager ERROR: " << SDL_GetError() << std::endl;
        mValid = false;
    }

    int currFrequency = 0;
    unsigned short currFormat = 0;
    int currChannels = 0;

    // query audio system
    Mix_QuerySpec(&currFrequency, &currFormat, &currChannels);

    mSoundtracks = Mix_AllocateChannels(mSoundtracks);

#ifdef DEBUG
    std::cout << "AudioManager OK - freq: " << currFrequency << "/" << frequency
              << " - form: " << currFormat << "/" << format
              << " - chan: " << currChannels << "/" << channels
              << " - sound tracks: " << mSoundtracks << std::endl;
#endif

    mValid = true;
}

AudioManager::~AudioManager()
{
    delete mPlayer;

    // delete all music
    for(const auto & it : mMusic)
        delete it.second;

    // delete all sounds
    for(const auto & it : mSounds)
        delete it.second;

    // close audio device
    Mix_CloseAudio();

    // shut down
    Mix_Quit();

    // destroy data packages
    for(auto & it : mDataPackages)
        delete it.second;
}

} // namespace media
} // namespace sgl
