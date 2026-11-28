#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <string>
#include <vector>

struct Module {
    std::wstring name;
    std::wstring description;
    bool enabled = false;
};

static std::vector<Module> modules = {
    {L"Click GUI",       L"Visual interface demo", false},
    {L"Keystrokes",      L"Display key presses (demo)", false},
    {L"FPS Counter",     L"Visual counter placeholder", false},
    {L"Coordinates",     L"Position display placeholder", false},
    {L"Particles",       L"Visual effect placeholder", false},
    {L"Notifications",   L"Notification preview placeholder", false},
    {L"Array List",      L"Enabled-module list preview", false},
    {L"HUD Editor",      L"HUD layout preview", false}
};

static const COLORREF BG       = RGB(13, 16, 23);
static const COLORREF PANEL    = RGB(21, 26, 36);
static const COLORREF PANEL2   = RGB(28, 35, 47);
static const COLORREF CYAN     = RGB(43, 199, 244);
static const COLORREF WHITE    = RGB(239, 246, 250);
static const COLORREF MUTED    = RGB(137, 153, 169);
static const COLORREF GREEN    = RGB(65, 177, 119);

static HWND g_hwnd = nullptr;
static bool g_visible = true;
static RECT moduleRects[8]{};

void Fill(HDC dc, RECT r, COLORREF color) {
    HBRUSH b = CreateSolidBrush(color);
    FillRect(dc, &r, b);
    DeleteObject(b);
}

void Text(HDC dc, const std::wstring& s, int x, int y, int size,
          COLORREF color, bool bold = false) {
    HFONT font = CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HFONT old = (HFONT)SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    TextOutW(dc, x, y, s.c_str(), (int)s.size());
    SelectObject(dc, old);
    DeleteObject(font);
}

void RoundPanel(HDC dc, RECT r, COLORREF color, int radius = 12) {
    HBRUSH b = CreateSolidBrush(color);
    HPEN p = CreatePen(PS_SOLID, 1, color);
    HGDIOBJ ob = SelectObject(dc, b);
    HGDIOBJ op = SelectObject(dc, p);
    RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(dc, ob);
    SelectObject(dc, op);
    DeleteObject(b);
    DeleteObject(p);
}

void Paint(HWND hwnd) {
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(hwnd, &ps);
    RECT client{};
    GetClientRect(hwnd, &client);
    Fill(dc, client, BG);

    // Header
    Text(dc, L"VORION", 28, 20, 31, CYAN, true);
    Text(dc, L"CLIENT  /  VISUAL MODULES", 31, 58, 10, MUTED, true);
    Text(dc, L"26.65  •  BEDROCK UI DEMO", 620, 35, 11, MUTED, true);
    HPEN line = CreatePen(PS_SOLID, 1, RGB(39, 51, 65));
    HGDIOBJ oldPen = SelectObject(dc, line);
    MoveToEx(dc, 26, 84, nullptr); LineTo(dc, 874, 84);
    SelectObject(dc, oldPen); DeleteObject(line);

    // Sidebar
    RECT side{26, 105, 220, 520};
    RoundPanel(dc, side, PANEL);
    Text(dc, L"NAVIGATION", 44, 124, 10, MUTED, true);
    RoundPanel(dc, RECT{39, 151, 207, 190}, RGB(25, 62, 78), 8);
    Text(dc, L"  Overview", 54, 163, 14, CYAN, true);
    Text(dc, L"  Modules", 54, 211, 13, WHITE);
    Text(dc, L"  Settings", 54, 251, 13, MUTED);
    Text(dc, L"  About", 54, 291, 13, MUTED);
    Text(dc, L"STATUS", 44, 440, 10, MUTED, true);
    RoundPanel(dc, RECT{42, 463, 204, 500}, RGB(24, 49, 42), 8);
    Text(dc, L"  ●  Standalone demo", 52, 474, 11, GREEN, true);

    // Main panel
    RECT main{240, 105, 874, 520};
    RoundPanel(dc, main, PANEL);
    Text(dc, L"Visual modules", 265, 124, 21, WHITE, true);
    Text(dc, L"Toggle these switches to preview the interface. They have no game functionality.",
         266, 155, 11, MUTED);

    const int left = 264, top = 190, w = 292, h = 69, gapX = 18, gapY = 14;
    for (int i = 0; i < (int)modules.size(); ++i) {
        int col = i % 2, row = i / 2;
        int x = left + col * (w + gapX);
        int y = top + row * (h + gapY);
        moduleRects[i] = RECT{x, y, x + w, y + h};
        RoundPanel(dc, moduleRects[i], PANEL2, 9);
        Text(dc, modules[i].name, x + 15, y + 12, 13, WHITE, true);
        Text(dc, modules[i].description, x + 15, y + 37, 10, MUTED);
        RECT sw{x + w - 55, y + 23, x + w - 17, y + 45};
        RoundPanel(dc, sw, modules[i].enabled ? RGB(29, 112, 143) : RGB(59, 69, 82), 11);
        int cx = modules[i].enabled ? sw.right - 11 : sw.left + 11;
        HBRUSH knob = CreateSolidBrush(WHITE);
        HGDIOBJ old = SelectObject(dc, knob);
        Ellipse(dc, cx - 7, sw.top + 4, cx + 7, sw.bottom - 4);
        SelectObject(dc, old); DeleteObject(knob);
    }

    Text(dc, L"INSERT  Toggle window     •     ESC  Hide window", 265, 489, 10, MUTED);
    Text(dc, L"All switches are cosmetic. No Minecraft process is accessed.", 265, 504, 9, MUTED);
    EndPaint(hwnd, &ps);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT:
        Paint(hwnd);
        return 0;
    case WM_LBUTTONUP: {
        POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        for (int i = 0; i < (int)modules.size(); ++i) {
            if (PtInRect(&moduleRects[i], p)) {
                modules[i].enabled = !modules[i].enabled;
                InvalidateRect(hwnd, nullptr, TRUE);
                break;
            }
        }
        return 0;
    }
    case WM_HOTKEY:
        if (wp == 1) {
            g_visible = !g_visible;
            if (g_visible) { ShowWindow(hwnd, SW_SHOW); SetForegroundWindow(hwnd); }
            else ShowWindow(hwnd, SW_HIDE);
        }
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) { g_visible = false; ShowWindow(hwnd, SW_HIDE); }
        return 0;
    case WM_DESTROY:
        UnregisterHotKey(nullptr, 1);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    const wchar_t CLASS_NAME[] = L"VorionStandaloneWindow";
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(BG);
    if (!RegisterClassW(&wc)) return 1;

    g_hwnd = CreateWindowExW(0, CLASS_NAME, L"VORION Client | 26.65",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 920, 590,
        nullptr, nullptr, instance, nullptr);
    if (!g_hwnd) return 1;

    RegisterHotKey(nullptr, 1, MOD_NOREPEAT, VK_INSERT);
    ShowWindow(g_hwnd, SW_SHOW);
    UpdateWindow(g_hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
