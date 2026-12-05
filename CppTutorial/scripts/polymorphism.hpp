#pragma once

class PolymorphismLesson {
    class Shape { public: virtual int step() = 0; };
    class Circle : public Shape { public: int step() override { return 20; } };
    class Square : public Shape { public: int step() override { return 10; } };
    Circle circle;
    Square square;
    int distance = 0;
public:
    void act(int action);
    float value();
    
};
