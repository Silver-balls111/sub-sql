#include "../headers/helpers.hpp"
#include "../headers/globals.hpp"
#include <vector>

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
