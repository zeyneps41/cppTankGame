#pragma once
#include "Entity.h"
#include "Bullet.h"
#include "Weapon.h"
#include <vector>
#include <memory>
#include <cmath>

class Tank : public Entity {
private:
    // Gövde parçaları
    sf::RectangleShape body;
    sf::RectangleShape turret;
    sf::RectangleShape barrel;
    sf::RectangleShape track;
    sf::CircleShape wheel1, wheel2, wheel3, wheel4;
    sf::RectangleShape hatch;
    sf::RectangleShape exhaustPipe;

    Weapon* weapon;
    bool facingRight;
    sf::Color tankColor;
    sf::Color darkColor;
    std::string name;
    float barrelAngle;

public:
    Tank(float x, float y, sf::Color color, std::string n, bool right)
        : Entity(x, y, 100, 120.f), facingRight(right), tankColor(color), name(n), barrelAngle(0.f) {

        weapon = new NormalGun();
        darkColor = sf::Color(
            std::max(0, (int)color.r - 40),
            std::max(0, (int)color.g - 40),
            std::max(0, (int)color.b - 40));

        // Palet
        track.setSize(sf::Vector2f(96.f, 18.f));
        track.setOrigin(sf::Vector2f(48.f, 9.f));
        track.setFillColor(sf::Color(40, 30, 15));

        // Tekerlekler
        for (auto* w : {&wheel1, &wheel2, &wheel3, &wheel4}) {
            w->setRadius(8.f);
            w->setOrigin(sf::Vector2f(8.f, 8.f));
            w->setFillColor(sf::Color(70, 55, 25));
            w->setOutlineThickness(2.f);
            w->setOutlineColor(sf::Color(30, 20, 10));
        }

        // Ana gövde
        body.setSize(sf::Vector2f(84.f, 32.f));
        body.setOrigin(sf::Vector2f(42.f, 16.f));
        body.setFillColor(color);
        body.setOutlineThickness(2.f);
        body.setOutlineColor(darkColor);

        // Taret (yuvarlak görünüm için biraz küçük)
        turret.setSize(sf::Vector2f(44.f, 22.f));
        turret.setOrigin(sf::Vector2f(22.f, 11.f));
        turret.setFillColor(darkColor);
        turret.setOutlineThickness(2.f);
        turret.setOutlineColor(sf::Color(
            std::max(0, (int)color.r - 70),
            std::max(0, (int)color.g - 70),
            std::max(0, (int)color.b - 70)));

        // Kaçış kapağı (taret üstü detay)
        hatch.setSize(sf::Vector2f(14.f, 8.f));
        hatch.setOrigin(sf::Vector2f(7.f, 4.f));
        hatch.setFillColor(sf::Color(
            std::max(0, (int)color.r - 60),
            std::max(0, (int)color.g - 60),
            std::max(0, (int)color.b - 60)));

        // Egzoz borusu
        exhaustPipe.setSize(sf::Vector2f(6.f, 14.f));
        exhaustPipe.setOrigin(sf::Vector2f(3.f, 7.f));
        exhaustPipe.setFillColor(sf::Color(50, 50, 50));

        // Namlu
        barrel.setSize(sf::Vector2f(42.f, 7.f));
        barrel.setFillColor(sf::Color(40, 40, 40));
        barrel.setOutlineThickness(1.f);
        barrel.setOutlineColor(sf::Color(20, 20, 20));

        updateShapes();
    }

    void updateShapes() {
        float dir = facingRight ? 1.f : -1.f;

        // Palet
        track.setPosition(position + sf::Vector2f(0.f, 20.f));

        // Tekerlekler
        wheel1.setPosition(position + sf::Vector2f(-34.f, 20.f));
        wheel2.setPosition(position + sf::Vector2f(-12.f, 22.f));
        wheel3.setPosition(position + sf::Vector2f(12.f, 22.f));
        wheel4.setPosition(position + sf::Vector2f(34.f, 20.f));

        // Gövde
        body.setPosition(position + sf::Vector2f(0.f, 4.f));

        // Taret
        turret.setPosition(position + sf::Vector2f(dir * 4.f, -8.f));

        // Kaçış kapağı
        hatch.setPosition(position + sf::Vector2f(dir * 2.f, -14.f));

        // Egzoz borusu (arkada)
        exhaustPipe.setPosition(position + sf::Vector2f(-dir * 38.f, 0.f));

        // Namlu
        sf::Vector2f barrelBase = position + sf::Vector2f(dir * 20.f, -8.f);
        barrel.setOrigin(sf::Vector2f(0.f, 3.5f));
        barrel.setPosition(barrelBase);
        float renderAngle = facingRight ? barrelAngle : (180.f - barrelAngle);
        barrel.setRotation(sf::degrees(renderAngle));
    }

