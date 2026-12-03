#include "../include/assetManager.h"

#include <iostream>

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

bool AssetManager::playSound(const string& name)
{

    // Get list of all sound objects with the given name
    list<sf::Sound>& slist = sounds[name];

    // Check if a sound of this type has beeen played before
    if (slist.empty())
    {
        // Create a new sound buffer
        sf::SoundBuffer& buf = soundBuffers[name];
        bool success = buf.loadFromFile(path_sfx + name);

        // Could not find the file specified
        if (!success) return false;

        // Create a new sound in the list and play it
        slist.emplace_back(buf).play();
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
        }
        else
        {
            // Create a new sound and play it
            slist.emplace_back(soundBuffers[name]).play();
        }
    }

    return true;
}


