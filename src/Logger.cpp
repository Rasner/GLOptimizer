#include "Logger. h"
#include <cstdarg>

namespace GLOptimizer {

    static FILE* g_pLogFile = nullptr;

    void Logger::Init() {
        fopen_s(&g_pLogFile, "GLOptimizer.log", "w");
        if (g_pLogFile) {
            fprintf(g_pLogFile, "=== GLOptimizer Log Started ===\n");
            fflush(g_pLogFile);
        }
    }

    void Logger::Log(const char* format, ...) {
        if (!g_pLogFile) return;
        
        va_list args;
        va_start(args, format);
        vfprintf(g_pLogFile, format, args);
        va_end(args);
        fflush(g_pLogFile);
    }

    void Logger::Close() {
        if (g_pLogFile) {
            fprintf(g_pLogFile, "=== GLOptimizer Log Ended ===\n");
            fclose(g_pLogFile);
            g_pLogFile = nullptr;
        }
    }

} // namespace GLOptimizer