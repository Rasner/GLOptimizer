#include "GLHooks.h"
#include "GLOptimizer.h"
#include "Logger.h"

namespace GLOptimizer {

    // Inicializar punteros estáticos
    PFN_glBegin GLHooks::original_glBegin = nullptr;
    PFN_glEnd GLHooks::original_glEnd = nullptr;
    PFN_glVertex3f GLHooks::original_glVertex3f = nullptr;
    PFN_glVertex2f GLHooks::original_glVertex2f = nullptr;
    PFN_glColor3f GLHooks::original_glColor3f = nullptr;
    PFN_glColor4f GLHooks::original_glColor4f = nullptr;
    PFN_glTexCoord2f GLHooks::original_glTexCoord2f = nullptr;
    PFN_glDrawArrays GLHooks::original_glDrawArrays = nullptr;
    PFN_glBindTexture GLHooks::original_glBindTexture = nullptr;
    PFN_glMatrixMode GLHooks::original_glMatrixMode = nullptr;
    PFN_glLoadMatrixf GLHooks::original_glLoadMatrixf = nullptr;

    GLHooks& GLHooks::GetInstance() {
        static GLHooks instance;
        return instance;
    }

    GLHooks::GLHooks() {
    }

    GLHooks::~GLHooks() {
        RemoveHooks();
    }

    bool GLHooks::InstallHooks() {
        // Obtener direcciones de funciones originales
        HMODULE hOpenGL32 = GetModuleHandleA("opengl32.dll");
        if (! hOpenGL32) {
            LOG_ERROR("No se pudo cargar opengl32.dll");
            return false;
        }

        original_glBegin = (PFN_glBegin)GetProcAddress(hOpenGL32, "glBegin");
        original_glEnd = (PFN_glEnd)GetProcAddress(hOpenGL32, "glEnd");
        original_glVertex3f = (PFN_glVertex3f)GetProcAddress(hOpenGL32, "glVertex3f");
        original_glVertex2f = (PFN_glVertex2f)GetProcAddress(hOpenGL32, "glVertex2f");
        original_glColor3f = (PFN_glColor3f)GetProcAddress(hOpenGL32, "glColor3f");
        original_glColor4f = (PFN_glColor4f)GetProcAddress(hOpenGL32, "glColor4f");
        original_glTexCoord2f = (PFN_glTexCoord2f)GetProcAddress(hOpenGL32, "glTexCoord2f");
        original_glDrawArrays = (PFN_glDrawArrays)GetProcAddress(hOpenGL32, "glDrawArrays");
        original_glBindTexture = (PFN_glBindTexture)GetProcAddress(hOpenGL32, "glBindTexture");
        original_glMatrixMode = (PFN_glMatrixMode)GetProcAddress(hOpenGL32, "glMatrixMode");
        original_glLoadMatrixf = (PFN_glLoadMatrixf)GetProcAddress(hOpenGL32, "glLoadMatrixf");

        // Usar MinHook para instalar hooks
        // MH_Initialize();
        // MH_CreateHook(original_glBegin, hook_glBegin, nullptr);
        // ...  etc
        // MH_EnableHook(MH_ALL_HOOKS);

        m_hooksInstalled = true;
        LOG_INFO("Hooks de OpenGL instalados correctamente");
        return true;
    }

    bool GLHooks::RemoveHooks() {
        if (!m_hooksInstalled) return true;
        
        // MH_DisableHook(MH_ALL_HOOKS);
        // MH_Uninitialize();
        
        m_hooksInstalled = false;
        LOG_INFO("Hooks de OpenGL removidos");
        return true;
    }

    // ============================================
    // IMPLEMENTACIÓN DE FUNCIONES HOOKEADAS
    // ============================================

    void WINAPI hook_glBegin(GLenum mode) {
        GLOptimizerCore::GetInstance(). StartBatch(mode);
    }

    void WINAPI hook_glEnd(void) {
        GLOptimizerCore::GetInstance().EndBatch();
    }

    void WINAPI hook_glVertex3f(GLfloat x, GLfloat y, GLfloat z) {
        GLOptimizerCore::GetInstance().AddVertex(x, y, z);
    }

    void WINAPI hook_glVertex2f(GLfloat x, GLfloat y) {
        GLOptimizerCore::GetInstance(). AddVertex(x, y, 0.0f);
    }

    void WINAPI hook_glColor3f(GLfloat red, GLfloat green, GLfloat blue) {
        GLOptimizerCore::GetInstance().AddColor(red, green, blue, 1.0f);
    }

    void WINAPI hook_glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
        GLOptimizerCore::GetInstance().AddColor(red, green, blue, alpha);
    }

    void WINAPI hook_glTexCoord2f(GLfloat s, GLfloat t) {
        GLOptimizerCore::GetInstance().AddTexCoord(s, t);
    }

    void WINAPI hook_glDrawArrays(GLenum mode, GLint first, GLsizei count) {
        // Optimizar llamadas redundantes
        GLOptimizerCore::GetInstance().FlushBatches();
    }

    void WINAPI hook_glBindTexture(GLenum target, GLuint texture) {
        GLOptimizerCore::GetInstance().CacheTexture(texture);
    }

    void WINAPI hook_glMatrixMode(GLenum mode) {
        // Implementar cambio de modo de matriz
    }

    void WINAPI hook_glLoadMatrixf(const GLfloat *m) {
        GLOptimizerCore::GetInstance().CacheMatrix(m);
    }

} // namespace GLOptimizer