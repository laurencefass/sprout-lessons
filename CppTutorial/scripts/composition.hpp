#pragma once

class CompositionLesson {
    class Wheel { public: int turns = 0; };
    class Car { public: Wheel wheel; };
    Car car;
public:
    void act(int action);
    float value();
    
};
