#include <iostream>
#include <SFML/Graphics.hpp>
#include "minesweeper.h"
#include "Toolbox.h"
#include "Tile.h"
#include "Button.h"
#include "GameState.h"

int main() {
    return launch();
}

int launch() {
    Toolbox& toolbox = Toolbox::getInstance();
    std::function<void()> func = restart;
    toolbox.newGameButton = new Button(sf::Vector2f(400 - toolbox.happy.getSize().x/2,toolbox._dimensions.y*32), func);
    toolbox.newGameButton->setSprite(toolbox.smiley);
    std::function debug = toggleDebugMode;
    toolbox.debugButton = new Button(sf::Vector2f(400 + 1.5*toolbox.debugT.getSize().x, toolbox._dimensions.y*32), debug);
    sf::Sprite* debugS = new sf::Sprite(toolbox.debugT);
    toolbox.debugButton->setSprite(debugS);
    toolbox.testButton1 = new Button(sf::Vector2f(400 + 2.5*toolbox.test1.getSize().x, toolbox._dimensions.y*32), func);
    sf::Sprite* t1 = new sf::Sprite(toolbox.test1);
    toolbox.testButton1->setSprite(t1);
    toolbox.testButton2 = new Button(sf::Vector2f(400+3.5*toolbox.test2.getSize().x, toolbox._dimensions.y*32), func);
    sf::Sprite* t2 = new sf::Sprite(toolbox.test2);
    toolbox.testButton2->setSprite(t2);
    restart();
    sf::RenderWindow& window = toolbox.window;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                    if (toolbox.gameState->getPlayStatus() == GameState::PlayStatus::PLAYING && mousePos.x >= 0 && mousePos.x < Toolbox::getInstance()._dimensions.x*32 && mousePos.y >= 0 && mousePos.y < Toolbox::getInstance()._dimensions.y*32) {
                        toolbox.gameState->getTile(mousePos.y/32, mousePos.x/32)->onClickLeft();
                        if (toolbox.numRevealed == toolbox._dimensions.x*toolbox._dimensions.y - toolbox._numberOfMines) {
                            toolbox.newGameButton->setSprite(toolbox.glasses);
                            toolbox.gameState->setPlayStatus(GameState::PlayStatus::WIN);
                        }
                        if (toolbox.gameState->getTile(mousePos.y/32, mousePos.x/32)->getState() == Tile::State::EXPLODED && !getDebugMode()) {
                            toolbox.gameState->setPlayStatus(GameState::PlayStatus::LOSS);
                            toolbox.newGameButton->setSprite(toolbox.sad);
                        } else if (toolbox.gameState->getTile(mousePos.y/32, mousePos.x/32)->getState() == Tile::State::EXPLODED) {
                            toolbox.gameState->getTile(mousePos.y/32, mousePos.x/32)->onClickRight();
                        }
                    }
                    if (mousePos.x >= toolbox.newGameButton->getPosition().x && mousePos.x < toolbox.newGameButton->getPosition().x + toolbox.happy.getSize().x && mousePos.y >= toolbox.newGameButton->getPosition().y && mousePos.y < toolbox.newGameButton->getPosition().y + toolbox.happy.getSize().y) {
                        toolbox.rand = true;
                        toolbox.newGameButton->onClick();
                    }
                    if (mousePos.x >= toolbox.debugButton->getPosition().x && mousePos.x < toolbox.debugButton->getPosition().x + toolbox.debugT.getSize().x && mousePos.y >= toolbox.debugButton->getPosition().y && mousePos.y < toolbox.debugButton->getPosition().y + toolbox.debugT.getSize().y) {
                        toolbox.debugButton->onClick();
                    }
                    if (mousePos.x >= toolbox.testButton1->getPosition().x && mousePos.x < toolbox.testButton1->getPosition().x + toolbox.test1.getSize().x && mousePos.y >= toolbox.testButton1->getPosition().y && mousePos.y < toolbox.testButton1->getPosition().y + toolbox.test1.getSize().y) {
                        toolbox.rand = false;
                        delete toolbox.gameState;
                        toolbox.gameState = new GameState("./boards/testboard1.brd");
                        toolbox.testButton1->onClick();
                    }
                    if (mousePos.x >= toolbox.testButton2->getPosition().x && mousePos.x < toolbox.testButton2->getPosition().x + toolbox.test2.getSize().x && mousePos.y >= toolbox.testButton2->getPosition().y && mousePos.y < toolbox.testButton2->getPosition().y + toolbox.test2.getSize().y) {
                        toolbox.rand = false;
                        delete toolbox.gameState;
                        toolbox.gameState = new GameState("./boards/testboard2.brd");
                        toolbox.testButton2->onClick();
                    }
                }
                if (event.mouseButton.button == sf::Mouse::Right) {
                    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                    if (toolbox.gameState->getPlayStatus() == GameState::PlayStatus::PLAYING && mousePos.x >= 0 && mousePos.x < Toolbox::getInstance()._dimensions.x*32 && mousePos.y >= 0 && mousePos.y < Toolbox::getInstance()._dimensions.y*32) {
                        toolbox.gameState->getTile(mousePos.y/32, mousePos.x/32)->onClickRight();
                    }
                }
            }
        }
        window.clear(sf::Color::White);
        render();
        window.display();
    }
    return 0;
}

