#include "functions.hpp"

void FunctionsLesson::act(int action) {
    if (action == 0) input++;
    else input = 2;
}

float FunctionsLesson::value() {
    return doubleValue(input);
}
