#pragma once
#include <fstream>

extern std::ifstream g_db_file;

enum class SerialType : std::uint8_t { ZERO, BIGINT, FLOAT, INT, STRING, BLOB };

namespace MetaData {
extern std::uint16_t page_size;
extern std::uint16_t cell_count;
} // namespace MetaData
