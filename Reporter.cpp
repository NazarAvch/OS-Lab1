#define _CRT_SECURE_NO_WARNINGS
#include "employee.h"
#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <clocale>
#include <stdexcept>

int main(int argc, char* argv[]) {
    try {
        if (argc != 4) {
            throw std::runtime_error("Usage: Reporter.exe <binary_file> <report_file> <hourly_rate>");
        }

        const std::string binFile = argv[1];
        const std::string reportFile = argv[2];
        const double rate = std::stod(argv[3]);

        std::ifstream in(binFile, std::ios::binary);
        if (!in) {
            throw std::runtime_error("Cannot open binary file: " + binFile);
        }

        std::vector<Employee> employees;
        Employee e;
        while (in.read(reinterpret_cast<char*>(&e), sizeof(e))) {
            employees.push_back(e);
        }
        if (!in.eof()) {
            throw std::runtime_error("Read error in " + binFile);
        }
        in.close();

        std::sort(employees.begin(), employees.end(),
            [](const Employee& a, const Employee& b) { return a.id < b.id; });

        std::ofstream out(reportFile);
        if (!out) {
            throw std::runtime_error("Cannot create report file: " + reportFile);
        }

        out << "Report for file \"" << binFile << "\"\n";
        out << "ID, Name, Hours, Salary\n";
        for (const auto& emp : employees) {
            out << emp.id << ", " << emp.name << ", "
                << std::fixed << std::setprecision(2) << emp.hours << ", "
                << emp.hours * rate << "\n";
        }
        out.close();

        std::cout << "Report '" << reportFile << "' created.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}