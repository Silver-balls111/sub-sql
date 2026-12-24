#pragma once

#include <iostream>

struct Error {
    inline static bool had_error{false};
    static void printError(int pos, std::string msg) {
        had_error = true;
        std::cerr << "Error: " << msg << " at position: " << pos << std::endl;
    }
};
