#include "classes.hpp"

void ClassesLesson::act(int action) {
    if (action == 0) first.size += 10;
    else second.size += 10;
}

float ClassesLesson::value() {
    return first.size;
}
