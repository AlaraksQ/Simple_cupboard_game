#include "MenuScene.h"
#include "ChipboardScene.h"
#include "Config.h"

#include <format>


USING_NS_CC;

MenuScene* MenuScene::createScene() 
{
    return MenuScene::create();
}

bool MenuScene::init() 
{
    if (!Scene::init()) 
    {
        return false;
    }

    const auto visibleSize = Director::getInstance()->getVisibleSize();
    const Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // Title
    auto title = Label::createWithSystemFont(
        Constants::strSelectLevel,
        Constants::titleFont, 
        36
    );

    if (!title) 
    {
        CCLOG("Failed to create title label!");
        return false;
    }

    title->setPosition(
        origin.x + visibleSize.width / 2,
        origin.y + visibleSize.height - 100
    );

    this->addChild(title);

    // Lambda for level button callback
    auto createLevelButton = [this](int levelNumber, const std::string& labelText) {
        auto label = Label::createWithSystemFont(
            labelText, 
            Constants::menuButtonsFont, 
            28
        );

        auto button = MenuItemLabel::create(
            label, [this, levelNumber](Ref*) {this->startLevel(levelNumber);}
        );
        return button;
    };

    // Menu items
    Vector<MenuItem*> levels;
    for (int i = 1; i <= Constants::levelsMap.size(); i++)
    {
        std::string text = Constants::strLevel + std::string(" ") + std::to_string(i);
        levels.pushBack(createLevelButton(i, text));
    }

    // Menu
    auto menu = Menu::createWithArray(levels);
    menu->alignItemsVerticallyWithPadding(Constants::menuItemsVerticalPadding);
    menu->setPosition(
        origin.x + visibleSize.width / 2,
        origin.y + visibleSize.height / 2
    );
    this->addChild(menu);

    return true;
}

void MenuScene::startLevel(const int number) 
{
    auto scene = ChipboardScene::createWithLevel(number);
    Director::getInstance()->replaceScene(scene);
}
