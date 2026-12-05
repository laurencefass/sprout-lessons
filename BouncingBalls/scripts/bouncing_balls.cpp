#include "script.hpp"
#include <array>
#include <string>
#include <algorithm>

using namespace s2d;

class Ball {
public:
    Panel* sprite = nullptr;

    bool active = false;

    float x = 0;
    float y = 0;
    float velocity = 0;

    int bounces = 0;

    void spawn(float mouseX, float mouseY) {
        x = mouseX;
        y = mouseY;
        velocity = 0;
        bounces = 0;
        active = true;

        sprite->style.color = raylib::Color(
            GetRandomValue(60, 255),
            GetRandomValue(60, 255),
            GetRandomValue(60, 255),
            255
        );

        render();
    }

    void update(
        float delta,
        float gravity,
        float elasticity,
        int maxBounces
    ) {
        if (!active) return;

        velocity += gravity * delta;
        y += velocity * delta;

        if (y >= 440 && velocity > 0) {
            y = 440;
            velocity = -velocity * elasticity;
            bounces++;

            if (bounces >= maxBounces) {
                active = false;
            }
        }

        render();
    }

    void render() {
        sprite->position.x = active ? x - 20 : -100;
        sprite->position.y = active ? y - 20 : -100;
    }
};

class BouncingBalls : public Script {
public:
    EXPORT(float, gravity, 800.0f);
    EXPORT(float, elasticity, 0.75f);
    EXPORT(int, maxBounces, 3);

    std::array<Ball, 50> balls{};
    Label* ballCountLabel = nullptr;

    void ready() override {
        ballCountLabel = findNode<Label>("BallCount");

        for (int i = 0; i < 50; i++) {
            balls[i].sprite = findNode<Panel>(
                "Ball" + std::to_string(i)
            );
        }
    }

    void process(float delta) override {
        delta = std::min(delta, 0.05f);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            auto mouse = getMousePosition();

            if (
                mouse.x >= 20 &&
                mouse.x <= 780 &&
                mouse.y >= 50 &&
                mouse.y < 440
            ) {
                spawnBall(mouse.x, mouse.y);
            }
        }

        int count = 0;

        for (auto& ball : balls) {
            ball.update(
                delta,
                gravity,
                elasticity,
                maxBounces
            );

            if (ball.active) count++;
        }

        if (ballCountLabel) {
            ballCountLabel->text =
                "Balls: " + std::to_string(count);
        }
    }

    void spawnBall(float x, float y) {
        for (auto& ball : balls) {
            if (!ball.active && ball.sprite) {
                ball.spawn(x, y);
                return;
            }
        }
    }
};

REGISTER_SCRIPT(BouncingBalls)
