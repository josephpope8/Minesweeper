//
// Created by joeypope8 on 11/27/24.
//

#include "GameState.h"
#include <iostream>

GameState::GameState(sf::Vector2i _dimensions, int _numberOfMines){
    numMines = _numberOfMines;
    dim = _dimensions;
    numFlags = numMines;
    tiles.resize(_dimensions.y);
    for(int i = 0; i < _dimensions.y; i++){
        tiles[i].resize(_dimensions.x);
    }
    std::array<Tile*, 8> n;
    for(int r = 0; r < tiles.size(); r++){
        for(int c = 0; c < tiles[0].size(); c++){
            tiles[r][c] = new Tile(sf::Vector2f(r, c));
        }
    }
    for(int r = 0; r < tiles.size(); r++){
        for(int c = 0; c < tiles[0].size(); c++){
            n[0] = (r > 0 && c > 0) ? tiles[r-1][c-1] : nullptr;
            n[1] = (r > 0) ?  tiles[r-1][c] : nullptr;
            n[2] = (r > 0 && c < tiles[0].size() - 1) ? tiles[r-1][c+1] : nullptr;
            n[3] = (c > 0) ? tiles[r][c-1] : nullptr;
            n[4] = (c < tiles[0].size() - 1) ? tiles[r][c+1] : nullptr;
            n[5] = (r < tiles.size() - 1 && c > 0) ? tiles[r+1][c-1] : nullptr;
            n[6] = (r < tiles.size() - 1) ? tiles[r+1][c] : nullptr;
            n[7] = (r < tiles.size() - 1 && c < tiles[0].size() - 1) ? tiles[r+1][c+1] : nullptr;
            tiles[r][c]->setNeighbors(n);
        }
    }
}

GameState::GameState(const char* filepath){
    std::ifstream file(filepath);
    std::string line;
    std::vector<std::vector<bool>> temp;
    int y = 0;
    while(std::getline(file, line)){
        if (line.size() != 0) {
            temp.push_back(std::vector<bool>());
            for(char c : line){
                if (c == '1') {
                    numMines++;
                    numFlags++;
                    temp[y].push_back(true);
                } else {
                    temp[y].push_back(false);
                }
            }
            y++;
        }
    }
    Toolbox::getInstance().mines = temp;
    dim = sf::Vector2i(temp.size(), temp[0].size());
    tiles.resize(dim.x);
    for(int i = 0; i < dim.x; i++){
        tiles[i].resize(dim.y);
    }
    std::array<Tile*, 8> n;
    for(int r = 0; r < tiles.size(); r++){
        for(int c = 0; c < tiles[0].size(); c++){
            tiles[r][c] = new Tile(sf::Vector2f(r, c));
        }
    }
    for(int r = 0; r < tiles.size(); r++){
        for(int c = 0; c < tiles[0].size(); c++){
            n[0] = (r > 0 && c > 0) ? tiles[r-1][c-1] : nullptr;
            n[1] = (r > 0) ?  tiles[r-1][c] : nullptr;
            n[2] = (r > 0 && c < tiles[0].size() - 1) ? tiles[r-1][c+1] : nullptr;
            n[3] = (c > 0) ? tiles[r][c-1] : nullptr;
            n[4] = (c < tiles[0].size() - 1) ? tiles[r][c+1] : nullptr;
            n[5] = (r < tiles.size() - 1 && c > 0) ? tiles[r+1][c-1] : nullptr;
            n[6] = (r < tiles.size() - 1) ? tiles[r+1][c] : nullptr;
            n[7] = (r < tiles.size() - 1 && c < tiles[0].size() - 1) ? tiles[r+1][c+1] : nullptr;
            tiles[r][c]->setNeighbors(n);
        }
    }
    Toolbox::getInstance().numFlags = numFlags;
    Toolbox::getInstance()._numberOfMines = numMines;
}

int GameState::getFlagCount(){
    return numFlags;
}

int GameState::getMineCount(){
    return numMines;
}

Tile* GameState::getTile(int x, int y){
    return tiles[x][y];
}

GameState::PlayStatus GameState::getPlayStatus(){
    return play;
}

void GameState::setPlayStatus(PlayStatus _status){
    play = _status;
}