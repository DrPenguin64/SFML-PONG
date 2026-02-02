#include <iostream>
#include <SFML/Graphics.hpp>
#include "Ball.h"
#include "GameGlobals.h"



Ball::Ball(int _x, int _y, sf::Vector2f _v) {
    circle.setRadius(BALLRADIUS);
    circle.setFillColor(sf::Color::Red);
    x = (float)_x;
    y = (float)_y;
    velocity = _v;
}

sf::Vector2f Ball::GetPosition() { return sf::Vector2f({ Ball::x,Ball::y }); }

void Ball::SetPosition(float _x, float _y)
{
    Ball::x = _x;
    Ball::y = _y;
}

void Ball::Init()
{
    std::cout << "Ball is create!\n";
    Respawn();
}

void Ball::Respawn()
{
    Ball::SetPosition(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
    Ball::velocity = sf::Vector2f(0, -Ball::startSpeed);
}

void Ball::Update(float dt)
{
    //std::cout << "Deltatime is " << dt << "\n";
    // Check for collisions and bounce if applicable

    if (Ball::velocity.y < 0) CheckCollision(enemy, dt);
    else if (Ball::velocity.y > 0) CheckCollision(player, dt, hitMult);

    // Wall collisions
    float _x = Ball::x;
    float _y = Ball::y;
    if (Ball::mode == CollisionMode::Continuous) _x += Ball::velocity.x * dt, _y += Ball::velocity.y * dt;
    if (Ball::velocity.x < 0)
    {
        if (_x - BALLRADIUS <= 0) Ball::velocity.x *= -1;
    }
    else if (Ball::velocity.x > 0)// velocity.x > 0
    {
        if (_x + BALLRADIUS >= SCREEN_WIDTH) Ball::velocity.x *= -1;
    }

    // Detect go past ceiling/floor
    if (Ball::velocity.y < 0 && _y + BALLRADIUS < 0) Ball::Respawn();
    else if (Ball::velocity.y > 0 && _y - BALLRADIUS > SCREEN_HEIGHT) Ball::Respawn();

    std::cout << " velocity is: " << Ball::velocity.x << "," << Ball::velocity.y << "\n";


    Ball::x += Ball::velocity.x * dt;
    Ball::y += Ball::velocity.y * dt;
}


/// <summary>
/// Bounce off of Paddle p.
/// </summary>
/// <param name="p"></param>
void Ball::OnHitPaddle(Paddle p, float multiplier)
{
    std::cout << "Hit paddle!\n";
    // direction vector
    sf::Vector2f direction = (Ball::GetPosition() - p.GetPosition()).normalized(); // points from paddle to ball

    Ball::velocity = direction * (Ball::velocity.length() * multiplier);
    std::cout << "New velocity is: " << Ball::velocity.x << "," << Ball::velocity.y << "\n";
}

void Ball::CheckCollision(Paddle p, float dt, float multiplier)
{
    float _x = Ball::x;
    float _y = Ball::y;
    if (mode == CollisionMode::Continuous)_x += dt * Ball::velocity.x, _y = Ball::y + dt * Ball::velocity.y;


    // Make sure rect reflects current position.
    p.UpdateRect();
    sf::FloatRect bounds = p.rect.getGlobalBounds(); // This takes into account the origin offset since we usesd updaterect

    // Get closest point edge of rect to circle
    float rx = bounds.position.x;
    float ry = bounds.position.y;
    float rw = bounds.size.x;
    float closestX = std::clamp(_x, rx, rx + rw);
    float closestY = std::clamp(_y, ry, ry + bounds.size.y);

    // Get distance from circle origin to closest point on rect
    float dx = closestX - _x;
    float dy = closestY - _y;
    float distanceSquared = dx * dx + dy * dy;

    // <= means intersect or collide
    // < means just if intersect
    if (distanceSquared < BALLRADIUS * BALLRADIUS)
    {
        Ball::OnHitPaddle(p, multiplier);
    }
}

void Ball::Draw()
{
    // Update position of paddle
    Ball::circle.setPosition(sf::Vector2f({ Ball::x - BALLRADIUS,Ball::y - BALLRADIUS }));

    window->draw(Ball::circle);
}

