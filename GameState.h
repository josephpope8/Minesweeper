//
// Created by joeypope8 on 11/27/24.
//

#ifndef GAMESTATE_H
#define GAMESTATE_H


#include "Tile.h"
#include <vector>
#include <fstream>
#include <random>

class Tile;

class GameState {
    public:
        enum PlayStatus { WIN, LOSS, PLAYING };
        GameState(sf::Vector2i _dimensions = sf::Vector2i(25, 16), int _numberOfMines = 50);
        GameState(const char* filepath);
        int getFlagCount();
        int getMineCount();
        Tile* getTile(int x, int y);
        PlayStatus getPlayStatus();
        void setPlayStatus(PlayStatus _status);
    private:
        std::vector<std::vector<Tile*>> tiles;
        PlayStatus play = PLAYING;
        int numMines = 0;
        sf::Vector2i dim;
        int numFlags = 0;
};



#endif //GAMESTATE_H
