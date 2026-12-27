#include "../headers/tables.hpp"
#include "../headers/globals.hpp"
#include "../headers/helpers.hpp"

std::uint16_t numOfRows(const std::uint32_t root_page) {
    auto page_start = MetaData::page_size * (root_page - 1);
    if (root_page == 1)
        page_start = 100;
    g_db_file.seekg(page_start + 3);
    return readByte<std::uint16_t>();
}

//TODO: all ints in sqlite is signed but root page is set internally so it wont ever
// be -ve in a correct db, and max page count fits in u32
auto readTable(const std::uint32_t root_page)
    -> std::vector<std::vector<std::variant<int, std::uint64_t, std::string>>> {
    // FIX: should be signed as well
    std::uint32_t page_start = MetaData::page_size * (root_page - 1);
    bool first_page{false};
    if (root_page == 1) {
        page_start = 100;
        first_page = true;
    }
    g_db_file.seekg(page_start);
    std::uint8_t btree_page_type = g_db_file.get();
    switch (btree_page_type) {
    case 0x0d:
        return std::move(readTableLeaf(page_start, first_page));
    }
}

auto readTableLeaf(const auto page_start, bool first_page) {
    g_db_file.seekg(page_start + 3);
    std::uint16_t cell_count = readByte<std::uint16_t>();
    std::vector<std::vector<std::variant<int, std::uint64_t, std::string>>>
        rows;
    rows.resize(cell_count);
    for (int i = 0; i < cell_count; ++i) {
        g_db_file.seekg((page_start + 8) + (2 * i));
        std::uint16_t offset = readByte<std::uint16_t>();
        first_page ? g_db_file.seekg(offset)
                   : g_db_file.seekg(page_start + offset);
        std::uint64_t payload_size{getVarint()};
        std::uint64_t row_id{getVarint()};
        std::uint64_t payload_header_size{getVarint()};

        auto column_start = g_db_file.tellg();
        std::vector<std::pair<SerialType, std::uint32_t>> column_type;
        for (auto j{column_start};
             j < column_start +
                     static_cast<std::streamoff>(payload_header_size - 1);) {
            auto byte{getVarint()};
            j = g_db_file.tellg();
            // clang-format off
            switch(byte){
                case 0: column_type.push_back(std::make_pair(SerialType::ZERO, 0));     break;
                case 1: column_type.push_back(std::make_pair(SerialType::INTEGER, 1));   break;
                case 2: column_type.push_back(std::make_pair(SerialType::INTEGER, 2));   break;
                case 3: column_type.push_back(std::make_pair(SerialType::INTEGER, 3));   break;
                case 4: column_type.push_back(std::make_pair(SerialType::INTEGER, 4));   break;
                case 5: column_type.push_back(std::make_pair(SerialType::INTEGER, 6));   break;
                case 6: column_type.push_back(std::make_pair(SerialType::INTEGER, 8));   break;
                case 7: column_type.push_back(std::make_pair(SerialType::REAL, 8));    break;
                case 8: column_type.push_back(std::make_pair(SerialType::INT, 0));      break;
                case 9: column_type.push_back(std::make_pair(SerialType::INT, 1));      break;
                // case 10 and 11 not implemented
                default: {
                    if (byte >= 12 && byte % 2 == 0)
                        column_type.push_back(std::make_pair(SerialType::BLOB, (byte - 12) / 2));
                    else if (byte >= 13 && byte % 2 != 0)
                        column_type.push_back(std::make_pair(SerialType::TEXT, (byte - 13) / 2));
                }
            }
            // clang-format on
        }

        for (const auto &[type, size] : column_type) {
            // clang-format off
            switch(type){
                case SerialType::ZERO: rows[i].push_back("NULL"); break;
                // if dosen't work then, enum for each int type and readByte()
                case SerialType::INTEGER: rows[i].push_back(getVarint()); break;
                // TODO: read from wiki and implement
                case SerialType::REAL: break;
                case SerialType::INT: rows[i].push_back(size);
                case SerialType::TEXT: {
                    std::string x;
                    x.resize(size);
                    g_db_file.read(x.data(), size);
                    rows[i].push_back(x);
                }
                case SerialType::BLOB: break;
            }
            // clang-format on
        }
    }
    return std::move(rows);
}
