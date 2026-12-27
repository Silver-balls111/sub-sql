#include "../headers/globals.hpp"
#include "../headers/SELECT.hpp"
#include "../headers/error.hpp"
#include "../headers/helpers.hpp"
#include "../headers/lexer.hpp"
#include "../headers/parser.hpp"
#include "../headers/tables.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>

void initMetaData() {
    g_db_file.seekg(16);
    MetaData::page_size = readByte<std::uint16_t>();
    // HACK: for current implementation only, else parse the schema_table
    g_db_file.seekg(103);
    MetaData::cell_count = readByte<std::uint16_t>();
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

    g_db_file.open(database_file_path, std::ios::binary);
    if (!g_db_file) {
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
        auto tokens = lex(command);
        if (Error::had_error)
            return 1;
        auto stmt = parse(tokens);
        if (Error::had_error)
            return 1;
        // NOTE: using idx is easier but error prone so maybe change later
        switch (stmt.index()) {
        case 0:
            execSelect(std::get<SelectStmt>(stmt), schema_table);
            break;
        }
    }
    // else {
    // std::string table_name =
    //     command.substr(command.rfind(' ') + 1, command.size() - 1);
    // int root_page{0};
    // bool exists{false};
    // for (const auto &row : schema_table) {
    //     if (std::get<std::string>(row[2]) == table_name) {
    //         root_page = std::get<std::uint64_t>(row[3]);
    //         exists = true;
    //         break;
    //     }
    // }
    // if (exists) {
    //     std::cout << numOfRows(root_page) << std::endl;
    // } else {
    //     std::cout << "Table " << table_name << " dosen't exist."
    //               << std::endl;
    // }
    // }
    return 0;
}
