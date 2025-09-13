//
// Created by joeypope8 on 11/27/24.
//

#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <functional>

class Button {
    sf::Vector2f pos;
    std::function <void(void)> _onClick;
    sf::Sprite* sprite;
    public:
        Button(sf::Vector2f _position, std::function<void(void)> _onClick);
        sf::Vector2f getPosition();
        sf::Sprite* getSprite();
        void setSprite(sf::Sprite* _sprite);
        void onClick();
};



#endif //BUTTON_H
