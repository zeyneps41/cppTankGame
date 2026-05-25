#pragma once
#include "Entity.h"
#include <cmath>

class Bullet : public Entity {
private:
    sf::Vector2f direction;
    sf::Vector2f velocity;
    int damage;
    bool active;
    sf::ConvexShape shape;
    float gravity;

public:
    Bullet(float x, float y, sf::Vector2f dir, int dmg, sf::Color color, float spd = 500.f, float grav = 200.f)
        : Entity(x, y, 1, spd), direction(dir), damage(dmg), active(true), gravity(grav) {
        velocity = dir * spd;

        shape.setPointCount(8);
        float rx = 5.f, ry = 10.f;
        for (int i = 0; i < 8; i++) {
            float angle = i * 3.14159f * 2.f / 8;
            shape.setPoint(i, sf::Vector2f(rx * std::cos(angle), ry * std::sin(angle)));
        }
        shape.setFillColor(color);
        shape.setPosition(position);

        float angle = std::atan2(dir.y, dir.x) * 180.f / 3.14159f + 90.f;
        shape.setRotation(sf::degrees(angle));
    }

    void update(float dt) override {
        // Yerçekimi uygula
        velocity.y += gravity * dt;

        position += velocity * dt;
        shape.setPosition(position);

        // Merminin yönüne göre döndür
        float angle = std::atan2(velocity.y, velocity.x) * 180.f / 3.14159f + 90.f;
        shape.setRotation(sf::degrees(angle));

        if (position.x < -20 || position.x > 820 ||
            position.y < -20 || position.y > 620)
            active = false;
    }

    void draw(sf::RenderWindow& window) override {
        if (active) window.draw(shape);
    }

    sf::FloatRect getBounds() const override {
        return shape.getGlobalBounds();
    }

    bool isActive() const { return active; }
    void setActive(bool a) { active = a; }
    int getDamage() const { return damage; }
};