#include "utils.hpp"
#include <windows.h>
#include "logger.hpp"
#include <assert.h>

void Assert(bool exp, const std::string_view& asserMsg)
{
    if(exp)
        return;
    LOGGER_ERROR << asserMsg;
    assert(exp);
}

fs::path GetCurrentPath()
{
    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);
    fs::path currentPath(buffer);
    return currentPath.parent_path();
}