    void update(float dt) override {
        updateShapes();
        if (weapon) weapon->update(dt);
    }

    void moveLeft(float dt)  { position.x -= speed * dt; clamp(); }
    void moveRight(float dt) { position.x += speed * dt; clamp(); }

    void aimUp(float dt) {
        barrelAngle -= 70.f * dt;
        if (barrelAngle < -80.f) barrelAngle = -80.f;
    }
    void aimDown(float dt) {
        barrelAngle += 70.f * dt;
        if (barrelAngle > 10.f) barrelAngle = 10.f;
    }

    void clamp() {
        position.x = std::max(55.f, std::min(position.x, 745.f));
    }

    void setFacingRight(bool r) { facingRight = r; }

    std::vector<std::unique_ptr<Bullet>> shoot() {
        std::vector<std::unique_ptr<Bullet>> bullets;
        if (!weapon || !weapon->canShoot()) return bullets;

        weapon->shoot();

        float dir = facingRight ? 1.f : -1.f;
        float angleRad = barrelAngle * 3.14159f / 180.f;
        sf::Vector2f bulletDir(dir * std::cos(angleRad), std::sin(angleRad));
        float len = std::sqrt(bulletDir.x*bulletDir.x + bulletDir.y*bulletDir.y);
        bulletDir /= len;

        sf::Vector2f bulletPos = position + sf::Vector2f(dir * 62.f, -8.f + std::sin(angleRad) * 42.f);

        sf::Color bulletColor = sf::Color::Yellow;
        if (weapon->getType() == WeaponType::Rocket)
            bulletColor = sf::Color(255, 100, 0);
        else if (weapon->getType() == WeaponType::Shotgun)
            bulletColor = sf::Color(100, 255, 100);
        else if (weapon->getType() == WeaponType::Laser)
            bulletColor = sf::Color(0, 200, 255);
        else if (weapon->getType() == WeaponType::Grenade)
            bulletColor = sf::Color(200, 50, 50);

        if (weapon->getType() == WeaponType::Shotgun) {
            for (float spread : {-0.15f, 0.f, 0.15f}) {
                sf::Vector2f d(bulletDir.x, bulletDir.y + spread);
                float l = std::sqrt(d.x*d.x + d.y*d.y);
                d /= l;
                bullets.push_back(std::make_unique<Bullet>(
                    bulletPos.x, bulletPos.y, d, weapon->getDamage(), sf::Color(100, 255, 100)));
            }
        } else {
            bullets.push_back(std::make_unique<Bullet>(
                bulletPos.x, bulletPos.y, bulletDir, weapon->getDamage(), bulletColor));
        }
        return bullets;
    }

    void pickupWeapon(WeaponType type) {
        delete weapon;
        weapon = WeaponFactory::create(type);
    }

    void draw(sf::RenderWindow& window) override {
        window.draw(track);
        window.draw(wheel1);
        window.draw(wheel2);
        window.draw(wheel3);
        window.draw(wheel4);
        window.draw(body);
        window.draw(exhaustPipe);
        window.draw(turret);
        window.draw(hatch);
        window.draw(barrel);
    }

    sf::FloatRect getBounds() const override { return body.getGlobalBounds(); }
    sf::FloatRect getBarrelTip() const { return barrel.getGlobalBounds(); }
    Weapon* getWeapon() const { return weapon; }
    std::string getName() const { return name; }
    bool isFacingRight() const { return facingRight; }
    float getBarrelAngle() const { return barrelAngle; }

    ~Tank() { delete weapon; }
};