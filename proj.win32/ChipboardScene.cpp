#include "ChipboardScene.h"
#include "Config.h"
#include "MenuScene.h"
#include "Chip.h"

#include "Cocos2d.h"
#include "ui/CocosGUI.h"

#include <fstream>
#include <sstream>
#include <unordered_set>


USING_NS_CC;

ChipboardScene* ChipboardScene::createWithLevel(const int level) 
{
    ChipboardScene* scene = new (std::nothrow) ChipboardScene();
    if (scene && scene->initWithLevel(level))
    {
        scene->autorelease();
        return scene;
    }
    CC_SAFE_DELETE(scene);
    return nullptr;
}

ChipboardScene::~ChipboardScene()
{
    delete chipboardNode;
    chipboardNode = nullptr;
    delete highlightNode;
    highlightNode = nullptr;
    delete movesLabel;
    movesLabel = nullptr;
    delete winLabel;
    winLabel = nullptr;
    delete selectedChip;
    selectedChip = nullptr;
    delete mouseListener;
    mouseListener = nullptr;

    for (Chip* chip : chips)
    {
        delete chip;
    }
    chips.clear();
}

bool ChipboardScene::initWithLevel(const int level)
{
    if (!Scene::init()) 
    {
        return false;
    }

    auto it = Constants::levelsMap.find(level);
    if (it == Constants::levelsMap.end()) 
    {
        CCLOG("Error: Level %d not found!", level);
        return false;
    }
    else 
    {
        createBackground();
        createWinnerLabel();

        std::string filename = it->second;
        loadLevel(filename);
        currentLevel = level;

        createRestartButton();
        createBackButton();
        createMovesCounter();
        movesCount = 0;

        drawBoard();
        drawGoalPreview();

        return true;
    }
}

void ChipboardScene::createBackground()
{
    auto background = cocos2d::LayerColor::create(Constants::backgroundColor);
    this->addChild(background, Constants::backgroundLayer);
}

void ChipboardScene::createWinnerLabel()
{
    winLabel = Label::createWithTTF(
        Constants::strCongratsMessage,
        Constants::congratFont,
        48
    );

    winLabel->setTextColor(Color4B::RED);
    winLabel->setPosition(Vec2(Constants::windowWidth / 2, Constants::windowHeight / 2));
    winLabel->setVisible(false);
    this->addChild(winLabel, Constants::endgameBannerLayer);
}

void ChipboardScene::createRestartButton()
{
    auto button = ui::Button::create(Constants::restartButtonIcon);
    button->setScale(Constants::uiButtonScale);

    // top right
    button->setPosition(Vec2(
        Director::getInstance()->getVisibleSize().width - button->getContentSize().width / 2,
        Director::getInstance()->getVisibleSize().height - button->getContentSize().height / 2
    ));

    // Callback on pressed
    button->addClickEventListener([this](Ref*) {
        this->restartLevel();
    });

    this->addChild(button, 1);
}

void ChipboardScene::createBackButton()
{
    auto menuButton = ui::Button::create(Constants::menuButtonIcon);

    if (!menuButton)
    {
        return;
    }

    menuButton->setScale(Constants::uiButtonScale);

    const auto visibleSize = Director::getInstance()->getVisibleSize();
    const auto origin = Director::getInstance()->getVisibleOrigin();

    // bottom right
    menuButton->setPosition(Vec2(
        origin.x + visibleSize.width - menuButton->getContentSize().width * Constants::uiButtonScale / 2 - 50,
        origin.y + menuButton->getContentSize().height * Constants::uiButtonScale / 2 + 10
    ));

    // Callback on pressed
    menuButton->addClickEventListener([this](Ref*) {
        auto menuScene = MenuScene::create();
        Director::getInstance()->replaceScene(menuScene);
    });

    this->addChild(menuButton, 1);
}

void ChipboardScene::createMovesCounter()
{
    auto origin = Director::getInstance()->getVisibleOrigin();
    auto visibleSize = Director::getInstance()->getVisibleSize();

    movesLabel = Label::createWithSystemFont(
        "",
        Constants::movesCounterFont,
        24
    );

    // top left
    movesLabel->setAnchorPoint(Vec2(0, 1));
    movesLabel->setPosition(Vec2(origin.x + 10, origin.y + visibleSize.height - 10));

    movesLabel->setTextColor(cocos2d::Color4B::BLACK);
    this->addChild(movesLabel, 1);

    updateMovesCountLabel();
}

