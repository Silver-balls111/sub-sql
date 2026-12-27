#include "../headers/globals.hpp"
#include <fstream>

std::ifstream g_db_file{};

namespace MetaData {
std::uint16_t page_size{};
std::uint16_t cell_count{};
} // namespace MetaData
