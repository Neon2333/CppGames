#include "logger.hpp"
#include "spdlog/spdlog.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "utils.hpp"


void InitSpdlog(std::string logfilePath)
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
    logger->set_formatter(std::make_unique<spdlog::pattern_formatter>("[%Y-%m-%d %H:%M:%S.%e][%^%l%$]   > %v"));
    spdlog::set_default_logger(logger);
    spdlog::flush_every(std::chrono::seconds(10));

}

Logger::~Logger()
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

    