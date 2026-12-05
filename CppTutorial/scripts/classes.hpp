#pragma once

class ClassesLesson {
    class Ball { public: int size = 30; };
    Ball first, second;
public:
    void act(int action);
    float value();
    int secondValue() { return second.size; }
};
