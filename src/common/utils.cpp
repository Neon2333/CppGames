#include "utils.hpp"
#include <windows.h>
#include "logger.hpp"

void Assert(bool exp, const std::string_view& asserMsg)
{
    LOGGER_INFO << asserMsg;
    assert(exp);
}

fs::path GetCurrentPath()
{
    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);
    fs::path currentPath(buffer);
    return currentPath.parent_path();
}