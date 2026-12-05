#pragma once

class TypesLesson {
    int count = 3;
    float speed = 1.5f;
    bool moving = true;
public:
    void act(int action);
    float value();
    bool isMoving() { return moving; }
};
