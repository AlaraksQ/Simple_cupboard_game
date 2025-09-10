#pragma once

#include "cocos2d.h"


class MenuScene : public cocos2d::Scene 
{
public:
    static MenuScene* createScene();
    virtual bool init();

    void startLevel(const int number);

    CREATE_FUNC(MenuScene);
};
