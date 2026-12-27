#pragma once
#include "ast.hpp"
#include <fstream>
#include <variant>
#include <vector>

extern std::ifstream g_db_file;

using cell_t = std::variant<int, std::uint64_t, std::string>;
using table_data_t = std::vector<std::vector<cell_t>>;
using parser_result_t = std::variant<SelectStmt, CreateStmt, bool>;

enum class SerialType : std::uint8_t { ZERO, INTEGER, REAL, INT, TEXT, BLOB };

namespace MetaData {
extern std::uint16_t page_size;
extern std::uint16_t cell_count;
} // namespace MetaData
