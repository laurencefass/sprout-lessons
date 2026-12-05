#pragma once

class InheritanceLesson {
    class Vehicle { public: int position = 0; };
    class Car : public Vehicle {};
    class Bus : public Vehicle {};
    Car car;
    Bus bus;
public:
    void act(int action);
    float value();
    int busValue() { return bus.position; }
};
