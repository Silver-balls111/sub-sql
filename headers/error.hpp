#pragma once

#include <iostream>

struct Error {
    inline static bool had_error{false};
    // can't find a way to make it take both && and & without overloading
    static void error(std::string msg){
        had_error = true;
        std::cerr << "Error: " << msg << std::endl;
    }
    static void lexError(int pos, std::string msg) {
        had_error = true;
        std::cerr << "Error: " << msg << " at position: " << pos << std::endl;
    }

    static void parserError(std::string msg){
        had_error = true;
        std::cerr << "ParserError: " << msg << std::endl;
    }
};
