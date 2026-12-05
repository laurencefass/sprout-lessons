#include "events.hpp"

void EventsLesson::act(int action) {
    if (action == 0) count++;
    else count = 0;
}

float EventsLesson::value() {
    return count;
}
