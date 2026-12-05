#pragma once

class ArraysLesson {
    int heights[3] = {30, 60, 90};
    int index = 0;
public:
    void act(int action);
    float value();
    int item(int i) { return heights[i]; }
    int selected() { return index; }
};
