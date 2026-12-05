#include "polymorphism.hpp"

void PolymorphismLesson::act(int action) {
    Shape* shape = action == 0 ? static_cast<Shape*>(&circle) : static_cast<Shape*>(&square);
    distance += shape->step();
}

float PolymorphismLesson::value() {
    return distance;
}
