#pragma once

#include <string>

namespace Engine {
    class Sound {
    public:
        Sound();
        Sound(const std::string& filepath);
        ~Sound();

        bool LoadFromFile(const std::string& filepath);
        void Play();
        void Stop();
        void Pause();
        void SetVolume(float volume);
        void SetLooping(bool loop);
        
        bool IsPlaying() const;
        float GetVolume() const { return volume; }
        bool IsLooping() const { return looping; }

    private:
        unsigned int id;  // In a real implementation, this would be a sound buffer ID
        float volume;
        bool looping;
        bool playing;
    };
}