//
// Created by joeypope8 on 11/27/24.
//

#include "Tile.h"
#include <iostream>

Tile::Tile(sf::Vector2f position){
    this->position = position;
    sprite.setTexture(Toolbox::getInstance().hid);
    sprite.setPosition(position.y*32, position.x*32);
    std::vector<std::vector<bool>> min = Toolbox::getInstance().mines;
    if(!min[position.x][position.y]){
        num = 0;
        for(int r = -1; r <= 1; r++){
            for(int c = -1; c <= 1; c++){
                if(position.x + r >= 0 && position.x + r < min.size() && position.y + c >= 0 && position.y + c < min[0].size() && min[position.x + r][position.y + c]){
                    num++;
                }
            }
        }
    }
}

sf::Vector2f Tile::getLocation(){
    return position;
}

Tile::State Tile::getState(){
    return state;
}

std::array<Tile*, 8>& Tile::getNeighbors(){
    return neighbors;
}

void Tile::setState(State _state){
    if (wasFlagged && !Toolbox::getInstance().debug) {
        state = FLAGGED;
    } else {
        state = _state;
    }
    if (state == HIDDEN) {
        sprite.setTexture(Toolbox::getInstance().hid);
    } else if (state == FLAGGED && _state != EXPLODED) {
        sprite.setTexture(Toolbox::getInstance().flag);
    } else if (state == REVEALED) {
        if (num == 0) {
            sprite.setTexture(Toolbox::getInstance().rev);
        } else {
            sprite.setTexture(Toolbox::getInstance().numbers[num-1]);
        }
        Toolbox::getInstance().numRevealed += 1;
    } else if (_state == EXPLODED) {
        sprite.setTexture(Toolbox::getInstance().mine);
    }
}

void Tile::setNeighbors(std::array<Tile*, 8> _neighbors){
    neighbors = _neighbors;
}

void Tile::onClickLeft(){
    if(state == HIDDEN && num == -1){
        setState(EXPLODED);
    } else if(state == HIDDEN && num == 0){
        setState(REVEALED);
        revealNeighbors();
    } else if(state == HIDDEN){
        setState(REVEALED);
    }
}
void Tile::onClickRight(){
    if(state == HIDDEN){
        Toolbox::getInstance().numFlags--;
        wasFlagged = true;
        setState(FLAGGED);
    } else if(state == FLAGGED){
        Toolbox::getInstance().numFlags++;
        wasFlagged = false;
        setState(HIDDEN);
    }
    if (state == EXPLODED && !wasFlagged) {
        Toolbox::getInstance().numFlags--;
        wasFlagged = true;
    } else if (state == EXPLODED) {
        Toolbox::getInstance().numFlags++;
        wasFlagged = false;
    }
}

void Tile::draw(){
    Toolbox::getInstance().window.draw(sprite);
}

void Tile::revealNeighbors(){
    for(int i = 0; i < neighbors.size(); i++){
        if(neighbors[i] != nullptr && neighbors[i]->getState() != REVEALED && neighbors[i]->getState() != FLAGGED){
            neighbors[i]->setState(REVEALED);
            if(neighbors[i]->num == 0){
                neighbors[i]->revealNeighbors();
            }
        }
    }
}
