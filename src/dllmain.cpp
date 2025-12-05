#include <windows.h>
#include "GLOptimizer.h"
#include "GLHooks.h"
#include "Logger.h"

using namespace GLOptimizer;

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        Logger::Init();
        LOG_INFO("GLOptimizer. dll cargada");
        InitializeOptimizer();
        GLHooks::GetInstance().InstallHooks();
        break;

    case DLL_THREAD_ATTACH:
        break;

    case DLL_THREAD_DETACH:
        break;

    case DLL_PROCESS_DETACH:
        GLHooks::GetInstance().RemoveHooks();
        ShutdownOptimizer();
        Logger::Close();
        break;
    }
    return TRUE;
}