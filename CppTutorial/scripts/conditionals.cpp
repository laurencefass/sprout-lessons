#include "conditionals.hpp"

void ConditionalsLesson::act(int action) {
    if (action == 0) green = !green;
    else if (green) distance += 20;
}

float ConditionalsLesson::value() {
    return distance;
}
