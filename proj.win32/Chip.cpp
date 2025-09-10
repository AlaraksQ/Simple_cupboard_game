#include "Chip.h"
#include "Config.h"

USING_NS_CC;

Chip* Chip::create(const cocos2d::Color3B& color, int startIndex)
{
    Chip* chip = new Chip();
    if (chip && chip->init()) 
    {
        auto size = cocos2d::Size(Constants::chipWidth, Constants::chipHeight);
        chip->setContentSize(size);

        // Chip visual body
        auto draw = cocos2d::DrawNode::create();
        if (!draw)
        {
            CCLOG("Can't create chip, index = %d", startIndex);
            CC_SAFE_DELETE(chip);
            return nullptr;
        }
        const cocos2d::Color4F color4f(color);
        draw->drawSolidRect(cocos2d::Vec2::ZERO, cocos2d::Vec2(size.width, size.height), color4f);
        chip->addChild(draw);

        // Border for chip selection
        chip->borderNode = DrawNode::create();
        const auto contentSize = chip->getContentSize();
        chip->borderNode->drawRect(
            Vec2::ZERO,
            Vec2(contentSize.width, contentSize.height),
            Color4F::BLACK
        );
        chip->addChild(chip->borderNode);
        chip->borderNode->setVisible(false);

        chip->setCurrentPointIndex(startIndex);

        chip->autorelease();
        return chip;
    }

    CC_SAFE_DELETE(chip);
    return nullptr;
}

void Chip::setCurrentPointIndex(int idx)
{
    currentPointIndex = idx;
}

int Chip::getCurrentPointIndex()
{
    return currentPointIndex;
}

void Chip::setSelected(bool selected)
{
    if (!borderNode) return;

    if (selected)
    {
        borderNode->setVisible(true);
    }
    else 
    {
        borderNode->setVisible(false);
    }
}