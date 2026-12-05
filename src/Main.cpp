#include "game/core/Application.hpp"

#include <filesystem>
#include <system_error>

namespace {

// res/ and settings.json are next to the executable
std::filesystem::path executableDir(const char *argv0) {
    std::error_code error;
    const auto path = std::filesystem::canonical("/proc/self/exe", error);
    if (!error) {
        return path.parent_path();
    }
    return std::filesystem::absolute(argv0).parent_path();
}

}  // namespace

int main(int argc, char *argv[]) {
    (void)argc;
    Application app(executableDir(argv[0]));
    if (app.start()) {
        return -1;
    }
    app.runForever();

    return 0;
}
