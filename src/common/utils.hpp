#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <string>
#include <optional>
#include <chrono>
#include <fstream>
#include <iterator>
#include <filesystem>
#include <random>
#include <source_location>

namespace fs=std::filesystem;
fs::path GetCurrentPath();
void Assert(bool exp, const std::string_view& asserMsg, const std::source_location& location = std::source_location::current());

inline unsigned int GenerateRandom(unsigned int min, unsigned int max)
{
    std::mt19937 gen((unsigned int)time(NULL));
    std::uniform_int_distribution<unsigned int> distrib(min, max);	//设置随机数范围MIN~MAX
    return distrib(gen);
}

inline std::optional<std::string> GetTimeStampLocal()
{
    try
    {
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::tm tm_time;
        std::ostringstream oss;
        oss << std::put_time(&tm_time, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
    catch(const std::exception& e)
    {
        std::cout << e.what();
        return std::string("get time error..");
    }
}


inline std::optional<std::string> ReadTextFile(const std::string& path)
{
    std::ifstream ifs(path, std::ios::in | std::ios::binary);
    if(!ifs.is_open())
    {
        std::cerr<<"failed..open file:  " << path << "\n";
        return std::nullopt;
    }
    // std::string content{std::istreambuf_iterator<char>(ifs), std::istreambuf_iterator<char>()};
    // 迭代器构造方式会在string后逐字符追加，std::string 会自动扩容，影响效率
    std::ostringstream ss;
    ss<<ifs.rdbuf();    //ifs.rdbuf()返回指向文件缓冲区的底层指针
    std::string content = ss.str();

    // std::istreambuf_iterator 在遇到任何流错误时都会停止，content内残存的内容会作为正常optional<string>返回
    // 所以需要判断
    if(ifs.bad())
        return std::nullopt;
    ifs.close();
    return content;
}

inline bool IsBit1(uint8_t value, uint8_t index) 
{
    return index < 8 && (value >> (7-index)) & 0x1u;
}

inline bool IsBit1(uint16_t value, uint8_t index) 
{
    return index < 16 && (value >> (15-index)) & 0x1u;
}

#endif