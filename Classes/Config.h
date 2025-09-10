#pragma once
#include <string>

namespace Constants 
{
    // --- Pathes for level files --------------
    const std::map<int, std::string> levelsMap = 
    {
       {1, "Levels/Level1.txt"},
       {2, "Levels/Level2.txt"},
       {3, "Levels/Level3.txt"}
    };

    constexpr auto restartButtonIcon = "RestartIcon.png";
    constexpr auto menuButtonIcon = "menuButtonIcon.png";

    // --- Ui Text -----------------------------
    constexpr auto strMoves = "Moves: ";
    constexpr auto strSelectLevel = "Select Level";
    constexpr auto strLevel = "Level";
    constexpr auto strCongratsMessage = "Winner!";

    // --- Window settings ---------------------
    constexpr int windowWidth = 800;
    constexpr int windowHeight = 600;

    constexpr float uiButtonScale = 0.5f;

    constexpr auto titleFont = "Arial";
    constexpr auto menuButtonsFont = "Arial";
    constexpr auto movesCounterFont = "Arial";
    constexpr auto congratFont = "fonts/Marker Felt.ttf";

    constexpr int menuItemsVerticalPadding = 20;

    // --- Colors ------------------------------
    static const cocos2d::Color4B backgroundColor = cocos2d::Color4B(225, 225, 225, 255);
    static const cocos2d::Color4F pointsColor = cocos2d::Color4F::WHITE;
    static const cocos2d::Color4F connectionsColor = cocos2d::Color4F::GRAY;
    static const cocos2d::Color4F highlightedPointBodyColor = cocos2d::Color4F::GREEN;
    static const cocos2d::Color4F highlightedPointBorderColor = cocos2d::Color4F::BLACK;

    // --- Elements settings -------------------
    constexpr int chipWidth = 40;
    constexpr int chipHeight = 40;

    constexpr float pointRadius = 5.0f;
    constexpr float highlightRadius = 7.0f;
    constexpr float pointSurroundingRadius = 7.0f; // non visible addition radius for easier clicks on point
    constexpr float chipMoveTime = 0.3f;

    constexpr float goalPreviewScale = 0.3f;

    // --- Widget layers -----------------------
    constexpr int backgroundLayer = -1;
    constexpr int goalNodeLayer = 5;
    constexpr int highlighLayer = 9;
    constexpr int endgameBannerLayer = 10;

    // --- Chip colors -------------------------
    static const std::vector<cocos2d::Color3B> chipColors = 
    {
        cocos2d::Color3B::RED,
        cocos2d::Color3B::GREEN,
        cocos2d::Color3B::BLUE,        
        cocos2d::Color3B::YELLOW,
        cocos2d::Color3B::ORANGE,
        cocos2d::Color3B::MAGENTA,
        cocos2d::Color3B::GRAY,
        cocos2d::Color3B(255, 105, 180), // Hot Pink
        cocos2d::Color3B(138, 43, 226),  // Blue Violet
        cocos2d::Color3B(0, 191, 255),   // Deep Sky Blue
        cocos2d::Color3B(60, 179, 113),  // Medium Sea Green
        cocos2d::Color3B(255, 165, 0),   // Deep Orange
        cocos2d::Color3B(255, 20, 147),  // Deep Pink
        cocos2d::Color3B(75, 0, 130),    // Indigo
        cocos2d::Color3B(0, 250, 154),   // Medium Spring Green
        cocos2d::Color3B(210, 105, 30),  // Chocolate
        cocos2d::Color3B(127, 255, 212)  // Aquamarine
    };
}