#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include "Tank.h"
#include "Cloud.h"

template<typename T>
class ObjectPool {
    std::vector<std::unique_ptr<T>> pool;
public:
    void add(std::unique_ptr<T> obj) { pool.push_back(std::move(obj)); }
    std::vector<std::unique_ptr<T>>& getAll() { return pool; }
    void cleanup() {
        pool.erase(std::remove_if(pool.begin(), pool.end(),
            [](const std::unique_ptr<T>& b) { return !b->isActive(); }),
            pool.end());
    }
};

class Game {
private:
    static Game* instance;
    sf::RenderWindow window;
    sf::Clock clock;
    sf::Font font;

    Tank tank1, tank2;
    ObjectPool<Bullet> bullets1, bullets2;
    std::vector<Cloud> clouds;

    sf::SoundBuffer normalBuf, rocketBuf, shotgunBuf, laserBuf, grenadeBuf;
    sf::Sound normalSound, rocketSound, shotgunSound, laserSound, grenadeSound;

    sf::RectangleShape sky;
    sf::RectangleShape ground;
    std::vector<sf::CircleShape> grassTufts;

    float cloudSpawnTimer;
    float cloudSpawnInterval;
    bool gameOver;
    std::string winner;

    Game() :
        window(sf::VideoMode({800u, 600u}), "Tank Oyunu"),
        tank1(150.f, 450.f, sf::Color(60, 120, 60), "Oyuncu 1", true),
        tank2(650.f, 450.f, sf::Color(160, 60, 60), "Oyuncu 2", false),
        normalSound(normalBuf),
        rocketSound(rocketBuf),
        shotgunSound(shotgunBuf),
        laserSound(laserBuf),
        grenadeSound(grenadeBuf),
        cloudSpawnTimer(0.f),
        cloudSpawnInterval(6.f),
        gameOver(false)
    {
        font.openFromFile("arial.ttf");
        window.setFramerateLimit(60);

        normalBuf.loadFromFile("normal.wav");
        rocketBuf.loadFromFile("rocket.wav");
        shotgunBuf.loadFromFile("shotgun.wav");
        laserBuf.loadFromFile("normal.wav");
        grenadeBuf.loadFromFile("rocket.wav");

        normalSound.setBuffer(normalBuf);
        rocketSound.setBuffer(rocketBuf);
        shotgunSound.setBuffer(shotgunBuf);
        laserSound.setBuffer(laserBuf);
        grenadeSound.setBuffer(grenadeBuf);

        sky.setSize(sf::Vector2f(800.f, 600.f));
        sky.setFillColor(sf::Color(135, 206, 235));

        ground.setSize(sf::Vector2f(800.f, 230.f));
        ground.setPosition(sf::Vector2f(0.f, 370.f));
        ground.setFillColor(sf::Color(80, 140, 60));

        srand(42);
        for (int i = 0; i < 40; i++) {
            sf::CircleShape tuft(4.f + rand() % 4, 3);
            tuft.setPosition(sf::Vector2f(rand() % 800, 365.f + rand() % 10));
            tuft.setFillColor(sf::Color(50 + rand()%40, 130 + rand()%40, 40));
            grassTufts.push_back(tuft);
        }

        for (int i = 0; i < 4; i++) spawnCloud();
    }

    void spawnCloud() {
        float x = 80.f + rand() % 640;
        float y = 50.f + rand() % 200;
        WeaponType types[] = {
            WeaponType::Rocket,
            WeaponType::Shotgun,
            WeaponType::Laser,
            WeaponType::Grenade,
            WeaponType::Normal
        };
        WeaponType t = types[rand() % 5];
        clouds.emplace_back(x, y, t, font);
    }

    void playShootSound(WeaponType type) {
        switch (type) {
            case WeaponType::Rocket:  rocketSound.play(); break;
            case WeaponType::Shotgun: shotgunSound.play(); break;
            case WeaponType::Laser:   laserSound.play(); break;
            case WeaponType::Grenade: grenadeSound.play(); break;
            default:                  normalSound.play(); break;
        }
    }

