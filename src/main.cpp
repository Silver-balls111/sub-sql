#include <fstream>
#include <iostream>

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

  if (command == ".dbinfo") {
    std::ifstream database_file(database_file_path, std::ios::binary);
    if (!database_file) {
      std::cerr << "Failed to open the database file" << std::endl;
      return 1;
    }

    database_file.seekg(16);

    char buffer[2];
    database_file.read(buffer, 2);

    unsigned short page_size = (static_cast<unsigned char>(buffer[1]) |
                                (static_cast<unsigned char>(buffer[0]) << 8));

    if (page_size == 0x0001) // for sqlite >= v3.7.1
      std::cout << "database page size: " << 65536 << std::endl;
    else
      std::cout << "database page size: " << page_size << std::endl;

    database_file.seekg(100);
    // NOTE: for now assuming schema_table always fits in one page, else would
    // have to travese interior table
    database_file.seekg(3, std::ios::cur);
    database_file.read(buffer, 2);

    unsigned short cell_count = (static_cast<unsigned char>(buffer[1]) |
                                 (static_cast<unsigned char>(buffer[0]) << 8));
    std::cout << "number of tables: " << cell_count << std::endl;
  }

  return 0;
}
