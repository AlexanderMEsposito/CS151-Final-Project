#pragma once

#include <SFML/Graphics.hpp>
#include <vector>



// this struct is what we use for an INDIVIDUAL frame of animation. We fill a vector with these to create a whole animation
struct animFrame
{
    animFrame(float time = 0.0f, sf::Texture texture = sf::Texture()) : time(time), texture(texture)
        {}

    float time = 0.0f;
    sf::Texture texture{};

};


class Animation
{
    public:

        Animation(float length = 0.0f, std::vector<animFrame> frames = {});

        void update(float deltaTime);

        sf::Texture& getTexture();


        




    private:

        // keeps track of time in the animation as a whole, not to be confused with animFrame time which keeps track of the individual frames
        float time = 0.0f;

        float length;

        // this keeps the whole animation. NOTE: IN ORDER FOR THIS PROCESS TO WORK, YOU MUST PUT THE SPRITES INTO THE VECTOR BACKWARDS, LAST IS FIRST
        std::vector<animFrame> frames;
        sf::Texture errorTexture();

        









};