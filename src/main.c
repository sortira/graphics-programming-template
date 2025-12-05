#include <windows.h>
#include <GL/gl.h>
#include <stdio.h>
#include "program.h"

static HGLRC hRC = NULL;
static HDC   g_hDC = NULL;

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CLOSE:
        DestroyWindow(hWnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
}

int SetupPixelFormat(HDC hdc) {
    PIXELFORMATDESCRIPTOR pfd = {
        sizeof(PIXELFORMATDESCRIPTOR),  // size
        1,                              // version
        PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, // flags
        PFD_TYPE_RGBA,                  // rgba
        24,                             // color depth
        0,0,0,0,0,0,                    // color bits (ignored)
        0,                              // no alpha buffer
        0,                              // shift bit
        0,                              // no accumulation
        0,0,0,0,                        // accum bits
        24,                             // z-buffer depth
        8,                              // stencil buffer
        0,                              // aux buffers
        PFD_MAIN_PLANE,                 // main layer
        0,                              // reserved
        0,0,0                           // layer masks
    };

    int pf = ChoosePixelFormat(hdc, &pfd);
    if (pf == 0) return 0;
    if (!SetPixelFormat(hdc, pf, &pfd)) return 0;
    return 1;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char *className = "OpenGLWinClass";

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = className;

    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, "Failed to register window class.", "Error", MB_OK | MB_ICONERROR);
        return 0;
    }

    HWND hWnd = CreateWindowEx(0, className, "OpenGL Template - Triangle",
                               WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                               CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
                               NULL, NULL, hInstance, NULL);

    if (!hWnd) {
        MessageBox(NULL, "Failed to create window.", "Error", MB_OK | MB_ICONERROR);
        return 0;
    }

    g_hDC = GetDC(hWnd);
    if (!SetupPixelFormat(g_hDC)) {
        MessageBox(NULL, "Failed to setup pixel format.", "Error", MB_OK | MB_ICONERROR);
        return 0;
    }

    hRC = wglCreateContext(g_hDC);
    if (!hRC) {
        MessageBox(NULL, "Failed to create OpenGL context.", "Error", MB_OK | MB_ICONERROR);
        return 0;
    }

    if (!wglMakeCurrent(g_hDC, hRC)) {
        MessageBox(NULL, "Failed to activate OpenGL context.", "Error", MB_OK | MB_ICONERROR);
        return 0;
    }

    RECT rc;
    GetClientRect(hWnd, &rc);
    Program_Init(rc.right - rc.left, rc.bottom - rc.top);

    MSG msg;
    BOOL running = TRUE;
    while (running) {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = FALSE;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        Program_Render();
        SwapBuffers(g_hDC);
        Sleep(1);
    }

    Program_Shutdown();
    wglMakeCurrent(NULL, NULL);
    if (hRC) wglDeleteContext(hRC);
    if (g_hDC) ReleaseDC(hWnd, g_hDC);

    return (int)msg.wParam;
}
