#pragma once
#include <linux/limits.h>
#include <unistd.h>

#include <ctime>
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#define DEBUG
namespace utils {
inline std::string getCurrentDateTime() {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %X");
    return oss.str();
};

inline std::string getCurrentDate() {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y_%m_%d");
    return oss.str();
};
inline void log(const std::string &logMsg) {
    static std::string filePath = "log_" + getCurrentDate() + ".txt";
    const std::string now = getCurrentDateTime();
    std::ofstream ofs(filePath.c_str(),
                      std::ios_base::out | std::ios_base::app);
    std::string str = std::format("{}|{}", now, logMsg);

    std::cout << str << std::endl;

    ofs << str << '\n';
    ofs.close();
}
inline std::string getResource(const std::string &p) {
    char result[PATH_MAX];
    ssize_t count = readlink("/proc/self/exe", result, PATH_MAX);
    auto exe = std::string(result, (count > 0) ? count : 0);
    size_t pos = exe.find_last_of("/");
    std::string directory = exe.substr(0, pos);
    return "./res/" + p;
}
}  // namespace utils
