#include "Paddle.h"
#include "Ball.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include "GameGlobals.h"

extern Ball ball;
extern sf::RenderWindow* window;


Paddle::Paddle(float _x, float _y) {
    Paddle::rect.setSize(sf::Vector2f({ PADDLEWIDTH,PADDLEHEIGHT }));
    Paddle::rect.setFillColor(sf::Color::White);
    Paddle::x = _x;
    Paddle::y = _y;
}

void Paddle::SetPosition(float _x, float _y)
{
    Paddle::x = _x;
    Paddle::y = _y;
}

sf::Vector2f Paddle::GetPosition()
{
    return sf::Vector2f(Paddle::x, Paddle::y);
}

/// <summary>
/// Moves rect to the current x,y position.
/// </summary>
void Paddle::UpdateRect()
{
    Paddle::rect.setPosition(sf::Vector2f({ Paddle::x - PADDLEWIDTH / 2,Paddle::y - PADDLEHEIGHT / 2 }));
}


void Paddle::Draw()
{
    // Update position of paddle
    Paddle::rect.setPosition(sf::Vector2f({ Paddle::x - PADDLEWIDTH / 2,Paddle::y - PADDLEHEIGHT / 2 }));

    window->draw(Paddle::rect);
}


void PlayerPaddle::Update(float dt)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        // W is currently being held down
        x += speed * dt; // move player up
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        // W is currently being held down
        x -= speed * dt; // move player up
    }
}

void EnemyPaddle::Update(float dt)
{
    x = FooFloatMoveTowards(x, ball.x, maxSpeed * dt);
}
