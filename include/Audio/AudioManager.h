#pragma once

#include "Audio/Sound.h"
#include <unordered_map>
#include <string>

namespace Engine {
    class AudioManager {
    public:
        static AudioManager& GetInstance();

        Sound* LoadSound(const std::string& name, const std::string& filepath);
        Sound* GetSound(const std::string& name);
        void PlaySound(const std::string& name);
        void StopSound(const std::string& name);
        void SetMasterVolume(float volume);
        
        void Update(); // For 3D audio positioning, etc.

    private:
        AudioManager() = default;
        ~AudioManager() = default;

        std::unordered_map<std::string, Sound> sounds;
        float masterVolume;
    };
}