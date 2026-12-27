#pragma once
#include <cstdint>
#include <string>
#include <variant>
#include <vector>

std::uint16_t numOfRows(const std::uint32_t root_page);

//TODO: return type is temporary for now, it needs to be changed later
auto readTable(const std::uint32_t root_page)
    -> std::vector<std::vector<std::variant<int, std::uint64_t, std::string>>>;
auto readTableLeaf(const auto page_start, bool first_page)
    -> std::vector<std::vector<std::variant<int, std::uint64_t, std::string>>>;
