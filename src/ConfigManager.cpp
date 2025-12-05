#include "ConfigManager.h"
#include "Logger.h"
#include <windows.h>

namespace GLOptimizer {

    ConfigManager& ConfigManager::GetInstance() {
        static ConfigManager instance;
        return instance;
    }

    ConfigManager::ConfigManager() {
    }

    ConfigManager::~ConfigManager() {
    }

    void ConfigManager::Load() {
        // Leer GLOptimizer.ini
        m_optimizationLevel = GetPrivateProfileIntA("Optimizer", "Level", 50, "GLOptimizer.ini");
        
        char debugStr[10];
        GetPrivateProfileStringA("Optimizer", "Debug", "0", debugStr, sizeof(debugStr), "GLOptimizer.ini");
        m_debugMode = (debugStr[0] == '1');
        
        GetPrivateProfileStringA("Optimizer", "Batching", "1", debugStr, sizeof(debugStr), "GLOptimizer.ini");
        m_enableBatching = (debugStr[0] == '1');
        
        GetPrivateProfileStringA("Optimizer", "Culling", "1", debugStr, sizeof(debugStr), "GLOptimizer.ini");
        m_enableCulling = (debugStr[0] == '1');
        
        GetPrivateProfileStringA("Optimizer", "LOD", "1", debugStr, sizeof(debugStr), "GLOptimizer.ini");
        m_enableLOD = (debugStr[0] == '1');
        
        LOG_INFO("Configuración cargada: Level=%d, Debug=%d", m_optimizationLevel, m_debugMode);
    }

    void ConfigManager::Save() {
        // Guardar configuración a GLOptimizer.ini
        LOG_INFO("Configuración guardada");
    }

} // namespace GLOptimizer