void restart() {
    Toolbox::getInstance().debug = false;
    Toolbox::getInstance().newGameButton->setSprite(Toolbox::getInstance().smiley);
    Toolbox::getInstance().numRevealed = 0;
    if (Toolbox::getInstance().rand) {
        int _numberOfMines = Toolbox::getInstance().numRandomMines;
        Toolbox::getInstance()._numberOfMines = Toolbox::getInstance().numRandomMines;
        sf::Vector2i &dim = Toolbox::getInstance()._dimensions;
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distribx(0, dim.x - 1);
        std::uniform_int_distribution<> distriby(0, dim.y - 1);
        std::vector temp(dim.y, std::vector<bool>(dim.x));
        for (int i = 0; i < _numberOfMines; i++) {
            int x = distribx(gen);
            int y = distriby(gen);
            while (temp[y][x]) {
                x = distribx(gen);
                y = distriby(gen);
            }
            temp[y][x] = true;
        }
        Toolbox::getInstance().mines = temp;
        Toolbox::getInstance().numFlags = Toolbox::getInstance().numRandomMines;

        delete Toolbox::getInstance().gameState;
        Toolbox::getInstance().gameState = new GameState(Toolbox::getInstance()._dimensions, Toolbox::getInstance().numRandomMines);
    }
}

void render() {
    sf::RenderWindow& window = Toolbox::getInstance().window;
    Toolbox& toolbox = Toolbox::getInstance();
    if (toolbox.numFlags >= 0) {
        toolbox.dig1 = toolbox.flagNumsS[toolbox.numFlags/100];
        toolbox.dig2 = toolbox.flagNumsS[(toolbox.numFlags/10)%10];
        toolbox.dig3 = toolbox.flagNumsS[toolbox.numFlags%10];
    } else {
        toolbox.dig1 = toolbox.flagNumsS[10];
        toolbox.dig2 = toolbox.flagNumsS[-1*toolbox.numFlags/10];
        toolbox.dig3 = toolbox.flagNumsS[-1*toolbox.numFlags%10];
    }
    toolbox.dig1.setPosition(0, toolbox._dimensions.y*32);
    toolbox.dig2.setPosition(21, toolbox._dimensions.y*32);
    toolbox.dig3.setPosition(42, toolbox._dimensions.y*32);
    for (int i = 0; i < toolbox._dimensions.y; i++) {
        for (int j = 0; j < toolbox._dimensions.x; j++) {
            toolbox.gameState->getTile(i, j)->draw();
        }
    }
    window.draw(toolbox.dig1);
    window.draw(toolbox.dig2);
    window.draw(toolbox.dig3);
    window.draw(*toolbox.newGameButton->getSprite());
    window.draw(*toolbox.debugButton->getSprite());
    window.draw(*toolbox.testButton1->getSprite());
    window.draw(*toolbox.testButton2->getSprite());
}

void toggleDebugMode() {
    Toolbox::getInstance().debug = !Toolbox::getInstance().debug;
    for (int i = 0; i < Toolbox::getInstance()._dimensions.y; i++) {
        for (int j = 0; j < Toolbox::getInstance()._dimensions.x; j++) {
            if (Toolbox::getInstance().mines[i][j]) {
                if (getDebugMode()) {
                    Toolbox::getInstance().gameState->getTile(i, j)->setState(Tile::State::EXPLODED);
                } else {
                    Toolbox::getInstance().gameState->getTile(i, j)->setState(Tile::State::HIDDEN);
                }
            }
        }
    }
}
bool getDebugMode() {
    return Toolbox::getInstance().debug;
}