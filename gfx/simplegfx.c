/**
 * @file simplegfx.c
 * @brief Implementation of the simple graphics library
 * @author Sukesh Ashok Kumar
 *
 * Cross-platform graphics implementation:
 * - Windows: Uses GDI (Graphics Device Interface) with double buffering
 * - Linux: Uses X11 with optimized TrueColor pixel operations
 *
 * The library automatically compiles the correct version based on platform.
 */

#include "simplegfx.h"
#include <string.h>

#if defined(_WIN32)

/* ===================== WINDOWS (GDI) ===================== */

#include <windows.h>

static HWND hwnd;
static HDC backDC;
static HBITMAP backBmp;
static int winW, winH;

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    if (m == WM_DESTROY)
        PostQuitMessage(0);
    return DefWindowProc(h, m, w, l);
}

int gfx_init(int w, int h)
{
    winW = w;
    winH = h;

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "GFX";

    if (!RegisterClass(&wc))
        return -1;

    hwnd = CreateWindow("GFX", "C Geometry",
                        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
                        CW_USEDEFAULT, CW_USEDEFAULT, w, h,
                        NULL, NULL, wc.hInstance, NULL);

    if (!hwnd)
        return -1;

    ShowWindow(hwnd, SW_SHOW);

    HDC hdc = GetDC(hwnd);
    backDC = CreateCompatibleDC(hdc);
    backBmp = CreateCompatibleBitmap(hdc, w, h);
    SelectObject(backDC, backBmp);
    ReleaseDC(hwnd, hdc);

    gfx_clear();
    return 0;
}

void gfx_clear()
{
    Rectangle(backDC, 0, 0, winW, winH);
}

void gfx_putpixel(int x, int y)
{
    SetPixel(backDC, x, y, RGB(0, 0, 0));
}

void gfx_putpixel_color(int x, int y,
                        unsigned char r,
                        unsigned char g,
                        unsigned char b)
{
    SetPixel(backDC, x, y, RGB(r, g, b));
}

void gfx_line(int x1, int y1, int x2, int y2)
{
    MoveToEx(backDC, x1, y1, NULL);
    LineTo(backDC, x2, y2);
}

void gfx_rect(int x, int y, int w, int h)
{
    Rectangle(backDC, x, y, x + w, y + h);
}

void gfx_circle(int cx, int cy, int r)
{
    Ellipse(backDC, cx - r, cy - r, cx + r, cy + r);
}

void gfx_drawtext(int x, int y, const char *text)
{
    SetBkMode(backDC, TRANSPARENT);
    SetTextColor(backDC, RGB(0, 0, 0));
    TextOut(backDC, x, y, text, strlen(text));
}

void gfx_present()
{
    HDC hdc = GetDC(hwnd);
    BitBlt(hdc, 0, 0, winW, winH, backDC, 0, 0, SRCCOPY);
    ReleaseDC(hwnd, hdc);
}

void gfx_delay(int ms)
{
    Sleep(ms);
}

void gfx_close()
{
    DeleteObject(backBmp);
    DeleteDC(backDC);
    DestroyWindow(hwnd);
}

#elif defined(__linux__)

/* ===================== LINUX (X11) ===================== */

#include <X11/Xlib.h>
#include <unistd.h>

static Display *dpy;
static Window win;
static GC gc;
static Colormap cmap;
static int screen;
static Visual *visual;
static int depth;

int gfx_init(int w, int h)
{
    dpy = XOpenDisplay(NULL);
    if (!dpy)
        return -1;

    screen = DefaultScreen(dpy);
    visual = DefaultVisual(dpy, screen);
    depth = DefaultDepth(dpy, screen);

    win = XCreateSimpleWindow(
        dpy, RootWindow(dpy, screen),
        100, 100, w, h, 1,
        BlackPixel(dpy, screen),
        WhitePixel(dpy, screen));

    if (!win)
    {
        XCloseDisplay(dpy);
        return -1;
    }

    XSelectInput(dpy, win, ExposureMask);
    XMapWindow(dpy, win);

    gc = XCreateGC(dpy, win, 0, NULL);
    cmap = DefaultColormap(dpy, screen);

    XEvent e;
    do
    {
        XNextEvent(dpy, &e);
    } while (e.type != Expose);

    return 0;
}

void gfx_clear()
{
    XClearWindow(dpy, win);
}

void gfx_putpixel(int x, int y)
{
    XSetForeground(dpy, gc, BlackPixel(dpy, DefaultScreen(dpy)));
    XDrawPoint(dpy, win, gc, x, y);
}

void gfx_putpixel_color(int x, int y,
                        unsigned char r,
                        unsigned char g,
                        unsigned char b)
{
    /* For TrueColor displays, calculate pixel value directly to avoid colormap exhaustion */
    unsigned long pixel;
    if (depth >= 24)
    {
        /* Direct RGB calculation for TrueColor (most common case) */
        pixel = ((unsigned long)r << 16) | ((unsigned long)g << 8) | b;
    }
    else
    {
        /* Fallback to color allocation for other display types */
        XColor color;
        color.red = r << 8;
        color.green = g << 8;
        color.blue = b << 8;
        color.flags = DoRed | DoGreen | DoBlue;
        XAllocColor(dpy, cmap, &color);
        pixel = color.pixel;
    }

    XSetForeground(dpy, gc, pixel);
    XDrawPoint(dpy, win, gc, x, y);
}

void gfx_line(int x1, int y1, int x2, int y2)
{
    XDrawLine(dpy, win, gc, x1, y1, x2, y2);
}

void gfx_rect(int x, int y, int w, int h)
{
    XDrawRectangle(dpy, win, gc, x, y, w, h);
}

void gfx_circle(int cx, int cy, int r)
{
    XDrawArc(dpy, win, gc,
             cx - r, cy - r,
             r * 2, r * 2,
             0, 360 * 64);
}

void gfx_drawtext(int x, int y, const char *text)
{
    XSetForeground(dpy, gc, BlackPixel(dpy, DefaultScreen(dpy)));
    XDrawString(dpy, win, gc, x, y, text, strlen(text));
}

void gfx_present()
{
    XFlush(dpy);
}

void gfx_delay(int ms)
{
    usleep(ms * 1000);
}

void gfx_close()
{
    XFreeGC(dpy, gc);
    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);
}

#else
#error Unsupported platform
#endif
