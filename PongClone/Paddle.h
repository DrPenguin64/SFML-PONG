#pragma once

#include "GameGlobals.h"

struct Paddle
{
    float x, y;
    sf::RectangleShape rect;

    Paddle(float _x = 0, float _y = 0);

    void SetPosition(float _x, float _y);

    sf::Vector2f GetPosition();

    /// <summary>
    /// Moves rect to the current x,y position.
    /// </summary>
    void UpdateRect();

    void Update(float dt);

    void Draw();
};

struct PlayerPaddle : Paddle
{
    float speed = 64 * 4;
    void Update(float dt);
};

struct EnemyPaddle : Paddle
{
    float maxSpeed = 64 * 4;
    void Update(float dt);
};

