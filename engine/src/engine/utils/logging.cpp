#include "logging.hpp"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace engine {

std::string getCurrentDateTime(std::string s) {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    if (s == "now") {
        oss << std::put_time(&tm, "%Y-%m-%d %X");
    } else if (s == "date") {
        oss << std::put_time(&tm, "%Y_%m_%d");
    }
    return oss.str();
};
void log(std::string logMsg) {
#ifdef _DEBUG
    static std::string filePath = "log_" + getCurrentDateTime("date") + ".txt";
    std::string now = getCurrentDateTime("now");
    std::ofstream ofs(filePath.c_str(),
                      std::ios_base::out | std::ios_base::app);
    std::string str = now + '\t' + logMsg;
    std::cout << str << std::endl;

    ofs << str << '\n';
    ofs.close();
#endif  //  _DEBUG
}

}  // namespace engine
