#pragma once

#include "cocos2d.h"


struct Endpoint
{
    cocos2d::Vec2 position;
    int index;
};

struct Connection
{
    int from;
    int to;
};