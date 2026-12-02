#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <chrono>
#include <mutex>
#include <iomanip> //std::put_time
#include <sstream>
#include "common/utils.hpp"
#include "spdlog/spdlog.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "config.hpp"


inline void InitSpdlog(std::string logfilePath="")
{
    if(logfilePath.empty())
    {
        logfilePath = (GetCurrentPath() / "log/log.txt").string();
    }
    std::cout<<logfilePath<<std::endl;
    namespace fs = std::filesystem;
    if(!fs::exists(logfilePath))
    {
        fs::create_directories(fs::path(logfilePath).parent_path());
    }



    size_t max_file_size = 10 * 1024 * 1024; // 10MB
    size_t max_files = 10;

    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(logfilePath, max_file_size, max_files);

    std::vector<spdlog::sink_ptr> sinks{console_sink, file_sink};
    auto logger = std::make_shared<spdlog::logger>("multi_logger", sinks.begin(), sinks.end());

    logger->set_level(spdlog::level::info);
    logger->set_formatter(std::make_unique<spdlog::pattern_formatter>("[%Y-%m-%d %H:%M:%S.%e] > [%^%l%$] %v"));
    spdlog::set_default_logger(logger);
    spdlog::flush_every(std::chrono::seconds(10));

}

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
    ~Logger()
    {
        std::lock_guard<std::mutex> lg(mtx_);
        switch(level_)
        {
            case Level::Info:
                spdlog::info(oss_.str());
                break;
            case Level::Debug:
                spdlog::debug(oss_.str());
                break;
            case Level::Error:
                spdlog::error(oss_.str());
                break;
            default:
                assert(false && "Invalid log level");
        }
    }
private:
    std::ostringstream oss_;
    inline static std::mutex mtx_;
    Level level_;
};

#define LOG_INFO  Logger(Logger::Level::Info)
#define LOG_ERROR Logger(Logger::Level::Error)

#endif