#include "Audio/AudioManager.h"
#include <iostream>

namespace Engine {
    AudioManager& AudioManager::GetInstance() {
        static AudioManager instance;
        return instance;
    }

    Sound* AudioManager::LoadSound(const std::string& name, const std::string& filepath) {
        auto result = sounds.emplace(std::piecewise_construct,
                                   std::forward_as_tuple(name),
                                   std::forward_as_tuple(filepath));
        
        if (result.second) { // Insertion happened
            std::cout << "Sound loaded: " << name << std::endl;
            return &(result.first->second);
        } else { // Element already existed
            std::cout << "Sound already exists: " << name << std::endl;
            return &(result.first->second);
        }
    }

    Sound* AudioManager::GetSound(const std::string& name) {
        auto it = sounds.find(name);
        if (it != sounds.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    void AudioManager::PlaySound(const std::string& name) {
        Sound* sound = GetSound(name);
        if (sound) {
            sound->SetVolume(masterVolume);
            sound->Play();
        }
    }

    void AudioManager::StopSound(const std::string& name) {
        Sound* sound = GetSound(name);
        if (sound) {
            sound->Stop();
        }
    }

    void AudioManager::SetMasterVolume(float volume) {
        masterVolume = volume > 1.0f ? 1.0f : (volume < 0.0f ? 0.0f : volume);
    }

    void AudioManager::Update() {
        // In a real implementation, we would update 3D audio, check for finished sounds, etc.
    }
}