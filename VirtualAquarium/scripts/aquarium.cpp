#include "script.hpp"
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>

using namespace s2d;

struct Position {
    float x = 0;
    float y = 0;

    float distanceTo(Position other) const {
        float dx = other.x - x;
        float dy = other.y - y;

        return std::sqrt(dx * dx + dy * dy);
    }
};

class Food {
public:
    Position position;
    Panel* node = nullptr;
    bool active = false;

    void drop(float x, float y) {
        position = {x, y};
        active = true;
        render();
    }

    void eat() {
        active = false;
        render();
    }

    void update(float delta) {
        if (!active) return;



        render();
    }

    void render() {
        if (!node) return;

        node->position.x = active ? position.x : -100;
        node->position.y = active ? position.y : -100;
    }
};

class Fish {
private:
    int foodEaten = 0;

public:
    int id = 0;
    bool active = false;
    bool facingRight = true;

    float speed = 60;

    Position position;
    Position destination;

    Node2D* rightSprite = nullptr;
    Node2D* leftSprite = nullptr;
    Label* label = nullptr;

    void spawn() {
        active = true;
        foodEaten = 0;

        position = {
            static_cast<float>(GetRandomValue(50, 750)),
            static_cast<float>(GetRandomValue(100, 420))
        };

        speed = GetRandomValue(45, 85);

        chooseDestination();
        render();
    }

    void chooseDestination() {
        destination = {
            static_cast<float>(GetRandomValue(40, 760)),
            static_cast<float>(GetRandomValue(95, 430))
        };
    }

    int getFoodEaten() const {
        return foodEaten;
    }

    void eat() {
        foodEaten++;
        chooseDestination();
    }

    void swim(
        Position target,
        float delta,
        float multiplier = 1.0f
    ) {
        float dx = target.x - position.x;
        float dy = target.y - position.y;

        float distance = position.distanceTo(target);

        if (distance < 1.0f) return;

        float movement = std::min(
            distance,
            speed * multiplier * delta
        );

        position.x += dx / distance * movement;
        position.y += dy / distance * movement;

        if (std::abs(dx) > 1.0f) {
            facingRight = dx > 0;
        }
    }

    void update(
        float delta,
        Food* food,
        float chaseMultiplier
    ) {
        if (!active) return;

        if (food && food->active) {
            swim(
                food->position,
                delta,
                chaseMultiplier
            );
        } else {
            if (position.distanceTo(destination) < 5) {
                chooseDestination();
            }

            swim(destination, delta);
        }

        render();
    }

    void place(Node2D* node, bool visible) {
        if (!node) return;

        node->position.x =
            visible ? position.x - 31 : -100;

        node->position.y =
            visible ? position.y - 19 : -100;
    }

    void render() {
        place(rightSprite, active && facingRight);
        place(leftSprite, active && !facingRight);

        if (!label) return;

        label->position.x =
            active ? position.x - 30 : -100;

        label->position.y =
            active ? position.y + 23 : -100;

        label->text =
            "Fish " + std::to_string(id) +
            " | Food: " + std::to_string(foodEaten);
    }
};

class Aquarium : public Script {
public:
    EXPORT(float, swimSpeed, 1.0f);
    EXPORT(float, chaseSpeed, 2.5f);
    EXPORT(float, volume, 0.3f);
    EXPORT(int, initialFish, 3);

    std::array<Fish, 20> fish{};
    std::array<Food, 12> food{};
    std::array<Panel*, 25> bubbles{};

    Button* spawnButton = nullptr;
    Label* fishCountLabel = nullptr;
    Label* foodCountLabel = nullptr;

    int fishCount = 0;
    int totalEaten = 0;

    ::Sound spawnSound{};
    ::Sound dropSound{};
    ::Sound eatSound{};

    bool audioReady = false;
    bool ownsAudioDevice = false;

    ~Aquarium() override {
        if (audioReady) {
            UnloadSound(spawnSound);
            UnloadSound(dropSound);
            UnloadSound(eatSound);
        }

        if (ownsAudioDevice) {
            CloseAudioDevice();
        }
    }

    void ready() override {
        spawnButton = findNode<Button>("SpawnFish");
        fishCountLabel = findNode<Label>("FishCount");
        foodCountLabel = findNode<Label>("FoodCount");

        for (int i = 0; i < 20; i++) {
            auto& f = fish[i];

            f.id = i + 1;

            std::string name =
                "Fish" + std::to_string(i);

            f.rightSprite = findNode<Node2D>(
                name + "Right"
            );

            f.leftSprite = findNode<Node2D>(
                name + "Left"
            );

            f.label = findNode<Label>(
                name + "Label"
            );
        }

        for (int i = 0; i < 12; i++) {
            food[i].node = findNode<Panel>(
                "Food" + std::to_string(i)
            );
        }

        for (int i = 0; i < 25; i++) {
            bubbles[i] = findNode<Panel>(
                "Bubble" + std::to_string(i)
            );
        }

        if (spawnButton) {
            connect(spawnButton, "pressed", [this]() {
                spawnFish();
            });
        }

        initialiseAudio();

        for (int i = 0; i < initialFish; i++) {
            spawnFish(false);
        }

        updateHUD();
    }

