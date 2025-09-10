#pragma once

#include "Utils.h"

#include "cocos2d.h"
#include <vector>
#include <string>


class Chip;

class ChipboardScene : public cocos2d::Scene 
{
public:
    static ChipboardScene* createWithLevel(const int level);
    ~ChipboardScene();
    virtual void onEnter() override;

    CREATE_FUNC(ChipboardScene);

private:
    std::vector<Endpoint> points;
    std::vector<Connection> connections;
    std::vector<Chip*> chips;
    std::vector<int> goalPositions;

    cocos2d::DrawNode* chipboardNode = nullptr;
    cocos2d::DrawNode* highlightNode = nullptr;
    cocos2d::Label* movesLabel = nullptr;
    cocos2d::Label* winLabel = nullptr;
    Chip* selectedChip = nullptr;
    cocos2d::EventListenerMouse* mouseListener = nullptr;

    std::vector<int> highlightedPoints;
    int currentLevel = -1;
    int movesCount = 0;

private:
    bool initWithLevel(const int level);

    void createBackground();
    void createWinnerLabel();
    void createRestartButton();
    void createBackButton();
    void createMovesCounter();

    void drawPoints();
    void drawConnections();
    void drawChips();
    void drawGoalPreview();

    void loadLevel(const std::string& filename);
    void onMouseDown(cocos2d::Event* event);
    void drawBoard();
    void updateMovesCountLabel();
    void selectChip(Chip* chip);
    std::vector<int> getAvailablePointsForChip(Chip* chip);
    void highlightPoints();
    int getPointAtPosition(const cocos2d::Vec2& clickPos);
    std::vector<int> findShortestPath(int startIdx, int targetIdx);
    bool moveChipAlongPath(Chip* chip, const std::vector<int>& path);
    bool checkWinCondition();
    void restartLevel();
    void toWinState();
};
