#pragma once

#include <string>
#include <map>
#include <list>

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

using std::string;
using std::map;
using std::list;


class AssetManager
{

public:


    sf::Texture* requestTexture(const string& name);

    bool playSound(string name, float volume = 1.0f);


private:

    // Asset paths
    const string path_art {"assets/art/"};
    const string path_font {"assets/fonts/"};
    const string path_music {"assets/music/"};
    const string path_sfx {"assets/sfx/"};

    // Textures
    map<string, sf::Texture> textures;

    // Audio
    map<string, sf::SoundBuffer> soundBuffers;
    map<string, list<sf::Sound>> sounds;


};



