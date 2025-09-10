#pragma once

#include "cocos2d.h"


class Chip : public cocos2d::Sprite 
{
private:
    int currentPointIndex;
    cocos2d::DrawNode* borderNode = nullptr;

public:
    static Chip* create(const cocos2d::Color3B& color, int startIndex);

    void setCurrentPointIndex(int idx);
    int getCurrentPointIndex();

    void setSelected(bool selected);
};

