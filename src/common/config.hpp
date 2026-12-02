#ifndef CONFIG_HPP
#define CONFIG_HPP


#include <filesystem>
#include <windows.h>

namespace fs=std::filesystem;

fs::path GetCurrentPath()
{
    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);
    fs::path currentPath(buffer);
    return currentPath.parent_path();
}


#endif // CONFIG_HPP