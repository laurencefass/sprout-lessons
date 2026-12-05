#include "composition.hpp"

void CompositionLesson::act(int action) {
    if (action == 0) car.wheel.turns++;
    else car.wheel.turns = 0;
}

float CompositionLesson::value() {
    return car.wheel.turns;
}
