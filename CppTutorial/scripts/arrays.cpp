#include "arrays.hpp"

void ArraysLesson::act(int action) {
    if (action == 0) index = (index + 1) % 3;
    else heights[index] += 10;
}

float ArraysLesson::value() {
    return heights[index];
}
