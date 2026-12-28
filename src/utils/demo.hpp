#pragma once

#include <cstdint>
#include <string_view>
#include <SDL3/SDL.h>

class Demo {
public:
    virtual bool init() = 0;
    virtual void run() = 0;
    virtual void cleanup() = 0;
    virtual void handle_input() = 0;
};