    void handleEvents() {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (event->is<sf::Event::KeyPressed>()) {
                const auto* key = event->getIf<sf::Event::KeyPressed>();
                if (!key) continue;

                if (key->code == sf::Keyboard::Key::Space && !gameOver) {
                    auto bs = tank1.shoot();
                    if (!bs.empty()) {
                        playShootSound(tank1.getWeapon()->getType());
                        for (auto& b : bs) bullets1.add(std::move(b));
                    }
                }
                if (key->code == sf::Keyboard::Key::Enter && !gameOver) {
                    auto bs = tank2.shoot();
                    if (!bs.empty()) {
                        playShootSound(tank2.getWeapon()->getType());
                        for (auto& b : bs) bullets2.add(std::move(b));
                    }
                }
                if (key->code == sf::Keyboard::Key::R && gameOver) {
                    restartGame();
                }
            }
        }
    }

    void handleMovement(float dt) {
        if (gameOver) return;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            tank1.moveLeft(dt);
            tank1.setFacingRight(false);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            tank1.moveRight(dt);
            tank1.setFacingRight(true);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) tank1.aimUp(dt);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) tank1.aimDown(dt);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            tank2.moveLeft(dt);
            tank2.setFacingRight(false);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            tank2.moveRight(dt);
            tank2.setFacingRight(true);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))   tank2.aimUp(dt);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) tank2.aimDown(dt);
    }

    void update(float dt) {
        if (gameOver) return;

        tank1.update(dt);
        tank2.update(dt);

        for (auto& b : bullets1.getAll()) b->update(dt);
        for (auto& b : bullets2.getAll()) b->update(dt);

        cloudSpawnTimer += dt;
        if (cloudSpawnTimer >= cloudSpawnInterval) {
            clouds.erase(std::remove_if(clouds.begin(), clouds.end(),
                [](const Cloud& c) { return c.isCollected(); }), clouds.end());
            spawnCloud();
            cloudSpawnTimer = 0.f;
        }
        for (auto& c : clouds) c.update(dt);

        // bullet1 → tank2
        for (auto& b : bullets1.getAll()) {
            if (!b->isActive()) continue;
            if (b->getBounds().findIntersection(tank2.getBounds())) {
                tank2.takeDamage(b->getDamage());
                b->setActive(false);
            }
        }

        // bullet2 → tank1
        for (auto& b : bullets2.getAll()) {
            if (!b->isActive()) continue;
            if (b->getBounds().findIntersection(tank1.getBounds())) {
                tank1.takeDamage(b->getDamage());
                b->setActive(false);
            }
        }

        // Bulut toplama - mermi çarpınca
        for (auto& c : clouds) {
            if (c.isCollected()) continue;
            for (auto& b : bullets1.getAll()) {
                if (!b->isActive()) continue;
                if (b->getBounds().findIntersection(c.getBounds())) {
                    tank1.pickupWeapon(c.getWeaponType());
                    c.collect();
                    b->setActive(false);
                    break;
                }
            }
            if (c.isCollected()) continue;
            for (auto& b : bullets2.getAll()) {
                if (!b->isActive()) continue;
                if (b->getBounds().findIntersection(c.getBounds())) {
                    tank2.pickupWeapon(c.getWeaponType());
                    c.collect();
                    b->setActive(false);
                    break;
                }
            }
        }

        bullets1.cleanup();
        bullets2.cleanup();

        if (tank1.getHealth() <= 0 && !gameOver) {
            gameOver = true;
            winner = "Oyuncu 2 Kazandi!";
        }
        if (tank2.getHealth() <= 0 && !gameOver) {
            gameOver = true;
            winner = "Oyuncu 1 Kazandi!";
        }
    }

    void drawHUD() {
        // Tank1 sol üst
        sf::RectangleShape hud1bg(sf::Vector2f(185.f, 60.f));
        hud1bg.setPosition(sf::Vector2f(10.f, 10.f));
        hud1bg.setFillColor(sf::Color(0, 0, 0, 160));
        window.draw(hud1bg);

        sf::Text t1name(font, tank1.getName(), 14);
        t1name.setPosition(sf::Vector2f(15.f, 12.f));
        t1name.setFillColor(sf::Color(100, 220, 100));
        window.draw(t1name);

        sf::RectangleShape hpBg1(sf::Vector2f(160.f, 12.f));
        hpBg1.setPosition(sf::Vector2f(15.f, 30.f));
        hpBg1.setFillColor(sf::Color(80, 0, 0));
        window.draw(hpBg1);
        sf::RectangleShape hp1(sf::Vector2f(160.f * std::max(0, tank1.getHealth()) / 100.f, 12.f));
        hp1.setPosition(sf::Vector2f(15.f, 30.f));
        hp1.setFillColor(sf::Color(0, 200, 0));
        window.draw(hp1);
        sf::Text t1hp(font, "Can: " + std::to_string(std::max(0, tank1.getHealth())), 11);
        t1hp.setPosition(sf::Vector2f(15.f, 31.f));
        t1hp.setFillColor(sf::Color::White);
        window.draw(t1hp);

        std::string w1 = tank1.getWeapon() ? tank1.getWeapon()->getName() : "-";
        sf::Text t1wpn(font, "Silah: " + w1, 11);
        t1wpn.setPosition(sf::Vector2f(15.f, 46.f));
        t1wpn.setFillColor(sf::Color::Yellow);
        window.draw(t1wpn);

        // Tank2 sağ üst
        sf::RectangleShape hud2bg(sf::Vector2f(185.f, 60.f));
        hud2bg.setPosition(sf::Vector2f(605.f, 10.f));
        hud2bg.setFillColor(sf::Color(0, 0, 0, 160));
        window.draw(hud2bg);

        sf::Text t2name(font, tank2.getName(), 14);
        t2name.setPosition(sf::Vector2f(610.f, 12.f));
        t2name.setFillColor(sf::Color(220, 100, 100));
        window.draw(t2name);

        sf::RectangleShape hpBg2(sf::Vector2f(160.f, 12.f));
        hpBg2.setPosition(sf::Vector2f(610.f, 30.f));
        hpBg2.setFillColor(sf::Color(80, 0, 0));
        window.draw(hpBg2);
        sf::RectangleShape hp2(sf::Vector2f(160.f * std::max(0, tank2.getHealth()) / 100.f, 12.f));
        hp2.setPosition(sf::Vector2f(610.f, 30.f));
        hp2.setFillColor(sf::Color(200, 0, 0));
        window.draw(hp2);
        sf::Text t2hp(font, "Can: " + std::to_string(std::max(0, tank2.getHealth())), 11);
        t2hp.setPosition(sf::Vector2f(610.f, 31.f));
        t2hp.setFillColor(sf::Color::White);
        window.draw(t2hp);

        std::string w2 = tank2.getWeapon() ? tank2.getWeapon()->getName() : "-";
        sf::Text t2wpn(font, "Silah: " + w2, 11);
        t2wpn.setPosition(sf::Vector2f(610.f, 46.f));
        t2wpn.setFillColor(sf::Color::Yellow);
        window.draw(t2wpn);
    }

    void render() {
        window.clear();

        if (!gameOver) {
            window.draw(sky);
            window.draw(ground);
            for (auto& g : grassTufts) window.draw(g);
            for (auto& c : clouds) c.draw(window);
            for (auto& b : bullets1.getAll()) b->draw(window);
            for (auto& b : bullets2.getAll()) b->draw(window);
            tank1.draw(window);
            tank2.draw(window);
            drawHUD();
        } else {
            // Tam siyah ekran
            sf::RectangleShape blackBg(sf::Vector2f(800.f, 600.f));
            blackBg.setPosition(sf::Vector2f(0.f, 0.f));
            blackBg.setFillColor(sf::Color::Black);
            window.draw(blackBg);

            sf::Text gameOverText(font, "GAME OVER", 80);
            gameOverText.setStyle(sf::Text::Bold);
            gameOverText.setOrigin(sf::Vector2f(
                gameOverText.getLocalBounds().size.x / 2.f,
                gameOverText.getLocalBounds().size.y / 2.f));
            gameOverText.setPosition(sf::Vector2f(400.f, 160.f));
            gameOverText.setFillColor(sf::Color::Red);
            window.draw(gameOverText);

            sf::Text winText(font, winner, 48);
            winText.setStyle(sf::Text::Bold);
            winText.setOrigin(sf::Vector2f(
                winText.getLocalBounds().size.x / 2.f,
                winText.getLocalBounds().size.y / 2.f));
            winText.setPosition(sf::Vector2f(400.f, 300.f));
            winText.setFillColor(sf::Color::Yellow);
            window.draw(winText);

            sf::Text restartText(font, "R - Yeniden Basla", 28);
            restartText.setOrigin(sf::Vector2f(
                restartText.getLocalBounds().size.x / 2.f,
                restartText.getLocalBounds().size.y / 2.f));
            restartText.setPosition(sf::Vector2f(400.f, 420.f));
            restartText.setFillColor(sf::Color::White);
            window.draw(restartText);
        }

        window.display();
    }

    void restartGame() {
        tank1 = Tank(150.f, 450.f, sf::Color(60, 120, 60), "Oyuncu 1", true);
        tank2 = Tank(650.f, 450.f, sf::Color(160, 60, 60), "Oyuncu 2", false);
        bullets1 = ObjectPool<Bullet>();
        bullets2 = ObjectPool<Bullet>();
        clouds.clear();
        for (int i = 0; i < 4; i++) spawnCloud();
        cloudSpawnTimer = 0.f;
        gameOver = false;
        winner = "";
    }

public:
    static Game* getInstance() {
        if (!instance) instance = new Game();
        return instance;
    }

    void run() {
        while (window.isOpen()) {
            float dt = clock.restart().asSeconds();
            handleEvents();
            handleMovement(dt);
            update(dt);
            render();
        }
    }
};

Game* Game::instance = nullptr;