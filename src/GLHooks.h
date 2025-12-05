#pragma once

#include <windows.h>
#include <GL/gl.h>

namespace GLOptimizer {

    // ============================================
    // TIPOS DE FUNCIONES ORIGINALES
    // ============================================
    typedef void (WINAPI *PFN_glBegin)(GLenum mode);
    typedef void (WINAPI *PFN_glEnd)(void);
    typedef void (WINAPI *PFN_glVertex3f)(GLfloat x, GLfloat y, GLfloat z);
    typedef void (WINAPI *PFN_glVertex2f)(GLfloat x, GLfloat y);
    typedef void (WINAPI *PFN_glColor3f)(GLfloat red, GLfloat green, GLfloat blue);
    typedef void (WINAPI *PFN_glColor4f)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
    typedef void (WINAPI *PFN_glTexCoord2f)(GLfloat s, GLfloat t);
    typedef void (WINAPI *PFN_glDrawArrays)(GLenum mode, GLint first, GLsizei count);
    typedef void (WINAPI *PFN_glBindTexture)(GLenum target, GLuint texture);
    typedef void (WINAPI *PFN_glMatrixMode)(GLenum mode);
    typedef void (WINAPI *PFN_glLoadMatrixf)(const GLfloat *m);

    // ============================================
    // INSTALACIÓN DE HOOKS
    // ============================================
    class GLHooks {
    public:
        static GLHooks& GetInstance();
        
        bool InstallHooks();
        bool RemoveHooks();
        
    private:
        GLHooks();
        ~GLHooks();
        
        // Punteros a funciones originales
        static PFN_glBegin original_glBegin;
        static PFN_glEnd original_glEnd;
        static PFN_glVertex3f original_glVertex3f;
        static PFN_glVertex2f original_glVertex2f;
        static PFN_glColor3f original_glColor3f;
        static PFN_glColor4f original_glColor4f;
        static PFN_glTexCoord2f original_glTexCoord2f;
        static PFN_glDrawArrays original_glDrawArrays;
        static PFN_glBindTexture original_glBindTexture;
        static PFN_glMatrixMode original_glMatrixMode;
        static PFN_glLoadMatrixf original_glLoadMatrixf;
        
        bool m_hooksInstalled = false;
    };

    // ============================================
    // FUNCIONES HOOKEADAS
    // ============================================
    void WINAPI hook_glBegin(GLenum mode);
    void WINAPI hook_glEnd(void);
    void WINAPI hook_glVertex3f(GLfloat x, GLfloat y, GLfloat z);
    void WINAPI hook_glVertex2f(GLfloat x, GLfloat y);
    void WINAPI hook_glColor3f(GLfloat red, GLfloat green, GLfloat blue);
    void WINAPI hook_glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
    void WINAPI hook_glTexCoord2f(GLfloat s, GLfloat t);
    void WINAPI hook_glDrawArrays(GLenum mode, GLint first, GLsizei count);
    void WINAPI hook_glBindTexture(GLenum target, GLuint texture);
    void WINAPI hook_glMatrixMode(GLenum mode);
    void WINAPI hook_glLoadMatrixf(const GLfloat *m);

} // namespace GLOptimizer