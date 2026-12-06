#include "animation.h"




/**
 * @brief Construct a new Animation:: Animation this sets our private member variables to whatever is passed into them by the caller, pretty standard stuff
 * 
 * @param length the length of the animation as a whole
 * @param frames our actual animation vector filled with animFrame structs
 */
Animation::Animation(float length, std::vector<animFrame> frames) : length(length), frames(frames)
{

}



/**
 * @brief // keep track of elapsed time since the animation's beginning
 * 
 * @param deltaTime 
 */
void Animation::update(float deltaTime)
{

    // keep track of elapsed time since the animation's beginning
    time += deltaTime;

}



/**
 * @brief this one loop through all the frames in the private frames vector variable
 * returning the frames texture if the overall animation frame time is greater than or equal to the 
 * individual frames time (see animFrame)
 * 
 * 
 * @return sf::Texture 
 */
sf::Texture& Animation::getTexture()
{

    while (time > length)
    {
        time -= length; // this helps us keep smooth animation in case there is a frame drop
    }


    // the way we have this set up, we have to go from the end of the sprite sheet to the beginning when playing the animation. 
    for (auto& frame : frames)
    {
        if (time >= frame.time)
        {
            return frame.texture;
        }

    }

    // else, for error handling, return an empty texture;
    static sf::Texture emptyTexture;
    return emptyTexture;
}


