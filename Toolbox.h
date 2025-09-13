//
// Created by joeypope8 on 11/27/24.
//

#ifndef TOOLBOX_H
#define TOOLBOX_H

#include <SFML/Graphics.hpp>
#include "GameState.h"
#include "Button.h"
#include <vector>
#include "minesweeper.h"

class GameState;
class Tile;
class Button;

class Toolbox {
    Toolbox();
    public:
        sf::RenderWindow window; // SFML application window
        GameState* gameState; // Primary game state representation
        Button* debugButton; // Reveals mines in debug mode
        Button* newGameButton; // Resets / starts new game
        Button* testButton1; // Loads test board #1
        Button* testButton2; // Loads test board #2
        sf::Texture hid;
        sf::Texture flag;
        sf::Texture rev;
        sf::Texture mine;
        sf::Texture happy;
        sf::Texture debugT;
        sf::Texture win;
        sf::Texture dead;
        sf::Texture flagNums;
        sf::Texture test1;
        sf::Texture test2;
        sf::Sprite dig1;
        sf::Sprite dig2;
        sf::Sprite dig3;
        sf::Sprite* smiley;
        sf::Sprite* glasses;
        sf::Sprite* sad;
        std::vector<sf::Sprite> flagNumsS;
        std::vector<sf::Texture> numbers;
        sf::RenderTexture renderTexture;
        int numRevealed = 0;
        std::vector<std::vector<bool>> mines;
        int numRandomMines = 50;
        int _numberOfMines;
        int numFlags;
        sf::Vector2i _dimensions;
        bool debug = false;
        bool rand = true;
        static Toolbox& getInstance();
};



#endif //TOOLBOX_H
