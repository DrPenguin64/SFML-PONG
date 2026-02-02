#pragma once
#include <SFML/Graphics.hpp>
#include "GameGlobals.h"
#include "Paddle.h"

extern PlayerPaddle player;
extern EnemyPaddle enemy;
extern sf::RenderWindow* window;

struct Ball
{
    float x, y;
    float startSpeed = 32 * 9;
    float hitMult = 1.1f; // speed multiplier
    sf::Vector2f velocity;
    sf::CircleShape circle;
    CollisionMode mode = CollisionMode::Continuous;

    Ball(int _x = 0, int _y = 0, sf::Vector2f _v = sf::Vector2f{ 0,0 });

    sf::Vector2f GetPosition();

    void SetPosition(float _x, float _y);

    void Init();

    void Respawn();

    void Update(float dt);


    /// <summary>
    /// Bounce off of Paddle p.
    /// </summary>
    /// <param name="p"></param>
    void OnHitPaddle(Paddle p, float multiplier = 1);

    void CheckCollision(Paddle p, float dt, float multiplier = 1.0f);

    void Draw();
};
