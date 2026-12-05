#include "variables.hpp"

void VariablesLesson::act(int action) {
    size = action == 0 ? size + 10 : 30;
}

float VariablesLesson::value() {
    return size;
}
