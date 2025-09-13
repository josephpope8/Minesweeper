//
// Created by joeypope8 on 11/27/24.
//

#include "Button.h"

Button::Button(sf::Vector2f _position, std::function<void(void)> _onClick){
    pos = _position;
    this->_onClick = _onClick;
}
sf::Vector2f Button::getPosition(){
    return pos;
}
sf::Sprite* Button::getSprite(){
    return sprite;
}
void Button::setSprite(sf::Sprite* _sprite){
    sprite = _sprite;
    sprite->setPosition(pos);
}
void Button::onClick(){
    _onClick();
}