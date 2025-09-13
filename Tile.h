//
// Created by joeypope8 on 11/27/24.
//

#ifndef TILE_H
#define TILE_H

#include <SFML/Graphics.hpp>
#include <array>
#include "Toolbox.h"

class Tile {
    public:
        enum State { REVEALED, HIDDEN, FLAGGED, EXPLODED };
        Tile(sf::Vector2f position);
        sf::Vector2f getLocation();
        State getState();
        std::array<Tile*, 8>& getNeighbors();
        void setState(State _state);
        void setNeighbors(std::array<Tile*, 8> _neighbors);
        void onClickLeft();
        void onClickRight();
        void draw();
    protected:
        void revealNeighbors();
    private:
        bool wasFlagged = false;
        std::array<Tile*, 8> neighbors;
        sf::Vector2f position;
        State state = HIDDEN;
        int num = -1;
        sf::Sprite sprite;
};



#endif //TILE_H
