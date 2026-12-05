#include "types.hpp"

void TypesLesson::act(int action) {
    if (action == 0) moving = !moving;
    else speed += 0.5f;
}

float TypesLesson::value() {
    return moving ? speed * 20 : 0;
}
