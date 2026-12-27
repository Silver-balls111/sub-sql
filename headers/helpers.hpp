#pragma once
#include "globals.hpp"
#include <cstdint>

std::uint64_t getVarint();
void printTable(const table_data_t &data,
                const std::vector<std::uint16_t> &idxs);
void printTable(const table_data_t &data);

template <typename T> T readByte() {
    // resize and not reserve because if reserve then after read internal size()
    // of buffer will still be 0 and the for loop won't run
    std::vector<char> buffer(sizeof(T));
    g_db_file.read(buffer.data(), sizeof(T));
    T value{};
    for (std::uint8_t byte : buffer)
        value = value << 8 | byte;
    return value;
}
