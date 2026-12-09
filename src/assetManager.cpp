#include "../include/assetManager.h"

#include <iostream>
#include <filesystem>
#include <vector>
#include "twister.h"

sf::Texture* AssetManager::requestTexture(const string& name)
{

    sf::Texture* t = &textures[name];

    // Check GL handle. GL uses 0 for an unloaded texture,
    // this is how we know that we need to load from file
    if (t->getNativeHandle() == 0)
    {
        // A failure does not need to be handled, GL natively renders failed textures as white
        bool success = t->loadFromFile(path_art + name);

        if (!success)
        {
            std::cerr << "! Failed to load texture: " << name << '\n';
        }
    }

    return t;

}

bool AssetManager::playSound(string name, float volume)
{

    if (! std::filesystem::exists(path_sfx + name))
    {
        std::cerr << "File does not exist :: " << name << '\n';
        return false;
    }

    bool add_prefix = true;

    // First, check if 'name' points to a folder instead of a file
    if (name.back() == '/')
    {

        // Get child file names
        std::filesystem::directory_iterator iter {path_sfx + name};

        std::vector<std::string> files;
        int num_files = 0;
        
        for (const std::filesystem::directory_entry& entry : iter)
        {
            files.push_back(entry.path().string());
            num_files++;

        }

        // Pick one of the files
        name = files[randint(0, num_files - 1)];
        add_prefix = false;

    }

    // Get list of all sound objects with the given name
    list<sf::Sound>& slist = sounds[name];

    // Check if a sound of this type has beeen played before
    if (slist.empty())
    {
        // Create a new sound buffer
        sf::SoundBuffer& buf = soundBuffers[name];
        bool success = buf.loadFromFile((add_prefix ? path_sfx : "") + name);

        // Could not find the file specified
        if (!success) return false;

        // Create a new sound in the list and play it
        slist.emplace_back(buf).play();
        slist.back().setVolume(volume * 100.f);
    }
    else
    {
        // Loop through the sounds until an idle sound is found
        sf::Sound* idle = 0;
        for (sf::Sound& s : slist)
        {
            if (s.getStatus() == sf::SoundSource::Status::Stopped)
            {
                idle = &s;
                break; // Sound has been found
            }
        }

        // Check if an idle sound was found
        if (idle)
        {
            // Play the sound
            idle->play();
            idle->setVolume(volume * 100.f);
        }
        else
        {
            // Create a new sound and play it
            slist.emplace_back(soundBuffers[name]).play();
            slist.back().setVolume(volume * 100.f);
        }
    }

    return true;
}


