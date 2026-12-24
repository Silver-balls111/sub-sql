#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <variant>
#include <vector>

std::ifstream db_file;
enum class SerialType : std::uint8_t { ZERO, BIGINT, FLOAT, INT, STRING, BLOB };

namespace MetaData {
std::uint16_t page_size;
std::uint16_t cell_count;
} // namespace MetaData

template <typename T> T readByte() {
    // resize and not reserve because if reserve then after read internal size()
    // of buffer will still be 0 and the for loop won't run
    std::vector<char> buffer(sizeof(T));
    db_file.read(buffer.data(), sizeof(T));
    T value{};
    for (std::uint8_t byte : buffer)
        value = value << 8 | byte;
    return value;
}

void initMetaData() {
    db_file.seekg(16);
    MetaData::page_size = readByte<std::uint16_t>();
    // HACK: for current implementation only, else parse the schema_table
    db_file.seekg(103);
    MetaData::cell_count = readByte<std::uint16_t>();
}

// BUG: ints in sqlite are signed so varint should be signed as well
std::uint64_t getVarint() {
    std::uint64_t varint{0};
    for (int i = 0; i < 9; ++i) {
        std::uint8_t byte = db_file.get();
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

auto readTableLeaf(const auto page_start, bool first_page) {
    db_file.seekg(page_start + 3);
    std::uint16_t cell_count = readByte<std::uint16_t>();
    std::vector<std::vector<std::variant<int, std::uint64_t, std::string>>>
        rows;
    rows.resize(cell_count);
    for (int i = 0; i < cell_count; ++i) {
        db_file.seekg((page_start + 8) + (2 * i));
        std::uint16_t offset = readByte<std::uint16_t>();
        first_page ? db_file.seekg(offset) : db_file.seekg(page_start + offset);
        std::uint64_t payload_size{getVarint()};
        std::uint64_t row_id{getVarint()};
        std::uint64_t payload_header_size{getVarint()};

        auto column_start = db_file.tellg();
        std::vector<std::pair<SerialType, std::uint32_t>> column_type;
        for (auto j{column_start};
             j < column_start +
                     static_cast<std::streamoff>(payload_header_size - 1);) {
            auto byte{getVarint()};
            j = db_file.tellg();
            // clang-format off
            switch(byte){
                case 0: column_type.push_back(std::make_pair(SerialType::ZERO, 0));     break;
                case 1: column_type.push_back(std::make_pair(SerialType::BIGINT, 1));   break;
                case 2: column_type.push_back(std::make_pair(SerialType::BIGINT, 2));   break;
                case 3: column_type.push_back(std::make_pair(SerialType::BIGINT, 3));   break;
                case 4: column_type.push_back(std::make_pair(SerialType::BIGINT, 4));   break;
                case 5: column_type.push_back(std::make_pair(SerialType::BIGINT, 6));   break;
                case 6: column_type.push_back(std::make_pair(SerialType::BIGINT, 8));   break;
                case 7: column_type.push_back(std::make_pair(SerialType::FLOAT, 8));    break;
                case 8: column_type.push_back(std::make_pair(SerialType::INT, 0));      break;
                case 9: column_type.push_back(std::make_pair(SerialType::INT, 1));      break;
                // case 10 and 11 not implemented
                default: {
                    if (byte >= 12 && byte % 2 == 0)
                        column_type.push_back(std::make_pair(SerialType::BLOB, (byte - 12) / 2));
                    else if (byte >= 13 && byte % 2 != 0)
                        column_type.push_back(std::make_pair(SerialType::STRING, (byte - 13) / 2));
                }
            }
            // clang-format on
        }

        for (const auto &[type, size] : column_type) {
            // clang-format off
            switch(type){
                case SerialType::ZERO: rows[i].push_back("NULL"); break;
                // if dosen't work then, enum for each int type and readByte()
                case SerialType::BIGINT: rows[i].push_back(getVarint()); break;
                // TODO: read from wiki and implement
                case SerialType::FLOAT: break;
                case SerialType::INT: rows[i].push_back(size);
                case SerialType::STRING: {
                    std::string x;
                    x.resize(size);
                    db_file.read(x.data(), size);
                    rows[i].push_back(x);
                }
                case SerialType::BLOB: break;
            }
            // clang-format on
        }
    }
    return rows;
}

// all ints in sqlite is signed but root page is set internally so it wont ever
// be -ve in a correct db, and max page count fits in u32
auto readTable(const std::uint32_t root_page) {
    // FIX: find exact max size of page_start
    auto page_start = MetaData::page_size * (root_page - 1);
    bool first_page{false};
    if (root_page == 1) {
        page_start = 100;
        first_page = true;
    }
    db_file.seekg(page_start);
    std::uint8_t btree_page_type = db_file.get();
    switch (btree_page_type) {
    case 0x0d:
        return readTableLeaf(page_start, first_page);
    }
}

std::uint16_t numOfRows(const std::uint32_t root_page) {
    auto page_start = MetaData::page_size * (root_page - 1);
    if (root_page == 1)
        page_start = 100;
    db_file.seekg(page_start + 3);
    return readByte<std::uint16_t>();
}

int main(int argc, char *argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::cerr << "" << std::endl;

    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    std::string database_file_path = argv[1];
    std::string command = argv[2];

    db_file.open(database_file_path, std::ios::binary);
    if (!db_file) {
        std::cerr << "Failed to open the database file" << std::endl;
        return 1;
    }

    // NOTE: Later make it a class maybe;
    auto schema_table = readTable(1);

    initMetaData();

    if (command == ".dbinfo") {
        if (MetaData::page_size == 0x0001) // for sqlite >= v3.7.1
            std::cout << "database page size: " << 65536 << std::endl;
        else
            std::cout << "database page size: " << MetaData::page_size
                      << std::endl;

        std::cout << "number of tables: " << MetaData::cell_count << std::endl;
    } else if (command == ".tables") {
        std::vector<std::string> table_names;
        for (const auto &row : schema_table) {
            table_names.push_back(std::get<std::string>(row[2]));
        }
        std::sort(table_names.begin(), table_names.end());
        for (const auto &table : table_names) {
            if (table == "sqlite_sequence")
                continue;
            std::cout << table << '\t';
        }
        std::cout << std::endl;
    } else {
        std::string table_name =
            command.substr(command.rfind(' ') + 1, command.size() - 1);
        int root_page{0};
        bool exists{false};
        for (const auto &row : schema_table) {
            if (std::get<std::string>(row[2]) == table_name) {
                root_page = std::get<std::uint64_t>(row[3]);
                exists = true;
                break;
            }
        }
        if (exists) {
            std::cout << numOfRows(root_page) << std::endl;
        } else {
            std::cout << "Table " << table_name << " dosen't exist."
                      << std::endl;
        }
    }
    return 0;
}
