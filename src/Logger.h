#pragma once

#include <cstdio>
#include <windows.h>

namespace GLOptimizer {

    class Logger {
    public:
        static void Init();
        static void Log(const char* format, ...);
        static void Close();
    };

    #define LOG_INFO(fmt, ...) Logger::Log("[INFO] " fmt "\n", __VA_ARGS__)
    #define LOG_ERROR(fmt, ...) Logger::Log("[ERROR] " fmt "\n", __VA_ARGS__)
    #define LOG_WARNING(fmt, ...) Logger::Log("[WARN] " fmt "\n", __VA_ARGS__)

} // namespace GLOptimizer