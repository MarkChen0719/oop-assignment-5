#pragma once

#include "InputState.h"

class RaylibInput {
public:
    InputState poll() const;
};
