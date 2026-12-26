#pragma once

#include <string>
#include <vector>

struct SelectStmt {
    std::vector<std::string> columns;
    std::string table_name;
};