void ChipboardScene::loadLevel(const std::string& name) 
{
    auto fullPath = cocos2d::FileUtils::getInstance()->fullPathForFilename(name);

    std::ifstream file(fullPath);
    if (!file.is_open()) 
    {
        CCLOG("Error. Can't open file: %s", fullPath.c_str());
        return;
    }

    int numChips, numPoints;
    file >> numChips >> numPoints;

    if (numChips <= 0 || numPoints <= 0 || numPoints < numChips)
    {
        CCLOG("Error. Invalid chips and points amount. Check level file: %s", fullPath.c_str());
        return;
    }

    if (numChips > Constants::chipColors.size())
    {
        CCLOG("Error. Chips amount greater than provided amount of colors for them.");
        return;
    }

    // Points
    points.resize(numPoints);
    for (int i = 0; i < numPoints; ++i) 
    {
        float x, y;
        char comma;
        file >> x >> comma >> y;
        points[i] = { Vec2(x, y), i };
    }

    if (points.empty())
    {
        CCLOG("Error. Invalid points mapping. Check level file: %s", fullPath.c_str());
        return;
    }

    // Initial chip positions
    std::string line;
    std::getline(file, line); //skip end of previous line
    std::getline(file, line);
    std::stringstream ss(line);
    chips.reserve(numChips);

    for (int i = 0; i < numChips; ++i) 
    {
        int index;
        if (i > 0) ss.ignore(1); // skip comma
        ss >> index;

        Chip* chip = Chip::create(Constants::chipColors[i], index - 1);
        if (!chip)
        {
            CCLOG("Error. Chip was not created: chip index (acording level file) = %d", index);
        }
        else
        {
            chip->setCurrentPointIndex(index - 1);
            chips.push_back(chip);
        }
    }

    // Goal positions
    std::getline(file, line);
    std::stringstream goalsLine(line);
    int idx;
    while (goalsLine >> idx)
    {
        goalPositions.push_back(idx);
        if (goalsLine.peek() == ',') goalsLine.ignore();
    }


    // Connections
    int numConnections;
    file >> numConnections;
    connections.resize(numConnections);
    for (int i = 0; i < numConnections; ++i)
    {
        int from, to;
        char comma;
        file >> from >> comma >> to;
        connections[i] = { from - 1, to - 1 };
    }

    file.close();
}

void ChipboardScene::drawBoard() 
{
    auto drawNode = DrawNode::create();
    if (!drawNode)
    {
        CCLOG("Error. ChipboardScene::drawBoard. Can't create drawNode for board");
        return;
    }

    this->addChild(drawNode);

    if (points.empty())
    {
        CCLOG("Error. Points container is empty");
        return;
    }

    // Finding borders
    float minX = points[0].position.x;
    float maxX = points[0].position.x;
    float minY = points[0].position.y;
    float maxY = points[0].position.y;

    for (auto& p : points) {
        minX = std::min(minX, p.position.x);
        maxX = std::max(maxX, p.position.x);
        minY = std::min(minY, p.position.y);
        maxY = std::max(maxY, p.position.y);
    }

    const float width = maxX - minX;
    const float height = maxY - minY;

    const auto visibleSize = Director::getInstance()->getVisibleSize();
    drawNode->setPosition(
        visibleSize.width / 2 - (minX + width / 2),
        visibleSize.height / 2 - (minY + height / 2)
    );

    chipboardNode = drawNode;

    drawPoints();
    drawConnections();
    drawChips();
}

void ChipboardScene::drawPoints()
{
    for (auto& p : points) 
    {
        const Vec2 localPos = p.position;
        chipboardNode->drawSolidCircle(
            localPos,
            Constants::pointRadius, 0, 20,
            Constants::pointsColor);
    }
}

void ChipboardScene::drawConnections()
{
    for (auto& c : connections) 
    {
        const Vec2 from = points[c.from].position;
        const Vec2 to = points[c.to].position;
        chipboardNode->drawLine(from, to, Constants::connectionsColor);
    }
}

void ChipboardScene::drawChips()
{
    for (auto& chip : chips)
    {
        chip->setPosition(points[chip->getCurrentPointIndex()].position);
        chipboardNode->addChild(chip);
    }
}

