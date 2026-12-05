#include "inheritance.hpp"

void InheritanceLesson::act(int action) {
    if (action == 0) car.position += 20;
    else bus.position += 10;
}

float InheritanceLesson::value() {
    return car.position;
}
