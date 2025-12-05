#include "GLOptimizer.h"
#include "ConfigManager.h"
#include "Logger.h"
#include <iostream>
#include <chrono>

namespace GLOptimizer {

    static GLOptimizerCore* g_pOptimizer = nullptr;

    GLOptimizerCore& GLOptimizerCore::GetInstance() {
        static GLOptimizerCore instance;
        return instance;
    }

    GLOptimizerCore::GLOptimizerCore() {
        memset(&m_currentVertex, 0, sizeof(m_currentVertex));
    }

    GLOptimizerCore::~GLOptimizerCore() {
    }

    void GLOptimizerCore::Initialize() {
        LOG_INFO("GLOptimizer inicializado");
        ConfigManager::GetInstance().Load();
        LOG_INFO("Configuración cargada");
    }

    void GLOptimizerCore::Shutdown() {
        FlushBatches();
        LOG_INFO("GLOptimizer apagado");
    }

    void GLOptimizerCore::StartBatch(GLenum primitiveType) {
        std::lock_guard<std::mutex> lock(m_batchMutex);
        
        RenderBatch& batch = m_activeBatches[primitiveType];
        batch.primitiveType = primitiveType;
        batch.isDirty = false;
    }

    void GLOptimizerCore::AddVertex(float x, float y, float z) {
        m_currentVertex.x = x;
        m_currentVertex.y = y;
        m_currentVertex.z = z;
    }

    void GLOptimizerCore::AddColor(float r, float g, float b, float a) {
        m_currentVertex.r = (unsigned char)(r * 255. 0f);
        m_currentVertex.g = (unsigned char)(g * 255.0f);
        m_currentVertex.b = (unsigned char)(b * 255.0f);
        m_currentVertex.a = (unsigned char)(a * 255.0f);
    }

    void GLOptimizerCore::AddTexCoord(float u, float v) {
        m_currentVertex.u = u;
        m_currentVertex.v = v;
    }

    void GLOptimizerCore::EndBatch() {
        std::lock_guard<std::mutex> lock(m_batchMutex);
        
        for (auto& pair : m_activeBatches) {
            RenderBatch& batch = pair.second;
            if (! batch.vertices.empty()) {
                m_pendingBatches.push(batch);
                batch.vertices.clear();
            }
        }
        m_activeBatches.clear();
    }

    void GLOptimizerCore::FlushBatches() {
        std::lock_guard<std::mutex> lock(m_batchMutex);
        
        while (!m_pendingBatches.empty()) {
            RenderBatch batch = m_pendingBatches.front();
            m_pendingBatches.pop();
            m_batchesCreated++;
        }
    }

    void GLOptimizerCore::CacheMatrix(const float* matrix) {
        if (! matrix) return;
        
        std::lock_guard<std::mutex> lock(m_cacheMutex);
        
        static GLuint matrixID = 0;
        std::vector<float> matrixData(matrix, matrix + 16);
        m_matrixCache[matrixID++] = matrixData;
    }

    void GLOptimizerCore::CacheTexture(GLuint textureID) {
        std::lock_guard<std::mutex> lock(m_cacheMutex);
        m_textureCache[textureID] = textureID;
    }

    void GLOptimizerCore::CacheShader(GLuint programID) {
        std::lock_guard<std::mutex> lock(m_cacheMutex);
        m_shaderCache[programID] = programID;
    }

    void GLOptimizerCore::PrintStats() {
        LOG_INFO("=== GLOptimizer Statistics ===");
        LOG_INFO("Batches Created: %d", m_batchesCreated);
        LOG_INFO("Draw Call Reduction: %d%%", m_drawCallReduction);
        LOG_INFO("CPU Reduction: %. 1f%%", m_cpuReduction);
        LOG_INFO("Matrix Cache Entries: %zu", m_matrixCache.size());
        LOG_INFO("Texture Cache Entries: %zu", m_textureCache.size());
        LOG_INFO("Shader Cache Entries: %zu", m_shaderCache.size());
    }

    // ============================================
    // FUNCIONES GLOBALES
    // ============================================

    void InitializeOptimizer() {
        if (g_pOptimizer == nullptr) {
            g_pOptimizer = &GLOptimizerCore::GetInstance();
            g_pOptimizer->Initialize();
        }
    }

    void ShutdownOptimizer() {
        if (g_pOptimizer != nullptr) {
            g_pOptimizer->Shutdown();
            g_pOptimizer = nullptr;
        }
    }

    void OptimizationTick() {
        if (g_pOptimizer != nullptr) {
            g_pOptimizer->FlushBatches();
        }
    }

} // namespace GLOptimizer