void ChipboardScene::onEnter()
{
    Scene::onEnter();

    mouseListener = EventListenerMouse::create();
    mouseListener->onMouseDown = CC_CALLBACK_1(ChipboardScene::onMouseDown, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(mouseListener, this);
}

void ChipboardScene::onMouseDown(Event* event) 
{
    if (!chipboardNode)
    {
        return;
    }
    
    EventMouse* e = static_cast<EventMouse*>(event);
    Vec2 clickPos = e->getLocationInView();
    clickPos = chipboardNode->convertToNodeSpace(clickPos);

    // Check if chip was pressed
    for (auto chip : chips) 
    {
        if (chip->getBoundingBox().containsPoint(clickPos)) 
        {
            selectChip(chip);
            return;
        }
    }
    
    // Check if we should move chip on new position
    if (selectedChip)
    {
        const int targetIdx = getPointAtPosition(clickPos);
        if (targetIdx != -1) 
        {
            auto path = findShortestPath(selectedChip->getCurrentPointIndex(),
                targetIdx);

            if (moveChipAlongPath(selectedChip, path))
            {
                movesCount++;
                updateMovesCountLabel();
                selectChip(selectedChip); // deselect selected chip
            }
        }
    }
}

void ChipboardScene::selectChip(Chip* chip)
{
    if (!chip)
    {
        return;
    }

    // Deselect current selected chip
    if (selectedChip) 
    {
        selectedChip->setSelected(false);
    }

    // Nullify selected chip on double click
    if (selectedChip == chip)
    {
        selectedChip = nullptr;
        highlightedPoints.clear();
    }
    else
    {
        selectedChip = chip;
        selectedChip->setSelected(true);
        highlightedPoints = getAvailablePointsForChip(selectedChip);
    }
    highlightPoints();
}

std::vector<int> ChipboardScene::getAvailablePointsForChip(Chip* chip)
{
    if (!chip)
    {
        return {};
    }

    std::vector<int> availablePoints;
    std::queue<int> q;
    std::unordered_set<int> visited;

    const int start = chip->getCurrentPointIndex();
    q.push(start);
    visited.insert(start);

    while (!q.empty())
    {
        const int current = q.front();
        q.pop();

        for (auto& conn : connections) 
        {
            int neighbor = -1;

            if (conn.from == current) neighbor = conn.to;
            else if (conn.to == current) neighbor = conn.from;

            if (neighbor != -1 && visited.find(neighbor) == visited.end())
            {
                // Check if point occupied by another chip
                bool occupied = false;
                for (auto& c : chips) 
                {
                    if (c->getCurrentPointIndex() == neighbor) 
                    {
                        occupied = true;
                        break;
                    }
                }

                if (!occupied) 
                {
                    availablePoints.push_back(neighbor);
                    q.push(neighbor);
                }

                visited.insert(neighbor);
            }
        }
    }

    return availablePoints;
}

void ChipboardScene::highlightPoints()
{
    if (highlightNode)
    {
        highlightNode->removeFromParent();
        highlightNode = nullptr;
    }

    if (highlightedPoints.empty()) return;

    highlightNode = DrawNode::create();
    chipboardNode->addChild(highlightNode, Constants::highlighLayer);

    for (const int index : highlightedPoints) 
    {
        if (index >= 0 && index < points.size()) 
        {
            highlightNode->drawSolidCircle(
                points[index].position, 
                Constants::highlightRadius, 0, 20, 
                Constants::highlightedPointBodyColor);

            highlightNode->drawCircle(
                points[index].position, 
                Constants::highlightRadius, 0, 20, false, 
                Constants::highlightedPointBorderColor);
        }
    }
}

std::vector<int> ChipboardScene::findShortestPath(int startIdx, int targetIdx)
{
    std::queue<int> q;
    std::unordered_map<int, int> prev; // for path recovering
    std::unordered_set<int> visited;

    q.push(startIdx);
    visited.insert(startIdx);

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        if (current == targetIdx) break;

        for (auto& conn : connections)
        {
            int neighbor = -1;
            if (conn.from == current) neighbor = conn.to;
            else if (conn.to == current) neighbor = conn.from;

            if (neighbor != -1 && visited.find(neighbor) == visited.end()) 
            {
                // Check if point occupied by another chip
                bool occupied = false;
                for (auto& c : chips) 
                {
                    if (c->getCurrentPointIndex() == neighbor) 
                    {
                        occupied = true;
                        break;
                    }
                }

                if (!occupied) 
                {
                    q.push(neighbor);
                    visited.insert(neighbor);
                    prev[neighbor] = current;
                }
            }
        }
    }

    // Recover path
    std::vector<int> path;
    if (visited.find(targetIdx) == visited.end()) return path; // path not found

    for (int at = targetIdx; at != startIdx; at = prev[at])
    {
        path.push_back(at);
    }
    path.push_back(startIdx);
    std::reverse(path.begin(), path.end());
    return path;
}

