#pragma once
#include <SFML/Graphics.hpp>

enum CollisionMode { Discrete, Continuous };
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int PADDLEWIDTH = 100;
const int PADDLEHEIGHT = 10;
const int BALLRADIUS = 16;

float FooFloatMoveTowards(float current, float target, float maxStep);