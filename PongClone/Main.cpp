

#include <iostream>
#include <SFML/Graphics.hpp>
#include "GameGlobals.h"
#include "Ball.h"
#include "Paddle.h"

// Global variables
sf::RenderWindow* window;
sf::Clock game_Clock;

// Three objects
// Player paddle
// Enemy paddle
// Ball
PlayerPaddle player;
EnemyPaddle enemy;
Ball ball;

void Init()
{
    player.SetPosition(SCREEN_WIDTH/2, SCREEN_HEIGHT - 32);
    enemy.SetPosition(SCREEN_WIDTH / 2, 32);
    ball.Init();

}

int main()
{
    window = new sf::RenderWindow(sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "PONG");
    Init();
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (window->isOpen())
    {
        while (const std::optional event = window->pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window->close();

        }
        float dt = game_Clock.restart().asSeconds();
        // Update events
        player.Update(dt);
        enemy.Update(dt);
        ball.Update(dt);
        window->clear();
        // Draw events
        player.Draw();
        enemy.Draw();
        ball.Draw();
       
        window->display();
    }


    return 0;
}
