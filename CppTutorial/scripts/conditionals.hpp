#pragma once

class ConditionalsLesson {
    bool green = false;
    int distance = 0;
public:
    void act(int action);
    float value();
    bool isGreen() { return green; }
};
