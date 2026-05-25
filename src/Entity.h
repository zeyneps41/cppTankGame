#pragma once
#include <SFML/Graphics.hpp>

class Entity {
protected:
    sf::Vector2f position;
    int health;
    float speed;

public:
    Entity(float x, float y, int hp, float spd)
        : position(x, y), health(hp), speed(spd) {}

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;

    void takeDamage(int dmg) { health -= dmg; }
    bool isDead() const { return health <= 0; }
    int getHealth() const { return health; }
    sf::Vector2f getPosition() const { return position; }
    virtual sf::FloatRect getBounds() const = 0;
    virtual ~Entity() {}
};