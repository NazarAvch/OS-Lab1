#define _CRT_SECURE_NO_WARNINGS
#include "employee.h"
#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
#include <stdexcept>

int main(int argc, char* argv[]) {
    try {
        if (argc != 3) {
            throw std::runtime_error("Usage: Creator.exe <filename> <number_of_records>");
        }

        const std::string filename = argv[1];
        const int recordCount = std::stoi(argv[2]);
        if (recordCount <= 0) {
            throw std::runtime_error("Invalid number of records");
        }

        std::ofstream out(filename, std::ios::binary);
        if (!out) {
            throw std::runtime_error("Cannot create file: " + filename);
        }

        std::cout << "Enter " << recordCount << " employee records (ID, name, hours):\n";
        for (int i = 0; i < recordCount; ++i) {
            Employee e;
            std::cout << "Record " << (i + 1) << ": ";
            if (!(std::cin >> e.id >> e.name >> e.hours)) {
                throw std::runtime_error("Invalid input format");
            }
            e.name[9] = '\0';
            out.write(reinterpret_cast<const char*>(&e), sizeof(e));
            if (!out) {
                throw std::runtime_error("Write error");
            }
        }

        out.close();
        std::cout << "File '" << filename << "' created successfully.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}