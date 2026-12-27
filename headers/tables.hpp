#pragma once
#include "globals.hpp"
#include <cstdint>

std::uint16_t numOfRows(const std::uint32_t root_page);

//TODO: return type is temporary for now, it needs to be changed later
table_data_t readTable(const std::uint32_t root_page);
table_data_t readTableLeaf(const std::uint32_t page_start, bool first_page);
