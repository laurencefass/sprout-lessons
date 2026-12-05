#include "loops.hpp"

void LoopsLesson::act(int action) {
    if (action == 0 && count < 12) count++;
    if (action == 1 && count > 0) count--;
}

float LoopsLesson::value() {
    int total = 0;
    for (int i = 0; i < count; i++) total++;
    return total;
}
