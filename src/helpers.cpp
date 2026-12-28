#include "../headers/helpers.hpp"
#include "../headers/globals.hpp"
#include <iostream>
#include <numeric>
#include <vector>

// BUG: ints in sqlite are signed so varint should be signed as well
std::uint64_t getVarint() {
    std::uint64_t varint{0};
    for (int i = 0; i < 9; ++i) {
        std::uint8_t byte = g_db_file.get();
        if (i == 8) {
            varint = varint << 8 | byte;
            break;
        }
        char flag = byte >> 7;
        byte &= 0x7F;
        // HACK: first bit of byte is 0 so shift by 7 works
        varint = varint << 7 | byte;
        if (flag == 0)
            break;
    }
    return varint;
}

inline void printVariant(const cell_t &cell) {
    std::visit([](const auto &val) { std::cout << val; }, cell);
}

void printTable(const table_data_t &data,
                const std::vector<std::uint16_t> &idxs) {
    for (const auto &row : data) {
        for(size_t i=0; i<idxs.size(); ++i){
            printVariant(row[idxs[i]]);
            if(i != idxs.size() - 1)
                std::cout << "|";
                // std::cout << " | ";
        }
        std::cout << std::endl;
    }
}

void printTable(const table_data_t& data){
    std::vector<std::uint16_t> idxs(data[0].size());
    std::iota(idxs.begin(), idxs.end(), 0);
    printTable(data, idxs);
}
