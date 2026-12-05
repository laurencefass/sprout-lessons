#include "operators.hpp"

void OperatorsLesson::act(int action) {
    if (action == 0) result += 10;
    else result -= 10;
}

float OperatorsLesson::value() {
    return result;
}
