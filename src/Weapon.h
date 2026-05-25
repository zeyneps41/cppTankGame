#pragma once
#include <string>
#include <SFML/Graphics.hpp>

enum class WeaponType { Normal, Rocket, Shotgun, Laser, Grenade };

class Weapon {
protected:
    float fireRate;
    float cooldown;
    int damage;
    int ammo;
    int maxAmmo;
    float reloadTimer;
    float reloadInterval;
    WeaponType type;
    std::string name;

public:
    Weapon(std::string n, float fr, int dmg, int ammoCount, WeaponType t, float reload = 3.f)
        : name(n), fireRate(fr), cooldown(0.f), damage(dmg),
          ammo(ammoCount), maxAmmo(ammoCount), reloadTimer(0.f),
          reloadInterval(reload), type(t) {}

    void update(float dt) {
        if (cooldown > 0.f) cooldown -= dt;
        if (ammo < maxAmmo) {
            reloadTimer += dt;
            if (reloadTimer >= reloadInterval) {
                ammo = maxAmmo;
                reloadTimer = 0.f;
            }
        }
    }

    bool canShoot() const { return cooldown <= 0.f && ammo > 0; }
    void shoot() { cooldown = 1.f / fireRate; ammo--; if (ammo < 0) ammo = 0; }

    int getDamage() const { return damage; }
    int getAmmo() const { return ammo; }
    int getMaxAmmo() const { return maxAmmo; }
    std::string getName() const { return name; }
    WeaponType getType() const { return type; }
    float getReloadTimer() const { return reloadTimer; }
    float getReloadInterval() const { return reloadInterval; }

    virtual ~Weapon() {}
};

class NormalGun : public Weapon {
public:
    NormalGun() : Weapon("Normal Top", 2.f, 10, 20, WeaponType::Normal, 4.f) {}
};

class RocketLauncher : public Weapon {
public:
    RocketLauncher() : Weapon("Roket", 0.8f, 40, 5, WeaponType::Rocket, 6.f) {}
};

class Shotgun : public Weapon {
public:
    Shotgun() : Weapon("Shotgun", 1.f, 15, 8, WeaponType::Shotgun, 5.f) {}
};

class LaserGun : public Weapon {
public:
    LaserGun() : Weapon("Lazer", 5.f, 5, 30, WeaponType::Laser, 3.f) {}
};

class GrenadeLauncher : public Weapon {
public:
    GrenadeLauncher() : Weapon("Bomba", 0.5f, 60, 3, WeaponType::Grenade, 8.f) {}
};

class WeaponFactory {
public:
    static Weapon* create(WeaponType type) {
        switch (type) {
            case WeaponType::Rocket:  return new RocketLauncher();
            case WeaponType::Shotgun: return new Shotgun();
            case WeaponType::Laser:   return new LaserGun();
            case WeaponType::Grenade: return new GrenadeLauncher();
            default:                  return new NormalGun();
        }
    }
};