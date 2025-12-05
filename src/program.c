#include "program.h"
#include <GL/gl.h>

void Program_Init(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Program_Render(void) {
    glClearColor(0.12f, 0.18f, 0.25f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glBegin(GL_TRIANGLES);
        glColor3f(1.0f, 0.2f, 0.2f);
        glVertex2f(0.0f, 0.8f);
        glColor3f(0.2f, 1.0f, 0.2f);
        glVertex2f(-0.8f, -0.8f);
        glColor3f(0.2f, 0.2f, 1.0f);
        glVertex2f(0.8f, -0.8f);
    glEnd();
}

void Program_Shutdown(void) {
    
}