bool ChipboardScene::moveChipAlongPath(Chip* chip, const std::vector<int>& path) 
{
    if (!chip || path.empty()) return false;

    // Pause mouse events while chip is moving 
    // (otherwise points highlight could be invalid)
    _eventDispatcher->pauseEventListenersForTarget(this);

    Vector<FiniteTimeAction*> actions;

    for (int pointIndex : path) 
    {
        const Vec2 targetPos = points[pointIndex].position;
        actions.pushBack(MoveTo::create(Constants::chipMoveTime, targetPos));
    }

    // Update current position and remove highlights
    actions.pushBack(CallFunc::create([this, chip, path]() 
    {
        chip->setCurrentPointIndex(path.back());

        if (checkWinCondition())
        {
            toWinState();
        }
    }));

    // resume mouse events
    auto enableInput = CallFunc::create([this]()
    {
        _eventDispatcher->resumeEventListenersForTarget(this);
    });

    actions.pushBack(enableInput);

    auto sequence = Sequence::create(actions);
    chip->runAction(sequence);

    return true;
}

int ChipboardScene::getPointAtPosition(const Vec2& clickPos)
{
    for (size_t i = 0; i < points.size(); ++i)
    {
        // distance from circle center to clickPos
        const float dist = clickPos.distance(points[i].position);
        if (dist <= Constants::pointRadius + Constants::pointSurroundingRadius) 
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool ChipboardScene::checkWinCondition() 
{
    for (size_t i = 0; i < chips.size(); ++i) 
    {
        if (chips[i]->getCurrentPointIndex() + 1 != goalPositions[i])
        {
            return false;
        }
    }
    return true;
}

void ChipboardScene::drawGoalPreview()
{
    auto drawNode = DrawNode::create();
    if (!drawNode)
    {
        CCLOG("Error. Can't create drawNode for goal preview.");
        return;
    }
    this->addChild(drawNode, Constants::goalNodeLayer);

    const Vec2 offset(50, 50); // left corner shift

    // Draw points
    for (size_t i = 0; i < points.size(); i++) 
    {
        const Vec2 pos = points[i].position * Constants::goalPreviewScale + offset;
        drawNode->drawSolidCircle(pos, 3, 0, 20, Color4F::WHITE);
    }

    // Draw chips by goalPositions
    for (size_t i = 0; i < goalPositions.size(); i++) 
    {
        const int pointIdx = goalPositions[i] - 1; // indexes in file start from 1
        const Vec2 pos = points[pointIdx].position * Constants::goalPreviewScale + offset;

        // Draw colorful rectangle
        auto color = Constants::chipColors[i % Constants::chipColors.size()];
        const Color4F c4(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 1.0f);
        drawNode->drawSolidRect(pos - Vec2(5, 5), pos + Vec2(5, 5), c4);
        drawNode->drawRect(pos - Vec2(5, 5), pos + Vec2(5, 5), Color4F::BLACK);
    }
}

void ChipboardScene::updateMovesCountLabel()
{
    movesLabel->setString(Constants::strMoves + std::to_string(movesCount));
}

void ChipboardScene::restartLevel() 
{
    auto newScene = ChipboardScene::createWithLevel(currentLevel);
    Director::getInstance()->replaceScene(newScene);
}

void ChipboardScene::toWinState()
{
    winLabel->setVisible(true);

    // winLabel animation
    winLabel->runAction(ScaleBy::create(0.3f, 1.5f));

    // Disable mouse events in win situation. Buttons still available
    _eventDispatcher->removeEventListener(mouseListener);
}