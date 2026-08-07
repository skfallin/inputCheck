#include <windows.h>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <deque>
#include <string>
#include <vector>

namespace {
constexpr wchar_t kClassName[] = L"InputCheckWindow";
constexpr UINT_PTR kPaintTimer = 1;
constexpr size_t kMaxInputBytes = 1024U * 1024U;
constexpr size_t kMaxLogEntries = 200;

struct Key {
    const wchar_t* label;
    UINT vk;
    USHORT scan;
    bool extended;
    float x, y, w;
    bool down = false;
};
struct TrailPoint { int x = 0; int y = 0; ULONGLONG when = 0; };
struct App {
    HWND window = nullptr;
    bool active = false;
    ULONGLONG started = 0;
    std::vector<Key> keys;
    std::deque<std::wstring> log;
    bool mouseButtons[5]{};
    int mouseX = 0, mouseY = 0;
    int absoluteMouseX = 0, absoluteMouseY = 0;
    bool hasAbsoluteMouse = false;
    int wheelV = 0, wheelH = 0;
    ULONGLONG motionWhen = 0, wheelWhen = 0;
    TrailPoint trail[48]{};
    unsigned trailHead = 0;
    RECT clearButton{};
};

App g;

void AddKey(const wchar_t* label, UINT vk, USHORT scan, bool extended, float x, float y, float w = 1.0f) {
    g.keys.push_back({label, vk, scan, extended, x, y, w});
}

void BuildKeyboard() {
    // Logical units intentionally mirror the physical ISO layout rather than text input.
    AddKey(L"ESC", VK_ESCAPE, 0x01, false, 0, 0);
    const UINT fkeys[] = {VK_F1,VK_F2,VK_F3,VK_F4,VK_F5,VK_F6,VK_F7,VK_F8,VK_F9,VK_F10,VK_F11,VK_F12};
    const USHORT fscan[] = {0x3B,0x3C,0x3D,0x3E,0x3F,0x40,0x41,0x42,0x43,0x44,0x57,0x58};
    for (int i = 0; i < 12; ++i) AddKey(i == 0 ? L"F1" : i == 1 ? L"F2" : i == 2 ? L"F3" : i == 3 ? L"F4" : i == 4 ? L"F5" : i == 5 ? L"F6" : i == 6 ? L"F7" : i == 7 ? L"F8" : i == 8 ? L"F9" : i == 9 ? L"F10" : i == 10 ? L"F11" : L"F12", fkeys[i], fscan[i], false, 2.0f + static_cast<float>(i) * 1.15f, 0);
    AddKey(L"STAMP", VK_SNAPSHOT, 0x37, true, 16.2f, 0); AddKey(L"BLOCC SCORR", VK_SCROLL, 0x46, false, 17.35f, 0); AddKey(L"PAUSA", VK_PAUSE, 0x45, false, 18.5f, 0);

    const wchar_t* nums[] = {L"`",L"1",L"2",L"3",L"4",L"5",L"6",L"7",L"8",L"9",L"0",L"'",L"ì",L"←"};
    const UINT numvk[] = {VK_OEM_3,'1','2','3','4','5','6','7','8','9','0',VK_OEM_7,VK_OEM_4,VK_BACK};
    const USHORT numscan[] = {0x29,2,3,4,5,6,7,8,9,10,11,12,13,14};
    for (int i = 0; i < 14; ++i) AddKey(nums[i], numvk[i], numscan[i], false, static_cast<float>(i), 1, i == 13 ? 2.0f : 1.0f);
    AddKey(L"INS", VK_INSERT, 0x52, true, 16.2f, 1); AddKey(L"HOME", VK_HOME, 0x47, true, 17.35f, 1); AddKey(L"PG↑", VK_PRIOR, 0x49, true, 18.5f, 1);

    AddKey(L"TAB", VK_TAB, 0x0F, false, 0, 2, 1.5f);
    const wchar_t* qrow[] = {L"Q",L"W",L"E",L"R",L"T",L"Y",L"U",L"I",L"O",L"P",L"è",L"+",L"INVIO"};
    const UINT qvk[] = {'Q','W','E','R','T','Y','U','I','O','P',VK_OEM_1,VK_OEM_PLUS,VK_RETURN};
    const USHORT qscan[] = {0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1A,0x1B,0x1C};
    for (int i = 0; i < 13; ++i) AddKey(qrow[i], qvk[i], qscan[i], false, 1.5f + static_cast<float>(i), 2, i == 12 ? 1.5f : 1.0f);
    AddKey(L"CANC", VK_DELETE, 0x53, true, 16.2f, 2); AddKey(L"FINE", VK_END, 0x4F, true, 17.35f, 2); AddKey(L"PG↓", VK_NEXT, 0x51, true, 18.5f, 2);

    AddKey(L"BLOC MAIUSC", VK_CAPITAL, 0x3A, false, 0, 3, 1.8f);
    const wchar_t* arow[] = {L"A",L"S",L"D",L"F",L"G",L"H",L"J",L"K",L"L",L"ò",L"à",L"ù"};
    const UINT avk[] = {'A','S','D','F','G','H','J','K','L',VK_OEM_1,VK_OEM_7,VK_OEM_6};
    const USHORT ascan[] = {0x1E,0x1F,0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x2B};
    for (int i = 0; i < 12; ++i) AddKey(arow[i], avk[i], ascan[i], false, 1.8f + static_cast<float>(i), 3);

    AddKey(L"MAIUSC S", VK_LSHIFT, 0x2A, false, 0, 4, 2.25f); AddKey(L"< >", VK_OEM_102, 0x56, false, 2.25f, 4);
    const wchar_t* zrow[] = {L"Z",L"X",L"C",L"V",L"B",L"N",L"M",L",",L".",L"-"};
    const UINT zvk[] = {'Z','X','C','V','B','N','M',VK_OEM_COMMA,VK_OEM_PERIOD,VK_OEM_2};
    const USHORT zscan[] = {0x2C,0x2D,0x2E,0x2F,0x30,0x31,0x32,0x33,0x34,0x35};
    for (int i = 0; i < 10; ++i) AddKey(zrow[i], zvk[i], zscan[i], false, 3.25f + static_cast<float>(i), 4);
    AddKey(L"MAIUSC D", VK_RSHIFT, 0x36, false, 13.25f, 4, 2.75f);
    AddKey(L"↑", VK_UP, 0x48, true, 17.35f, 4);

    AddKey(L"CTRL S", VK_LCONTROL, 0x1D, false, 0, 5, 1.35f); AddKey(L"WIN S", VK_LWIN, 0x5B, true, 1.35f, 5, 1.25f); AddKey(L"ALT S", VK_LMENU, 0x38, false, 2.6f, 5, 1.25f); AddKey(L"SPAZIO", VK_SPACE, 0x39, false, 3.85f, 5, 6.3f); AddKey(L"ALT D", VK_RMENU, 0x38, true, 10.15f, 5, 1.25f); AddKey(L"WIN D", VK_RWIN, 0x5C, true, 11.4f, 5, 1.25f); AddKey(L"MENU", VK_APPS, 0x5D, true, 12.65f, 5, 1.25f); AddKey(L"CTRL D", VK_RCONTROL, 0x1D, true, 13.9f, 5, 1.35f);
    AddKey(L"←", VK_LEFT, 0x4B, true, 16.2f, 5); AddKey(L"↓", VK_DOWN, 0x50, true, 17.35f, 5); AddKey(L"→", VK_RIGHT, 0x4D, true, 18.5f, 5);

    AddKey(L"BLOC NUM", VK_NUMLOCK, 0x45, true, 20.0f, 1); AddKey(L"/", VK_DIVIDE, 0x35, true, 21.05f, 1); AddKey(L"*", VK_MULTIPLY, 0x37, false, 22.1f, 1); AddKey(L"-", VK_SUBTRACT, 0x4A, false, 23.15f, 1);
    const wchar_t* pad[] = {L"7",L"8",L"9",L"+",L"4",L"5",L"6",L"1",L"2",L"3",L"INVIO",L"0",L","};
    const UINT pvk[] = {VK_NUMPAD7,VK_NUMPAD8,VK_NUMPAD9,VK_ADD,VK_NUMPAD4,VK_NUMPAD5,VK_NUMPAD6,VK_NUMPAD1,VK_NUMPAD2,VK_NUMPAD3,VK_RETURN,VK_NUMPAD0,VK_DECIMAL};
    const USHORT pscan[] = {0x47,0x48,0x49,0x4E,0x4B,0x4C,0x4D,0x4F,0x50,0x51,0x1C,0x52,0x53};
    float px[] = {20,21.05f,22.1f,23.15f,20,21.05f,22.1f,20,21.05f,22.1f,23.15f,20,22.1f};
    float py[] = {2,2,2,2,3,3,3,4,4,4,4,5,5};
    for (int i = 0; i < 13; ++i) AddKey(pad[i], pvk[i], pscan[i], i == 10, px[i], py[i], (i == 11) ? 2.05f : 1.0f);

    const wchar_t* media[] = {L"VOL−",L"VOL+",L"MUTO",L"PLAY",L"STOP",L"PREC",L"SUCC",L"MAIL",L"BROWSER",L"SOSP."};
    const UINT mvk[] = {VK_VOLUME_DOWN,VK_VOLUME_UP,VK_VOLUME_MUTE,VK_MEDIA_PLAY_PAUSE,VK_MEDIA_STOP,VK_MEDIA_PREV_TRACK,VK_MEDIA_NEXT_TRACK,VK_LAUNCH_MAIL,VK_BROWSER_HOME,VK_SLEEP};
    for (int i = 0; i < 10; ++i) AddKey(media[i], mvk[i], 0, false, static_cast<float>(i) * 1.6f, 6.25f, 1.45f);
}

void AddLog(const wchar_t* device, const wchar_t* control, const wchar_t* state) {
    wchar_t item[220]{};
    const ULONGLONG elapsed = GetTickCount64() - g.started;
    swprintf_s(item, L"%02llu:%02llu.%03llu  %ls  %ls  %ls", elapsed / 3600000ULL, (elapsed / 60000ULL) % 60ULL, (elapsed / 1000ULL) % 60ULL, device, control, state);
    g.log.emplace_front(item);
    if (g.log.size() > kMaxLogEntries) g.log.pop_back();
}

UINT NormalizedVk(const RAWKEYBOARD& key) {
    const bool e0 = (key.Flags & RI_KEY_E0) != 0;
    if (key.VKey == VK_SHIFT) return MapVirtualKeyW(key.MakeCode, MAPVK_VSC_TO_VK_EX);
    if (key.VKey == VK_CONTROL) return e0 ? VK_RCONTROL : VK_LCONTROL;
    if (key.VKey == VK_MENU) return e0 ? VK_RMENU : VK_LMENU;
    return key.VKey;
}

Key* FindKey(UINT vk, USHORT scan, bool extended, bool e1) {
    for (Key& key : g.keys) {
        if (key.scan != 0 && key.scan == scan && (key.extended == extended || (e1 && vk == VK_PAUSE))) return &key;
    }
    for (Key& key : g.keys) if (key.vk == vk && key.scan == 0) return &key;
    return nullptr;
}

const wchar_t* MouseName(int index) { static const wchar_t* names[] = {L"SINISTRO",L"DESTRO",L"CENTRALE",L"X1",L"X2"}; return names[index]; }

void ClearPressed() {
    for (Key& key : g.keys) key.down = false;
    for (bool& button : g.mouseButtons) button = false;
    InvalidateRect(g.window, nullptr, FALSE);
}

void OnKeyboard(const RAWKEYBOARD& raw) {
    if (raw.MakeCode == KEYBOARD_OVERRUN_MAKE_CODE || raw.VKey == 0 || raw.VKey == 0xFF) return;
    const bool up = (raw.Flags & RI_KEY_BREAK) != 0;
    const bool extended = (raw.Flags & RI_KEY_E0) != 0;
    const bool e1 = (raw.Flags & RI_KEY_E1) != 0;
    const UINT vk = NormalizedVk(raw);
    USHORT scan = raw.MakeCode;
    if (scan == 0) scan = static_cast<USHORT>(MapVirtualKeyW(vk, MAPVK_VK_TO_VSC_EX) & 0xFFU);
    Key* key = FindKey(vk, scan, extended, e1);
    wchar_t unknown[64]{};
    const wchar_t* name = nullptr;
    if (key) {
        name = key->label;
        if (!up && key->down) return; // Do not turn typematic repeats into log spam.
        key->down = !up;
    } else {
        swprintf_s(unknown, L"VK 0x%02X / SC %ls%02X", vk, (raw.Flags & RI_KEY_E1) ? L"E1 " : extended ? L"E0 " : L"", scan);
        name = unknown;
    }
    AddLog(L"TASTIERA", name, up ? L"rilasciato" : L"premuto");
    InvalidateRect(g.window, nullptr, FALSE);
}

void MouseTransition(int index, bool down) {
    if (g.mouseButtons[index] == down) return;
    g.mouseButtons[index] = down;
    AddLog(L"MOUSE", MouseName(index), down ? L"premuto" : L"rilasciato");
}

void OnMouse(const RAWMOUSE& mouse) {
    const USHORT f = mouse.usButtonFlags;
    if (f & RI_MOUSE_LEFT_BUTTON_DOWN) MouseTransition(0, true);
    if (f & RI_MOUSE_LEFT_BUTTON_UP) MouseTransition(0, false);
    if (f & RI_MOUSE_RIGHT_BUTTON_DOWN) MouseTransition(1, true);
    if (f & RI_MOUSE_RIGHT_BUTTON_UP) MouseTransition(1, false);
    if (f & RI_MOUSE_MIDDLE_BUTTON_DOWN) MouseTransition(2, true);
    if (f & RI_MOUSE_MIDDLE_BUTTON_UP) MouseTransition(2, false);
    if (f & RI_MOUSE_BUTTON_4_DOWN) MouseTransition(3, true);
    if (f & RI_MOUSE_BUTTON_4_UP) MouseTransition(3, false);
    if (f & RI_MOUSE_BUTTON_5_DOWN) MouseTransition(4, true);
    if (f & RI_MOUSE_BUTTON_5_UP) MouseTransition(4, false);
    if (f & RI_MOUSE_WHEEL) { const int delta = static_cast<SHORT>(mouse.usButtonData); g.wheelV += delta; g.wheelWhen = GetTickCount64(); wchar_t s[32]{}; swprintf_s(s, L"delta %+d", delta); AddLog(L"MOUSE", L"RUOTA V", s); }
    if (f & RI_MOUSE_HWHEEL) { const int delta = static_cast<SHORT>(mouse.usButtonData); g.wheelH += delta; g.wheelWhen = GetTickCount64(); wchar_t s[32]{}; swprintf_s(s, L"delta %+d", delta); AddLog(L"MOUSE", L"RUOTA O", s); }
    if ((mouse.usFlags & MOUSE_MOVE_ABSOLUTE) != 0) {
        const bool virtualDesktop = (mouse.usFlags & MOUSE_VIRTUAL_DESKTOP) != 0;
        const int left = virtualDesktop ? GetSystemMetrics(SM_XVIRTUALSCREEN) : 0;
        const int top = virtualDesktop ? GetSystemMetrics(SM_YVIRTUALSCREEN) : 0;
        const int width = GetSystemMetrics(virtualDesktop ? SM_CXVIRTUALSCREEN : SM_CXSCREEN);
        const int height = GetSystemMetrics(virtualDesktop ? SM_CYVIRTUALSCREEN : SM_CYSCREEN);
        const LONG rawX = mouse.lLastX < 0 ? 0 : mouse.lLastX > USHRT_MAX ? USHRT_MAX : mouse.lLastX;
        const LONG rawY = mouse.lLastY < 0 ? 0 : mouse.lLastY > USHRT_MAX ? USHRT_MAX : mouse.lLastY;
        g.absoluteMouseX = left + static_cast<int>((static_cast<LONGLONG>(rawX) * (width > 1 ? width - 1 : 0)) / USHRT_MAX);
        g.absoluteMouseY = top + static_cast<int>((static_cast<LONGLONG>(rawY) * (height > 1 ? height - 1 : 0)) / USHRT_MAX);
        g.hasAbsoluteMouse = true;
        g.motionWhen = GetTickCount64();
    } else if (mouse.lLastX != 0 || mouse.lLastY != 0) {
        g.mouseX += mouse.lLastX; g.mouseY += mouse.lLastY; g.motionWhen = GetTickCount64();
        g.trail[g.trailHead++ % 48] = {mouse.lLastX, mouse.lLastY, g.motionWhen};
    }
    InvalidateRect(g.window, nullptr, FALSE);
}

void OnRawInput(LPARAM input) {
    if (!g.active || GetForegroundWindow() != g.window) return;
    UINT bytes = 0;
    if (GetRawInputData(reinterpret_cast<HRAWINPUT>(input), RID_INPUT, nullptr, &bytes, sizeof(RAWINPUTHEADER)) != 0 || bytes < sizeof(RAWINPUTHEADER) || bytes > kMaxInputBytes) return;
    std::vector<BYTE> buffer(bytes);
    UINT copied = bytes;
    if (GetRawInputData(reinterpret_cast<HRAWINPUT>(input), RID_INPUT, buffer.data(), &copied, sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1) || copied != bytes) return;
    const RAWINPUT* raw = reinterpret_cast<const RAWINPUT*>(buffer.data());
    if (raw->header.dwSize > bytes || raw->header.dwSize < sizeof(RAWINPUTHEADER)) return;
    if (raw->header.dwType == RIM_TYPEKEYBOARD && bytes >= sizeof(RAWINPUTHEADER) + sizeof(RAWKEYBOARD)) OnKeyboard(raw->data.keyboard);
    if (raw->header.dwType == RIM_TYPEMOUSE && bytes >= sizeof(RAWINPUTHEADER) + sizeof(RAWMOUSE)) OnMouse(raw->data.mouse);
}

void Fill(HDC dc, const RECT& r, COLORREF color) { HBRUSH brush = CreateSolidBrush(color); FillRect(dc, &r, brush); DeleteObject(brush); }
void Frame(HDC dc, const RECT& r, COLORREF color, int width = 1) { HPEN pen = CreatePen(PS_SOLID, width, color); HGDIOBJ old = SelectObject(dc, pen); HBRUSH hollow = static_cast<HBRUSH>(GetStockObject(HOLLOW_BRUSH)); HGDIOBJ oldBrush = SelectObject(dc, hollow); Rectangle(dc, r.left, r.top, r.right, r.bottom); SelectObject(dc, oldBrush); SelectObject(dc, old); DeleteObject(pen); }
void Text(HDC dc, const RECT& r, const wchar_t* value, HFONT font, COLORREF color, UINT flags = DT_LEFT | DT_VCENTER | DT_SINGLELINE) { SetTextColor(dc, color); SetBkMode(dc, TRANSPARENT); HGDIOBJ old = SelectObject(dc, font); DrawTextW(dc, value, -1, const_cast<RECT*>(&r), flags); SelectObject(dc, old); }
HFONT Font(int pixels, int weight = FW_NORMAL) { return CreateFontW(-pixels, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"); }

UINT WindowDpi(HWND hwnd) {
    using GetDpiForWindowProc = UINT(WINAPI*)(HWND);
    static GetDpiForWindowProc getDpiForWindow = nullptr;
    static bool resolved = false;
    if (!resolved) {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        FARPROC procedure = user32 ? GetProcAddress(user32, "GetDpiForWindow") : nullptr;
        getDpiForWindow = procedure ? std::bit_cast<GetDpiForWindowProc>(procedure) : nullptr;
        resolved = true;
    }
    if (getDpiForWindow) return getDpiForWindow(hwnd);
    HDC dc = GetDC(hwnd);
    const int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
    if (dc) ReleaseDC(hwnd, dc);
    return dpi > 0 ? static_cast<UINT>(dpi) : 96U;
}

void DrawKeyboard(HDC dc, RECT area, HFONT small) {
    const float sx = static_cast<float>(area.right - area.left) / 24.2f;
    const float sy = static_cast<float>(area.bottom - area.top) / 7.45f;
    for (const Key& key : g.keys) {
        RECT r{area.left + static_cast<int>(key.x * sx) + 2, area.top + static_cast<int>(key.y * sy) + 2, area.left + static_cast<int>((key.x + key.w) * sx) - 2, area.top + static_cast<int>((key.y + .86f) * sy) - 2};
        Fill(dc, r, key.down ? RGB(34, 114, 76) : RGB(40, 43, 48)); Frame(dc, r, key.down ? RGB(139, 237, 169) : RGB(95, 101, 110), key.down ? 2 : 1);
        Text(dc, r, key.label, small, key.down ? RGB(242, 255, 246) : RGB(224, 228, 232), DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        if (key.down) { RECT mark{r.left + 5, r.top + 5, r.left + 9, r.top + 9}; Fill(dc, mark, RGB(220, 255, 229)); }
    }
}

void DrawMouse(HDC dc, RECT area, HFONT normal, HFONT small) {
    const COLORREF fg = RGB(229, 233, 237), muted = RGB(158, 166, 174), amber = RGB(245, 180, 65);
    const int w = area.right - area.left, h = area.bottom - area.top;
    const int cx = area.left + w / 2, top = area.top + 48, mw = w * 2 / 3, mh = h / 2 - 5;
    RECT body{cx - mw / 2, top, cx + mw / 2, top + mh}; Fill(dc, body, RGB(38, 41, 46)); Frame(dc, body, RGB(115, 121, 130), 2);
    RECT left{body.left + 7, body.top + 7, cx - 3, body.top + mh / 2}; RECT right{cx + 3, body.top + 7, body.right - 7, body.top + mh / 2}; RECT middle{cx - 18, body.top + 7, cx + 18, body.top + mh / 2};
    RECT buttons[] = {left,right,middle,{body.left + 10, body.bottom - 46, body.left + 50, body.bottom - 12},{body.right - 50, body.bottom - 46, body.right - 10, body.bottom - 12}};
    for (int i = 0; i < 5; ++i) { Fill(dc, buttons[i], g.mouseButtons[i] ? RGB(34, 114, 76) : RGB(53, 57, 63)); Frame(dc, buttons[i], g.mouseButtons[i] ? RGB(139, 237, 169) : RGB(107, 113, 122), g.mouseButtons[i] ? 2 : 1); Text(dc, buttons[i], MouseName(i), small, fg, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
    wchar_t value[100]{}; RECT line{area.left + 12, top + mh + 16, area.right - 12, top + mh + 40}; swprintf_s(value, L"Movimento relativo: X %+d   Y %+d", g.mouseX, g.mouseY); Text(dc, line, value, normal, (GetTickCount64()-g.motionWhen < 500) ? amber : muted);
    line.top += 30; line.bottom += 30; swprintf_s(value, L"Ruota verticale: %+d   orizzontale: %+d", g.wheelV, g.wheelH); Text(dc, line, value, normal, (GetTickCount64()-g.wheelWhen < 700) ? amber : muted);
    if (g.hasAbsoluteMouse) { line.top += 30; line.bottom += 30; swprintf_s(value, L"Posizione assoluta: X %d   Y %d", g.absoluteMouseX, g.absoluteMouseY); Text(dc, line, value, normal, (GetTickCount64()-g.motionWhen < 500) ? amber : muted); }
    const int cy = area.bottom - 42; HPEN pen = CreatePen(PS_SOLID, 1, amber); HGDIOBJ old = SelectObject(dc, pen); int tx = cx, ty = cy; for (unsigned n = 0; n < 48; ++n) { const TrailPoint& p = g.trail[(g.trailHead + n) % 48]; if (!p.when || GetTickCount64() - p.when > 1800) continue; MoveToEx(dc, tx, ty, nullptr); tx += p.x * 2; ty += p.y * 2; LineTo(dc, tx, ty); } SelectObject(dc, old); DeleteObject(pen);
}

void DrawLog(HDC dc, RECT area, HFONT normal, HFONT small) {
    const COLORREF fg = RGB(229, 233, 237), muted = RGB(158, 166, 174);
    RECT title{area.left + 12, area.top + 8, area.right - 150, area.top + 34}; Text(dc, title, L"EVENTI RECENTI", normal, fg);
    g.clearButton = {area.right - 142, area.top + 7, area.right - 10, area.top + 35}; Fill(dc, g.clearButton, RGB(58, 62, 68)); Frame(dc, g.clearButton, RGB(132, 139, 148)); Text(dc, g.clearButton, L"PULISCI LOG", small, fg, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    const int lineHeight = 19; int y = area.top + 42; const int maxLines = (area.bottom - y - 6) / lineHeight;
    for (int i = 0; i < maxLines; ++i) { RECT line{area.left + 12, y + i * lineHeight, area.right - 12, y + (i + 1) * lineHeight}; if (static_cast<size_t>(i) < g.log.size()) Text(dc, line, g.log[i].c_str(), small, fg); else if (i == 0) Text(dc, line, L"In attesa di input…", small, muted); }
}

void Paint(HWND hwnd) {
    PAINTSTRUCT ps{}; HDC paint = BeginPaint(hwnd, &ps); RECT client{}; GetClientRect(hwnd, &client);
    HDC dc = CreateCompatibleDC(paint); HBITMAP bitmap = CreateCompatibleBitmap(paint, client.right, client.bottom); HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    Fill(dc, client, RGB(25, 27, 31)); const int width = client.right, height = client.bottom;
    const int dpi = static_cast<int>(WindowDpi(hwnd));
    HFONT title = Font(MulDiv(24, dpi, 96), FW_SEMIBOLD), normal = Font(MulDiv(16, dpi, 96)), small = Font(MulDiv(13, dpi, 96));
    RECT heading{24, 16, width - 24, 48}; Text(dc, heading, L"InputCheck — verifica tastiera e mouse", title, RGB(240, 243, 245));
    RECT status{24, 52, width - 24, 76}; Text(dc, status, g.active ? L"● ATTIVO — acquisizione solo in primo piano" : L"○ INATTIVO — fai clic qui per riprendere", normal, g.active ? RGB(139, 237, 169) : RGB(245, 180, 65));
    const int top = 86, logTop = height - 190, split = width * 72 / 100;
    RECT keyboard{20, top, split - 8, logTop - 10}; RECT mouse{split + 8, top, width - 20, logTop - 10}; Fill(dc, keyboard, RGB(31, 34, 39)); Fill(dc, mouse, RGB(31, 34, 39)); Frame(dc, keyboard, RGB(70, 75, 82)); Frame(dc, mouse, RGB(70, 75, 82));
    RECT kt{keyboard.left + 10, keyboard.top + 6, keyboard.right - 10, keyboard.top + 30}; Text(dc, kt, L"TASTIERA ISO + TASTI WINDOWS ESPOSTI", normal, RGB(198, 204, 210)); keyboard.top += 34; DrawKeyboard(dc, keyboard, small);
    RECT mt{mouse.left + 10, mouse.top + 6, mouse.right - 10, mouse.top + 30}; Text(dc, mt, L"MOUSE", normal, RGB(198, 204, 210)); mouse.top += 34; DrawMouse(dc, mouse, normal, small);
    RECT log{20, logTop, width - 20, height - 35}; Fill(dc, log, RGB(31, 34, 39)); Frame(dc, log, RGB(70, 75, 82)); DrawLog(dc, log, normal, small);
    RECT note{24, height - 29, width - 24, height - 7}; Text(dc, note, L"Nota: Fn e alcuni tasti OEM gestiti solo dal firmware potrebbero non essere osservabili da Windows.", small, RGB(158, 166, 174));
    BitBlt(paint, 0, 0, width, height, dc, 0, 0, SRCCOPY); SelectObject(dc, oldBitmap); DeleteObject(bitmap); DeleteDC(dc); DeleteObject(title); DeleteObject(normal); DeleteObject(small); EndPaint(hwnd, &ps);
}

void RegisterInput(HWND hwnd) {
    RAWINPUTDEVICE devices[2]{};
    devices[0].usUsagePage = 0x01; devices[0].usUsage = 0x06; devices[0].hwndTarget = hwnd;
    devices[1].usUsagePage = 0x01; devices[1].usUsage = 0x02; devices[1].hwndTarget = hwnd;
    if (!RegisterRawInputDevices(devices, 2, sizeof(RAWINPUTDEVICE))) MessageBoxW(hwnd, L"Impossibile registrare l'input raw. Controlla Windows e riprova.", L"InputCheck", MB_ICONERROR | MB_OK);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: g.window = hwnd; g.started = GetTickCount64(); BuildKeyboard(); RegisterInput(hwnd); SetTimer(hwnd, kPaintTimer, 100, nullptr); return 0;
    case WM_INPUT: OnRawInput(lParam); return DefWindowProcW(hwnd, message, wParam, lParam);
    case WM_ACTIVATE: g.active = LOWORD(wParam) != WA_INACTIVE; if (!g.active) ClearPressed(); InvalidateRect(hwnd, nullptr, FALSE); return 0;
    case WM_KILLFOCUS: g.active = false; ClearPressed(); return 0;
    case WM_SETFOCUS: g.active = true; InvalidateRect(hwnd, nullptr, FALSE); return 0;
    case WM_TIMER: InvalidateRect(hwnd, nullptr, FALSE); return 0;
    case WM_KEYDOWN: if (wParam == 'L' && (GetKeyState(VK_CONTROL) & 0x8000)) { g.log.clear(); InvalidateRect(hwnd, nullptr, FALSE); return 0; } if (wParam == VK_ESCAPE) return 0; break;
    case WM_LBUTTONUP: {
        POINT point{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        if (PtInRect(&g.clearButton, point)) { g.log.clear(); InvalidateRect(hwnd, nullptr, FALSE); }
        return 0;
    }
    case WM_GETMINMAXINFO: {
        auto* info = reinterpret_cast<MINMAXINFO*>(lParam);
        const int dpi = static_cast<int>(WindowDpi(hwnd));
        info->ptMinTrackSize = {MulDiv(1180, dpi, 96), MulDiv(720, dpi, 96)};
        return 0;
    }
    case WM_PAINT: Paint(hwnd); return 0;
    case WM_DESTROY: KillTimer(hwnd, kPaintTimer); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}
} // namespace

int APIENTRY wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.hInstance = instance; wc.hCursor = LoadCursorW(nullptr, IDC_ARROW); wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)); wc.lpfnWndProc = WindowProc; wc.lpszClassName = kClassName; wc.style = CS_HREDRAW | CS_VREDRAW;
    if (!RegisterClassExW(&wc)) return 1;
    HWND window = CreateWindowExW(0, kClassName, L"InputCheck", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1360, 850, nullptr, nullptr, instance, nullptr);
    if (!window) return 1;
    ShowWindow(window, show); UpdateWindow(window);
    MSG msg{}; while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return static_cast<int>(msg.wParam);
}
