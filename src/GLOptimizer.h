#pragma once

#include <windows.h>
#include <GL/gl.h>
#include <map>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>

namespace GLOptimizer {

    // ============================================
    // ESTRUCTURA DE VÉRTICE COMPRIMIDA
    // ============================================
    struct CompressedVertex {
        float x, y, z;              // Posición (12 bytes)
        unsigned char r, g, b, a;   // Color (4 bytes)
        float u, v;                 // TexCoord (8 bytes)
        // Total: 24 bytes (vs 48+ normalmente)
    };

    // ============================================
    // BATCH DE RENDERIZADO
    // ============================================
    struct RenderBatch {
        std::vector<CompressedVertex> vertices;
        GLenum primitiveType;
        GLuint texture;
        bool isDirty;
    };

    // ============================================
    // MANAGER PRINCIPAL
    // ============================================
    class GLOptimizerCore {
    public:
        static GLOptimizerCore& GetInstance();
        
        void Initialize();
        void Shutdown();
        
        // Sistema de batching
        void StartBatch(GLenum primitiveType);
        void AddVertex(float x, float y, float z);
        void AddColor(float r, float g, float b, float a = 1.0f);
        void AddTexCoord(float u, float v);
        void EndBatch();
        void FlushBatches();
        
        // Sistema de caché
        void CacheMatrix(const float* matrix);
        void CacheTexture(GLuint textureID);
        void CacheShader(GLuint programID);
        
        // Estadísticas
        void PrintStats();
        int GetDrawCallReduction() const { return m_drawCallReduction; }
        float GetCPUReduction() const { return m_cpuReduction; }
        
    private:
        GLOptimizerCore();
        ~GLOptimizerCore();
        
        // Batches activos
        std::map<GLenum, RenderBatch> m_activeBatches;
        std::queue<RenderBatch> m_pendingBatches;
        
        // Cachés
        std::map<GLuint, std::vector<float>> m_matrixCache;
        std::map<GLuint, GLuint> m_textureCache;
        std::map<GLuint, GLuint> m_shaderCache;
        
        // Estadísticas
        int m_drawCallReduction = 0;
        float m_cpuReduction = 0. 0f;
        int m_batchesCreated = 0;
        
        // Sincronización
        std::mutex m_batchMutex;
        std::mutex m_cacheMutex;
        
        // Vértice actual
        CompressedVertex m_currentVertex = {};
    };

    // ============================================
    // FUNCIONES GLOBALES
    // ============================================
    void InitializeOptimizer();
    void ShutdownOptimizer();
    void OptimizationTick();

} // namespace GLOptimizer