#pragma once
#include <SFML/Graphics.hpp>
#include "Weapon.h"
#include <cmath>
#include <string>

class Cloud {
private:
    sf::Vector2f position;
    WeaponType weaponType;
    bool collected;
    float bobTimer;

    sf::CircleShape c1, c2, c3, c4;
    const sf::Font* fontPtr;
    std::string labelStr;
    sf::Color cloudColor;

public:
    Cloud(float x, float y, WeaponType type, const sf::Font& font)
        : position(x, y), weaponType(type), collected(false), bobTimer(0.f), fontPtr(&font) {

        switch (type) {
            case WeaponType::Rocket:
                labelStr = "ROKET";
                cloudColor = sf::Color(255, 140, 60, 210);
                break;
            case WeaponType::Shotgun:
                labelStr = "SHOTGUN";
                cloudColor = sf::Color(140, 255, 140, 210);
                break;
            case WeaponType::Laser:
                labelStr = "LAZER";
                cloudColor = sf::Color(100, 200, 255, 210);
                break;
            case WeaponType::Grenade:
                labelStr = "BOMBA";
                cloudColor = sf::Color(255, 80, 80, 210);
                break;
            default:
                labelStr = "NORMAL";
                cloudColor = sf::Color(220, 220, 255, 210);
                break;
        }

        c1.setRadius(24.f);
        c1.setOrigin(sf::Vector2f(24.f, 24.f));
        c2.setRadius(17.f);
        c2.setOrigin(sf::Vector2f(17.f, 17.f));
        c3.setRadius(19.f);
        c3.setOrigin(sf::Vector2f(19.f, 19.f));
        c4.setRadius(15.f);
        c4.setOrigin(sf::Vector2f(15.f, 15.f));

        c1.setFillColor(cloudColor);
        c2.setFillColor(cloudColor);
        c3.setFillColor(cloudColor);
        c4.setFillColor(cloudColor);

        updatePositions(0.f);
    }

    void updatePositions(float offset) {
        c1.setPosition(position + sf::Vector2f(0.f, offset));
        c2.setPosition(position + sf::Vector2f(-24.f, 8.f + offset));
        c3.setPosition(position + sf::Vector2f(24.f, 8.f + offset));
        c4.setPosition(position + sf::Vector2f(0.f, -20.f + offset));
    }

    void update(float dt) {
        if (collected) return;
        bobTimer += dt;
        updatePositions(std::sin(bobTimer * 2.f) * 5.f);
    }

    void draw(sf::RenderWindow& window) {
        if (collected) return;
        window.draw(c1);
        window.draw(c2);
        window.draw(c3);
        window.draw(c4);

        sf::Text label(*fontPtr, labelStr, 11);
        label.setFillColor(sf::Color(30, 30, 30));
        label.setStyle(sf::Text::Bold);
        label.setOrigin(sf::Vector2f(
            label.getLocalBounds().size.x / 2.f,
            label.getLocalBounds().size.y / 2.f));
        label.setPosition(c1.getPosition());
        window.draw(label);
    }

    sf::FloatRect getBounds() const { return c1.getGlobalBounds(); }
    WeaponType getWeaponType() const { return weaponType; }
    bool isCollected() const { return collected; }
    void collect() { collected = true; }
};