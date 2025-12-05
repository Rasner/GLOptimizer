#include <windows.h>
#include <stdio.h>
#include <tlhelp32.h>

DWORD FindProcessID(const char* processName) {
    DWORD pid = 0;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    
    if (hSnapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32 pe;
        pe.dwSize = sizeof(pe);
        
        if (Process32First(hSnapshot, &pe)) {
            do {
                if (strcmp(pe.szExeFile, processName) == 0) {
                    pid = pe.th32ProcessID;
                    break;
                }
            } while (Process32Next(hSnapshot, &pe));
        }
        CloseHandle(hSnapshot);
    }
    return pid;
}

bool InjectDLL(DWORD pid, const char* dllPath) {
    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (! hProcess) {
        printf("[ERROR] No se pudo abrir proceso %lu\n", pid);
        return false;
    }

    // Allocar memoria para la ruta de la DLL
    LPVOID pDLLPath = VirtualAllocEx(hProcess, NULL, strlen(dllPath) + 1, MEM_COMMIT, PAGE_READWRITE);
    if (!pDLLPath) {
        printf("[ERROR] No se pudo asignar memoria\n");
        CloseHandle(hProcess);
        return false;
    }

    // Escribir la ruta de la DLL
    if (! WriteProcessMemory(hProcess, pDLLPath, (void*)dllPath, strlen(dllPath) + 1, NULL)) {
        printf("[ERROR] No se pudo escribir en la memoria del proceso\n");
        VirtualFreeEx(hProcess, pDLLPath, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    // Crear un thread remoto que cargue la DLL
    HMODULE hKernel32 = GetModuleHandleA("kernel32.dll");
    LPVOID pLoadLibrary = GetProcAddress(hKernel32, "LoadLibraryA");
    
    HANDLE hThread = CreateRemoteThread(hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)pLoadLibrary, pDLLPath, 0, NULL);
    if (!hThread) {
        printf("[ERROR] No se pudo crear thread remoto\n");
        VirtualFreeEx(hProcess, pDLLPath, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    WaitForSingleObject(hThread, INFINITE);
    
    VirtualFreeEx(hProcess, pDLLPath, 0, MEM_RELEASE);
    CloseHandle(hThread);
    CloseHandle(hProcess);
    
    printf("[SUCCESS] DLL inyectada exitosamente\n");
    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Uso: Injector. exe <nombre_proceso. exe>\n");
        printf("Ejemplo: Injector.exe main.exe\n");
        return 1;
    }

    printf("=== GLOptimizer DLL Injector ===\n");
    printf("Buscando proceso: %s\n", argv[1]);

    DWORD pid = FindProcessID(argv[1]);
    if (!pid) {
        printf("[ERROR] Proceso no encontrado\n");
        return 1;
    }

    printf("[INFO] PID encontrado: %lu\n", pid);
    printf("[INFO] Inyectando GLOptimizer.dll...\n");

    if (InjectDLL(pid, "GLOptimizer.dll")) {
        printf("[SUCCESS] Inyección completada\n");
        return 0;
    } else {
        printf("[ERROR] Inyección fallida\n");
        return 1;
    }
}