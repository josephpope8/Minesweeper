//
// Created by joeypope8 on 11/27/24.
//

#include "Toolbox.h"

Toolbox::Toolbox(){
    _numberOfMines = numRandomMines;
    numFlags = _numberOfMines;
    _dimensions = sf::Vector2i(25, 16);
    rev.loadFromFile("./images/tile_revealed.png");
    hid.loadFromFile("./images/tile_hidden.png");
    flag.loadFromFile("./images/flag.png");
    mine.loadFromFile("./images/mine.png");
    happy.loadFromFile("./images/face_happy.png");
    debugT.loadFromFile("./images/debug.png");
    win.loadFromFile("./images/face_win.png");
    flagNums.loadFromFile("./images/digits.png");
    test1.loadFromFile("./images/test_1.png");
    test2.loadFromFile("./images/test_2.png");
    dead.loadFromFile("./images/face_lose.png");
    smiley = new sf::Sprite(happy);
    glasses = new sf::Sprite(win);
    sad = new sf::Sprite(dead);
    for (int i = 0; i < 11; i++) {
        flagNumsS.push_back(sf::Sprite(flagNums));
        sf::IntRect part(21*i, 0, 21, 32);
        flagNumsS[i].setTextureRect(part);
    }
    for (int i = 0; i < 8; i++) {
        sf::Texture n;
        n.loadFromFile("./images/number_" + std::to_string(i+1) + ".png");
        numbers.push_back(n);
    }
    renderTexture.create(32, 32);
    renderTexture.clear(sf::Color::Transparent);
    sf::Sprite f(flag);
    sf::Sprite h(hid);
    renderTexture.draw(h);
    renderTexture.draw(f);
    renderTexture.display();
    flag = renderTexture.getTexture();

    renderTexture.clear(sf::Color::Transparent);
    sf::Sprite m(mine);
    renderTexture.draw(h);
    renderTexture.draw(m);
    renderTexture.display();
    mine = renderTexture.getTexture();

    sf::Sprite r(rev);
    for (int i = 1; i <= 8; i++) {
        sf::Sprite o(numbers[i-1]);
        renderTexture.clear(sf::Color::Transparent);
        renderTexture.draw(r);
        renderTexture.draw(o);
        renderTexture.display();
        numbers[i-1] = renderTexture.getTexture();
    }

    window.create(sf::VideoMode(800, 600), "P4 – Minesweeper, Joseph Pope");
}

Toolbox& Toolbox::getInstance(){
    static Toolbox instance;
    return instance;
}