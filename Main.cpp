#define _CRT_SECURE_NO_WARNINGS
#include "employee.h"
#include <limits>
#include <windows.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <memory>
#include <clocale>
#include <stdexcept>

namespace {
    constexpr DWORD WAIT_TIMEOUT_MS = INFINITE;

    std::string GetExeDirectory() {
        char buf[MAX_PATH];
        DWORD len = GetModuleFileNameA(nullptr, buf, MAX_PATH);
        if (len == 0) throw std::runtime_error("GetModuleFileName failed");
        std::string path(buf, len);
        size_t pos = path.find_last_of("\\/");
        return (pos == std::string::npos) ? std::string(".") : path.substr(0, pos);
    }

    class Process {
        HANDLE hProcess;
        HANDLE hThread;
    public:
        Process(const std::string& cmdLine) : hProcess(nullptr), hThread(nullptr) {
            STARTUPINFOA si = { sizeof(si) };
            PROCESS_INFORMATION pi = {};
            std::vector<char> cmd(cmdLine.begin(), cmdLine.end());
            cmd.push_back('\0');
            if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE,
                                0, nullptr, nullptr, &si, &pi)) {
                throw std::runtime_error("Failed to start process: " + cmdLine +
                                         ". Error: " + std::to_string(GetLastError()));
            }
            hProcess = pi.hProcess;
            hThread = pi.hThread;
        }
        ~Process() {
            if (hThread) CloseHandle(hThread);
            if (hProcess) CloseHandle(hProcess);
        }
        void Wait() {
            if (WaitForSingleObject(hProcess, WAIT_TIMEOUT_MS) != WAIT_OBJECT_0) {
                throw std::runtime_error("WaitForSingleObject failed");
            }
        }
    };

    void DisplayBinaryFile(const std::string& filename) {
        std::ifstream in(filename, std::ios::binary);
        if (!in) throw std::runtime_error("Cannot open binary file: " + filename);
        std::cout << "\nContents of '" << filename << "':\n";
        Employee e;
        while (in.read(reinterpret_cast<char*>(&e), sizeof(e))) {
            std::cout << e.id << " " << e.name << " "
                      << std::fixed << std::setprecision(2) << e.hours << "\n";
        }
    }

    void DisplayTextFile(const std::string& filename) {
        std::ifstream in(filename);
        if (!in) throw std::runtime_error("Cannot open text file: " + filename);
        std::cout << "\nReport '" << filename << "':\n";
        std::string line;
        while (std::getline(in, line)) {
            std::cout << line << "\n";
        }
    }
}

int main() {
    try {
        std::string basePath = GetExeDirectory();
        std::string creatorExe = basePath + "\\Creator.exe";
        std::string reporterExe = basePath + "\\Reporter.exe";

        std::string binaryFile;
        int recordCount;
        std::cout << "Enter binary file name: ";
        std::cin >> binaryFile;
        std::cout << "Enter number of records: ";
        std::cin >> recordCount;

        std::ostringstream cmd;
        cmd << "\"" << creatorExe << "\" " << binaryFile << " " << recordCount;
        std::cout << "\nLaunching Creator: " << cmd.str() << std::endl;
        Process creator(cmd.str());
        creator.Wait();

        DisplayBinaryFile(binaryFile);

        std::string reportFile;
        double rate;
        std::cout << "\nEnter report file name: ";
        std::cin >> reportFile;
        std::cout << "Enter hourly rate: ";
        std::cin >> rate;

        std::ostringstream cmd2;
        cmd2 << "\"" << reporterExe << "\" " << binaryFile << " " << reportFile << " " << rate;
        std::cout << "\nLaunching Reporter: " << cmd2.str() << std::endl;
        Process reporter(cmd2.str());
        reporter.Wait();

        DisplayTextFile(reportFile);

        std::cout << "\nJob completed.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
    return 0;
}