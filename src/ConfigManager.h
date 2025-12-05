#pragma once

#include <string>
#include <map>

namespace GLOptimizer {

    class ConfigManager {
    public:
        static ConfigManager& GetInstance();
        
        void Load();
        void Save();
        
        // Getters
        int GetOptimizationLevel() const { return m_optimizationLevel; }
        bool IsDebugMode() const { return m_debugMode; }
        bool IsBatchingEnabled() const { return m_enableBatching; }
        bool IsCullingEnabled() const { return m_enableCulling; }
        bool IsLODEnabled() const { return m_enableLOD; }
        
    private:
        ConfigManager();
        ~ConfigManager();
        
        int m_optimizationLevel = 50;      // 0-100
        bool m_debugMode = false;
        bool m_enableBatching = true;
        bool m_enableCulling = true;
        bool m_enableLOD = true;
    };

} // namespace GLOptimizer