#pragma once
#include <glm/glm.hpp>
#include "Texture.h"

struct GameObject {
    glm::vec2 Position;
    glm::vec2 Size;
    glm::vec2 Velocity;
    Texture2D Texture;
    bool Destroyed = false;
    int lives = 1;
    int damage = 1;
    bool isBoss = false;
    GameObject() : Position(0.0f), Size(1.0f), Velocity(0.0f), Destroyed(false), lives(1), damage(1), isBoss(false) {}
};
