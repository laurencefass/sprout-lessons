#include "encapsulation.hpp"

void EncapsulationLesson::act(int action) {
    if (action == 0) battery.use();
    else battery.recharge();
}

float EncapsulationLesson::value() {
    return battery.getCharge();
}
