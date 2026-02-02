#include "GameGlobals.h"


float FooFloatMoveTowards(float current, float target, float maxStep) {
    float delta = target - current;

    if (std::abs(delta) <= maxStep)
        return target;          // close enough, snap
    return current + (delta > 0 ? maxStep : -maxStep); // move maxStep towards target
}