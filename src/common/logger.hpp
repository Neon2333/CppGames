#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <chrono>
#include <mutex>
#include <iomanip> //std::put_time
#include <sstream>
#include <filesystem>


void InitSpdlog(std::string logfilePath="");

class Logger
{
public:
    enum class Level{Info=0,Debug,Error};
    Logger(Level level):level_(level) {}
    template<typename Type>
    Logger& operator<<(Type&& info)
    {
        oss_ << std::forward<Type>(info);
        return *this;
    }
    Logger& operator<<(const std::string& info)
    {
        oss_ << info;
        return *this;
    }
    Logger& operator<<(const std::string&& info)
    {
        oss_ << info;
        return *this;
    }
    Logger& operator<<(std::string& info)
    {
        oss_ << info;
        return *this;
    }
    Logger& operator<<(std::string&& info)
    {
        oss_ << info;
        return *this;
    }
    ~Logger();
    
private:
    std::ostringstream oss_;
    inline static std::mutex mtx_;
    Level level_;
};

#define LOGGER_INFO  Logger(Logger::Level::Info)
#define LOGGER_ERROR Logger(Logger::Level::Error)

// #define ASSERT(exp, assertMsg)\ 
//     do\
//     {\
//         if(!(exp))\
//         {\
//             LOGGER_ERROR << "[" << __func__ << "]   assert(" #exp ")    " <<assertMsg;\
//             assert(exp);\
//         }\
//     }while(0)\



#endif