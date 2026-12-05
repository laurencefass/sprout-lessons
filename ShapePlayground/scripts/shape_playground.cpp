#include "script.hpp"
#include <array>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

using namespace s2d;

class Shape {
protected:
    float x = 0;
    float y = 0;

    float vx = 0;
    float vy = 0;

    raylib::Color color{255, 255, 255, 255};

public:
    bool active = false;

    Node2D* sprite = nullptr;
    std::vector<Panel*> parts;

    virtual ~Shape() = default;

    virtual void move(float delta) = 0;

    virtual bool contains(float mx, float my) const = 0;

    virtual void onClick() {
        vx = -vx;
        vy = -vy;

        randomColor();
    }

    void spawn() {
        active = true;

        x = GetRandomValue(30, 770);
        y = GetRandomValue(100, 430);

        vx = GetRandomValue(80, 180);
        vy = GetRandomValue(80, 180);

        if (GetRandomValue(0, 1)) vx = -vx;
        if (GetRandomValue(0, 1)) vy = -vy;

        randomColor();
        render();
    }

    void randomColor() {
        color = raylib::Color(
            GetRandomValue(60, 255),
            GetRandomValue(60, 255),
            GetRandomValue(60, 255),
            255
        );

        for (auto* part : parts) {
            if (part) part->style.color = color;
        }
    }

    void bounceX() {
        if (x < 25 || x > 775) {
            x = std::clamp(x, 25.0f, 775.0f);
            vx = -vx;
        }
    }

    void bounceY() {
        if (y < 90 || y > 440) {
            y = std::clamp(y, 90.0f, 440.0f);
            vy = -vy;
        }
    }

    void update(float delta) {
        if (!active) return;

        move(delta);
        render();
    }

    void render() {
        if (!sprite) return;

        sprite->position.x = active ? x - 25 : -100;
        sprite->position.y = active ? y - 25 : -100;
    }

    void remove() {
        active = false;
        render();
    }
};

class Circle : public Shape {
public:
    void move(float delta) override {
        x += vx * delta;
        y += vy * delta;

        bounceX();
        bounceY();
    }

    bool contains(float mx, float my) const override {
        float dx = mx - x;
        float dy = my - y;

        return dx * dx + dy * dy <= 625;
    }
};

class Square : public Shape {
public:
    void move(float delta) override {
        x += vx * delta;

        bounceX();
    }

    bool contains(float mx, float my) const override {
        return std::abs(mx - x) <= 25 &&
               std::abs(my - y) <= 25;
    }
};

class Triangle : public Shape {
public:
    void move(float delta) override {
        y += vy * delta;

        bounceY();
    }

    bool contains(float mx, float my) const override {
        float localY = my - y + 25;

        if (localY < 0 || localY > 50) {
            return false;
        }

        float halfWidth = localY / 2;

        return std::abs(mx - x) <= halfWidth;
    }
};

class ShapePlayground : public Script {
public:
    EXPORT(float, speed, 1.0f);

    std::array<Circle, 20> circles{};
    std::array<Square, 20> squares{};
    std::array<Triangle, 20> triangles{};

    std::vector<Shape*> shapes;

    Label* countLabel = nullptr;

    void ready() override {
        countLabel = findNode<Label>("ShapeCount");

        for (int i = 0; i < 20; i++) {
            std::string id = std::to_string(i);

            auto* circle = findNode<Panel>("Circle" + id);
            auto* square = findNode<Panel>("Square" + id);

            circles[i].sprite = circle;
            circles[i].parts.push_back(circle);

            squares[i].sprite = square;
            squares[i].parts.push_back(square);

            triangles[i].sprite = findNode<Node2D>(
                "Triangle" + id
            );

            for (int j = 0; j < 25; j++) {
                triangles[i].parts.push_back(
                    findNode<Panel>(
                        "Triangle" + id +
                        "Part" + std::to_string(j)
                    )
                );
            }

            shapes.push_back(&circles[i]);
            shapes.push_back(&squares[i]);
            shapes.push_back(&triangles[i]);
        }

        auto* circleButton = findNode<Button>("AddCircle");
        auto* squareButton = findNode<Button>("AddSquare");
        auto* triangleButton = findNode<Button>("AddTriangle");
        auto* clearButton = findNode<Button>("Clear");

        if (circleButton) {
            connect(circleButton, "pressed", [this]() {
                spawnShape(circles);
            });
        }

        if (squareButton) {
            connect(squareButton, "pressed", [this]() {
                spawnShape(squares);
            });
        }

        if (triangleButton) {
            connect(triangleButton, "pressed", [this]() {
                spawnShape(triangles);
            });
        }

        if (clearButton) {
            connect(clearButton, "pressed", [this]() {
                clearShapes();
            });
        }

        spawnShape(circles);
        spawnShape(squares);
        spawnShape(triangles);
    }

    template<typename T, std::size_t N>
    void spawnShape(std::array<T, N>& collection) {
        for (auto& shape : collection) {
            if (!shape.active && shape.sprite) {
                shape.spawn();
                return;
            }
        }
    }

    void process(float delta) override {
        delta = std::min(delta, 0.05f);

        readMouse();

        int count = 0;

        for (auto* shape : shapes) {
            shape->update(delta * speed);

            if (shape->active) count++;
        }

        if (countLabel) {
            countLabel->text =
                "Shapes: " + std::to_string(count);
        }
    }

    void readMouse() {
        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            return;
        }

        auto mouse = getMousePosition();

        if (mouse.x < 0 || mouse.x > 800 ||
            mouse.y < 65 || mouse.y > 465) {
            return;
        }

        for (auto it = shapes.rbegin();
             it != shapes.rend(); ++it) {

            Shape* shape = *it;

            if (shape->active &&
                shape->contains(mouse.x, mouse.y)) {

                shape->onClick();
                return;
            }
        }
    }

    void clearShapes() {
        for (auto* shape : shapes) {
            shape->remove();
        }
    }
};

REGISTER_SCRIPT(ShapePlayground)
