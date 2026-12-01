#pragma once

#include "skeleton.h"
#include "bone.h"


namespace Skeletons
{

    constexpr Skeleton drone {
        Bone(
            "skeleton/drone/body.png", 
            {240.f, 320.f},
            {
                Bone(
                    "skeleton/drone/leg1.png",
                    {40.0f, 240.f},
                    {
                        Bone("skeleton/drone/leg2.png",{40.0f, 240.f}, {})
                    }
                ),
                Bone(
                    "skeleton/drone/leg1.png",
                    {40.0f, 240.f},
                    {
                        Bone("skeleton/drone/leg2.png",{40.0f, 240.f}, {})
                    }
                ),
                Bone(
                    "skeleton/drone/leg1.png",
                    {40.0f, 240.f},
                    {
                        Bone("skeleton/drone/leg2.png",{40.0f, 240.f}, {})
                    }
                ),
                Bone(
                    "skeleton/drone/leg1.png",
                    {40.0f, 240.f},
                    {
                        Bone("skeleton/drone/leg2.png",{40.0f, 240.f}, {})
                    }
                )
            }
        )  
    };

};