    void process(float delta) override {
        delta = std::min(delta, 0.05f);

        readMouse();
        updateBubbles(delta);

        for (auto& item : food) {
            item.update(delta);
        }

        for (auto& f : fish) {
            if (!f.active) continue;

            Food* target = findNearestFood(f);

            f.update(
                delta * swimSpeed,
                target,
                chaseSpeed
            );
        }

        checkFeeding();
    }

    void spawnFish(bool sound = true) {
        for (auto& f : fish) {
            if (f.active) continue;

            f.spawn();
            fishCount++;

            if (sound) play(spawnSound);

            updateHUD();
            return;
        }
    }

    void readMouse() {
        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            return;
        }

        auto mouse = getMousePosition();

        if (mouse.x < 0 || mouse.x > 800 || mouse.y < 65 || mouse.y > 460) {
            return;
        }

        dropFood(mouse.x, mouse.y);
    }

    void dropFood(float x, float y) {
        for (auto& item : food) {
            if (item.active) continue;

            item.drop(x, y);
            play(dropSound);

            return;
        }
    }

    Food* findNearestFood(const Fish& f) {
        Food* nearest = nullptr;
        float nearestDistance = 10000;

        for (auto& item : food) {
            if (!item.active) continue;

            float distance =
                f.position.distanceTo(item.position);

            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = &item;
            }
        }

        return nearest;
    }

    void checkFeeding() {
        for (auto& item : food) {
            if (!item.active) continue;

            Fish* winner = nullptr;
            float nearestDistance = 16.0f;

            for (auto& f : fish) {
                if (!f.active) continue;

                float distance =
                    f.position.distanceTo(item.position);

                if (distance < nearestDistance) {
                    nearestDistance = distance;
                    winner = &f;
                }
            }

            if (!winner) continue;

            winner->eat();
            item.eat();

            totalEaten++;

            play(eatSound);
            updateHUD();
        }
    }

    void updateBubbles(float delta) {
        for (int i = 0; i < 25; i++) {
            auto* bubble = bubbles[i];

            if (!bubble) continue;

            bubble->position.y -=
                (15 + i % 5 * 8) * delta;

            if (bubble->position.y < 65) {
                bubble->position.y = 455;

                bubble->position.x =
                    GetRandomValue(10, 780);
            }
        }
    }

    void updateHUD() {
        if (fishCountLabel) {
            fishCountLabel->text =
                "Fish: " + std::to_string(fishCount);
        }

        if (foodCountLabel) {
            foodCountLabel->text =
                "Food eaten: " +
                std::to_string(totalEaten);
        }
    }

    void initialiseAudio() {
        if (!IsAudioDeviceReady()) {
            InitAudioDevice();
            ownsAudioDevice = IsAudioDeviceReady();
        }

        if (!IsAudioDeviceReady()) return;

        spawnSound = createSound(300, 1200, 0.22f);
        dropSound = createSound(600, 180, 0.12f);
        eatSound = createSound(250, 900, 0.15f);

        audioReady = true;
    }

    void play(::Sound sound) {
        if (!audioReady) return;

        SetSoundVolume(
            sound,
            std::clamp(volume, 0.0f, 1.0f)
        );

        PlaySound(sound);
    }

    ::Sound createSound(
        float startFrequency,
        float endFrequency,
        float duration
    ) {
        constexpr unsigned int sampleRate = 44100;
        constexpr float pi = 3.14159265f;

        unsigned int count =
            static_cast<unsigned int>(
                sampleRate * duration
            );

        std::vector<short> samples(count);

        float phase = 0;

        for (unsigned int i = 0; i < count; i++) {
            float t = static_cast<float>(i) / count;

            float frequency =
                startFrequency +
                (endFrequency - startFrequency) * t;

            phase += 2.0f * pi * frequency / sampleRate;

            float envelope = std::sin(pi * t);

            samples[i] = static_cast<short>(
                std::sin(phase) * envelope * 22000
            );
        }

        ::Wave wave{};

        wave.frameCount = count;
        wave.sampleRate = sampleRate;
        wave.sampleSize = 16;
        wave.channels = 1;
        wave.data = samples.data();

        return LoadSoundFromWave(wave);
    }
};

REGISTER_SCRIPT(Aquarium)
