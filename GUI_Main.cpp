#include "GUI_Screens.h"

#include <mmsystem.h>
#include <vector>
#include <cmath>
#pragma comment(lib, "winmm.lib")

#include <dwmapi.h>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_CAPTION_COLOR
#define DWMWA_CAPTION_COLOR 35
#endif
#ifndef DWMWA_TEXT_COLOR
#define DWMWA_TEXT_COLOR 36
#endif

#define IDI_APPICON 101

static int hitTest(float px, float py) {
    float vx = (px - A.offX) / A.scale, vy = (py - A.offY) / A.scale;
    for (int i = (int)A.hits.size() - 1; i >= 0; --i)
        if (A.hits[i].r.Contains(vx, vy)) return A.hits[i].id;
    return ID_NONE;
}
// ============================================================================
//  منطق الجولة والسكور

// بتبني ملف WAV صغير في الذاكرة مرة واحدة بس (نغمات صاعدة كأنها فانفير)
static const std::vector<unsigned char>& winSoundWav() {
    static std::vector<unsigned char> wav;
    if (!wav.empty()) return wav;

    const int SR = 22050;
    struct Note { double freq; int ms; };
    const Note notes[] = {
        {523.25, 110}, {659.25, 110}, {783.99, 110},
        {1046.50, 110}, {783.99, 90}, {1046.50, 450}
    };

    std::vector<short> pcm;
    for (const Note& n : notes) {
        int len = SR * n.ms / 1000;
        for (int i = 0; i < len; ++i) {
            double t = (double)i / SR;
            double attack = (i < 110) ? i / 110.0 : 1.0;           // بداية ناعمة
            double decay  = std::pow(1.0 - (double)i / len, 0.7);   // نهاية بتخفت
            double s = std::sin(2 * 3.14159265358979 * n.freq * t)
                     + 0.35 * std::sin(2 * 3.14159265358979 * n.freq * 2 * t);  // هارمونك للتحلية
            pcm.push_back((short)(s * attack * decay * 9000));
        }
    }

    auto put32 = [&](unsigned v) { for (int i = 0; i < 4; ++i) wav.push_back((v >> (8 * i)) & 255); };
    auto put16 = [&](unsigned v) { for (int i = 0; i < 2; ++i) wav.push_back((v >> (8 * i)) & 255); };
    auto putS  = [&](const char* s) { for (int i = 0; i < 4; ++i) wav.push_back((unsigned char)s[i]); };

    unsigned dataBytes = (unsigned)pcm.size() * 2;
    putS("RIFF"); put32(36 + dataBytes); putS("WAVE");
    putS("fmt "); put32(16); put16(1); put16(1); put32(SR); put32(SR * 2); put16(2); put16(16);
    putS("data"); put32(dataBytes);
    for (short s : pcm) put16((unsigned short)s);
    return wav;
}

static void beep(bool win) {
    if (!A.sound) return;
    if (win) PlaySoundW(L"win.wav", nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    else     MessageBeep(MB_OK);
}
static void loseSound() {
    if (!A.sound) return;
    PlaySoundW(L"lose.wav", nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
}
// بتبني لعبة جديدة من اختيارات الإعداد (بتنادي دالة الإنشاء بتاعة اللعبة من Games.h)
static void startRound() {
    const GameInfo& gi = all_games()[A.selGame];
    A.session = gi.create(A.ps[0], A.ps[1]);
    A.scored = false;
}

// بتتنادى بعد كل حركة: لو اللعبة خلصت نحسب السكور مرة واحدة بس
static void afterMove() {
    if (!A.session) return;
    if (A.session->is_over() && !A.scored) {
        A.scored = true;
        int w = A.session->winner_index();
        if (w < 0) {
            A.draws++;
            beep(false);                                   // تعادل
        } else {
            A.score[w]++;
            bool anyHuman = A.ps[0].type == bgf::PlayerType::HUMAN ||
                            A.ps[1].type == bgf::PlayerType::HUMAN;
            if (A.ps[w].type == bgf::PlayerType::HUMAN) beep(true);   // human كسب: احتفال
            else if (anyHuman) loseSound();                           // الكمبيوتر كسب: حزين
            else beep(false);                                         // كمبيوتر ضد كمبيوتر
        }
    } else {
        beep(false);   // حركة عادية
    }
}
static void layoutEdits() {
    bool show = (A.screen == Screen::Setup) && !A.introOpen;
    int px = std::max(12, (int)(18 * A.scale));
    if (px != A.editFontPx || !A.editFont) {
        if (A.editFont) DeleteObject(A.editFont);
        A.editFont = CreateFontW(-px, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                 CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        A.editFontPx = px;
        for (int i = 0; i < 2; ++i) SendMessageW(A.edit[i], WM_SETFONT, (WPARAM)A.editFont, TRUE);
    }
    for (int i = 0; i < 2; ++i) {
        float fx = setupCardX(i) + 24 + 16, fy = CARD_Y + 92 + 11, fw = 312 - 32, fh = 24;
        MoveWindow(A.edit[i], (int)(A.offX + fx * A.scale), (int)(A.offY + fy * A.scale),
                   (int)(fw * A.scale), (int)(fh * A.scale + 4), TRUE);
        ShowWindow(A.edit[i], show ? SW_SHOW : SW_HIDE);
    }
}
static COLORREF themeRGB(unsigned c) { return RGB((c >> 16) & 255, (c >> 8) & 255, c & 255); }

static void refreshEditBrush() {
    if (A.editBrush) DeleteObject(A.editBrush);
    A.editBrush = CreateSolidBrush(themeRGB(TH().field));
}

// بتلوّن شريط العنوان حسب الثيم الحالي (ويندوز 11)
static void applyTitleBar(HWND hwnd) {
    COLORREF cap = themeRGB(TH().bg1);
    COLORREF txt = themeRGB(TH().text);
    BOOL dark = (A.themeIdx == 4) ? FALSE : TRUE;     // Swell Club هو الثيم الفاتح
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &cap, sizeof(cap));
    DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &cap, sizeof(cap));
    DwmSetWindowAttribute(hwnd, DWMWA_TEXT_COLOR, &txt, sizeof(txt));
}

// بتجهّز شاشة الإعداد بقيم افتراضية لما نفتحها
static void enterSetup() {
    const GameInfo& gi = all_games()[A.selGame];
    A.ps[0].type = bgf::PlayerType::HUMAN;
    A.ps[1].type = gi.has_ai ? bgf::PlayerType::AI : bgf::PlayerType::RANDOM;
    A.ps[0].symbol = 'X';
    A.ps[1].symbol = 'O';
    for (int i = 0; i < 2; ++i) {
        A.ps[i].name = U(defaultName(i, A.ps[i].type));
        SetWindowTextW(A.edit[i], defaultName(i, A.ps[i].type).c_str());
    }
    A.screen = Screen::Setup;
}

static void onClick(HWND hwnd, int id) {
    if (id == ID_NONE) return;
    switch (id) {
    case BTN_PLAY:        A.screen = Screen::Menu;     break;
    case BTN_SETTINGS:    A.screen = Screen::Settings; break;
    case BTN_BACK:        A.screen = (A.screen == Screen::Setup) ? Screen::Menu : Screen::Welcome; break;
    case BTN_INTRO_CLOSE: A.introOpen = false;         break;
    case BTN_INTRO_GO:    A.introOpen = false; enterSetup(); break;
    case BTN_SYM_X:       A.ps[0].symbol = 'X'; A.ps[1].symbol = 'O'; break;
    case BTN_SYM_O:       A.ps[0].symbol = 'O'; A.ps[1].symbol = 'X'; break;
    case BTN_START: {                                   // نحفظ الأسماء ونبدأ
        for (int i = 0; i < 2; ++i) {
            std::wstring n = readEdit(i);
            if (n.empty()) n = defaultName(i, A.ps[i].type);   // لو سابت الاسم فاضي
            A.ps[i].name = U(n);
        }
        A.ps[1].symbol = (A.ps[0].symbol == 'X') ? 'O' : 'X';
        A.score[0] = A.score[1] = A.draws = 0;     // سكور جديد
        A.round = 1;
        startRound();                              // نبني اللعبة من اختيارات الإعداد
        A.screen = Screen::Game;
        break;
    }
    case BTN_RESTART:                               // "Restart" أو "Next Round"
        if (A.session && A.session->is_over()) A.round++;
        startRound();
        break;

    case BTN_MENU:
        A.session.reset();
        A.screen = Screen::Menu;
        A.dictOpen = false;
        break;
    
    case BTN_THEME0: case BTN_THEME1: case BTN_THEME2: case BTN_THEME3: case BTN_THEME4: case BTN_THEME5:   // تبديل الثيم
        A.themeIdx = id - BTN_THEME0;
        refreshEditBrush();                         // لون خانة الاسم يتبع الثيم
        applyTitleBar(hwnd);
        break;
    case BTN_SOUND:       A.sound = !A.sound;          break;   // تشغيل/إيقاف الصوت

    case BTN_DICT:       A.dictOpen = true; A.dictScroll = 0; A.dictFilter.clear(); break;
    case BTN_DICT_CLOSE: A.dictOpen = false; break;

    default:
        if (id >= CARD_BASE && id < CARD_BASE + 100) {      // كارت لعبة: نفتح المقدمة
            A.selGame = id - CARD_BASE;
            A.introOpen = true;
            }
            else if (id >= SEG_BASE && id < SEG_BASE + 30) {  // اختيار نوع اللاعب
                int pl = (id - SEG_BASE) / 10, ty = (id - SEG_BASE) % 10;
                bgf::PlayerType old = A.ps[pl].type, now = segType(ty);
                if (old != now) {
                    std::wstring cur = readEdit(pl);            // لو الاسم لسه افتراضي نغيّره مع النوع
                    if (cur.empty() || cur == defaultName(pl, old))
                        SetWindowTextW(A.edit[pl], defaultName(pl, now).c_str());
                    A.ps[pl].type = now;
                }
            }

            else if (id >= NUM_BASE && id < NUM_BASE + 10 && A.session) {
                A.session->set_number(id - NUM_BASE);
            }

            else if (id >= CELL_BASE && A.session) {          // خانة في اللوح
                int k = id - CELL_BASE, Cc = A.session->cols();
                if (A.session->human_click(k / Cc, k % Cc))
                    afterMove();
            }
            break;
    }
    A.hover = ID_NONE;
    layoutEdits();
    SetFocus(hwnd);                                         // نشيل المؤشر من خانة الكتابة
    InvalidateRect(hwnd, nullptr, FALSE);
}


static void paintAll(HWND hwnd, HDC hdc) {
    RECT rc; GetClientRect(hwnd, &rc);
    int cw = rc.right, ch = rc.bottom;
    
    if (cw < 1 || ch < 1) return;

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, cw, ch);
    HGDIOBJ old = SelectObject(mem, bmp);
    {
        G::Graphics g(mem);
        g.SetSmoothingMode(G::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(G::TextRenderingHintAntiAlias);

        const Theme& t = TH();

       
        G::LinearGradientBrush bg(G::RectF(0, 0, (float)cw, (float)ch), C(t.bg1), C(t.bg2),
                                  G::LinearGradientModeForwardDiagonal);
        g.FillRectangle(&bg, 0, 0, cw, ch);

    
        auto glow = [&](float x, float y, float rad, unsigned col, int alpha) {
            G::GraphicsPath gp; gp.AddEllipse(x - rad, y - rad, rad * 2, rad * 2);
            G::PathGradientBrush pg(&gp);
            pg.SetCenterColor(C(col, alpha));
            G::Color sur = C(col, 0); INT cnt = 1; pg.SetSurroundColors(&sur, &cnt);
            g.FillPath(&pg, &gp);
        };
        float R = (float)max(cw, ch) * 0.5f;
        bool lightTheme = (A.themeIdx == 4);   // Swell Club
        bool softTheme  = (A.themeIdx == 3);   // Lime Noir
        bool dreamy     = (A.themeIdx == 5);   // Cosmic Lilac
        glow(0, (float)ch, R, t.glow,
            lightTheme ? 90 : softTheme ? 45 : dreamy ? 90 : 130);
        glow((float)cw, 0, R * 0.8f, t.accent,
            lightTheme ? 28 : softTheme ? 12 : dreamy ? 28 : 38);

    
        A.scale = min(cw / VW, ch / VH);
        A.offX = (cw - VW * A.scale) / 2.f;
        A.offY = (ch - VH * A.scale) / 2.f;
        g.TranslateTransform(A.offX, A.offY);
        g.ScaleTransform(A.scale, A.scale);

        G::FontFamily fam(L"Segoe UI");
        G::Font f(&fam, 40, G::FontStyleBold, G::UnitPixel);
        G::StringFormat sf;
        sf.SetAlignment(G::StringAlignmentCenter);
        sf.SetLineAlignment(G::StringAlignmentCenter);
        G::SolidBrush white(C(t.text));

        A.hits.clear();   // كل رسمة بنبدأ بقايمة ضغط فاضية ونملاها وإحنا بنرسم

        switch (A.screen) {                       // نرسم الشاشة الحالية
        case Screen::Welcome:  drawWelcome(g);                    break;
        case Screen::Menu:     drawMenu(g);                      break;
        case Screen::Setup:    drawSetup(g);                     break;
        case Screen::Game:     drawGame(g);                      break;
        case Screen::Settings: drawSettings(g);                  break;
        }
        if (A.introOpen && A.screen == Screen::Menu) drawIntro(g);   // المقدمة فوق المنيو

        if (A.dictOpen && A.screen == Screen::Game) drawDict(g);

    }
    BitBlt(hdc, 0, 0, cw, ch, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
}
static const UINT_PTR TIMER_AI = 1;
static const UINT_PTR TIMER_ANIM = 2;
static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT ps; HDC hdc = BeginPaint(hwnd, &ps);
        paintAll(hwnd, hdc);
        EndPaint(hwnd, &ps);
        static bool first = true;
        if (first) { first = false; layoutEdits(); }   // أول رسمة: نعرف التكبير ونظبط الخانتين
        return 0;
    }
    case WM_CREATE:                            // نعمل خانتين الاسم (مخفيين لحد شاشة الإعداد)
        for (int i = 0; i < 2; ++i) {
            A.edit[i] = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | ES_AUTOHSCROLL | ES_LEFT, 0, 0, 10, 10, hwnd,
                                        (HMENU)(INT_PTR)(2001 + i), GetModuleHandleW(nullptr), nullptr);
            SendMessageW(A.edit[i], EM_SETLIMITTEXT, 20, 0);   // أقصى طول للاسم 20 حرف
        }
        refreshEditBrush();
        SetTimer(hwnd, TIMER_AI, 450, nullptr); 
        SetTimer(hwnd, TIMER_ANIM, 40, nullptr);
        return 0;

    case WM_TIMER:                             // الكمبيوتر (AI / Random) بيلعب هنا
        if (wp == TIMER_ANIM && A.screen == Screen::Welcome)
            InvalidateRect(hwnd, nullptr, FALSE);
    
        if (wp == TIMER_AI && A.screen == Screen::Game && A.session && !A.session->is_over() &&
            !A.session->current_is_human()) {
            if (A.session->step_ai()) afterMove(); 
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;

    case WM_SIZE:
        InvalidateRect(hwnd, nullptr, FALSE);
        PostMessageW(hwnd, WM_APP, 0, 0);      // بعد الرسم نظبط مكان خانتين الاسم
        return 0;

    case WM_APP:
        layoutEdits();
        return 0;

    case WM_CTLCOLOREDIT:{                    // ألوان خانة الكتابة (نص أبيض على خلفية الثيم)
        HDC dc = (HDC)wp;
        SetTextColor(dc, themeRGB(TH().text));
        SetBkColor(dc, themeRGB(TH().field));
        return (LRESULT)A.editBrush;
    }

    case WM_GETMINMAXINFO: {
        RECT r = { 0, 0, 760, 480 };
        AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
        ((MINMAXINFO*)lp)->ptMinTrackSize.x = r.right - r.left;
        ((MINMAXINFO*)lp)->ptMinTrackSize.y = r.bottom - r.top;
        return 0;
    }

    case WM_MOUSEMOVE: {                       // الماوس اتحرك: نحدّث الـ hover
        int id = hitTest((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
        if (id != A.hover) { A.hover = id; InvalidateRect(hwnd, nullptr, FALSE); }
        return 0;
    }

    case WM_SETCURSOR:                         // إيد لما الماوس فوق زرار
        if (LOWORD(lp) == HTCLIENT) {
            if (LOWORD(lp) == HTCLIENT) {
                POINT p; GetCursorPos(&p); ScreenToClient(hwnd, &p);
                HWND child = ChildWindowFromPointEx(hwnd, p, CWP_SKIPINVISIBLE);
                if (child && child != hwnd) break;     // فوق خانة الكتابة: نسيب ويندوز يعرض مؤشر الكتابة
                SetCursor(LoadCursor(nullptr, A.hover != ID_NONE ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
        }
        break;

    case WM_LBUTTONUP:                         // ضغطة
        onClick(hwnd, hitTest((float)(short)LOWORD(lp), (float)(short)HIWORD(lp)));
        return 0;

    case WM_KEYDOWN:      
    
        if (A.dictOpen) {
            if      (wp == VK_ESCAPE) A.dictOpen = false;
            else if (wp == VK_DOWN)   A.dictScroll += 1;
            else if (wp == VK_UP)     A.dictScroll -= 1;
            else if (wp == VK_NEXT)   A.dictScroll += 10;
            else if (wp == VK_PRIOR)  A.dictScroll -= 10;
            if (A.dictScroll < 0) A.dictScroll = 0;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }

        if (A.screen == Screen::Game && A.session && wp >= '1' && wp <= '9') {
            if (auto* ns = dynamic_cast<NumericalSession*>(A.session.get())) {
                ns->set_pending_number((int)(wp - '0'));
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        if (wp == VK_ESCAPE) {
            if (A.introOpen) onClick(hwnd, BTN_INTRO_CLOSE);
            else if (A.screen == Screen::Game) onClick(hwnd, BTN_MENU);
            else if (A.screen != Screen::Welcome) onClick(hwnd, BTN_BACK);
        }
        return 0;

    case WM_CHAR:                              // Word: كتابة حرف

        if (A.dictOpen) {
            if (wp == 8) { if (!A.dictFilter.empty()) A.dictFilter.pop_back(); }
            else if (((wp >= 'a' && wp <= 'z') || (wp >= 'A' && wp <= 'Z')) && A.dictFilter.size() < 3)
                A.dictFilter += (wchar_t)std::toupper((int)wp);
            A.dictScroll = 0;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }

        if (A.screen == Screen::Game && A.session && A.session->key_char((char)wp))
            InvalidateRect(hwnd, nullptr, FALSE);
        return 0;


    case WM_DESTROY:
        KillTimer(hwnd, TIMER_ANIM);
        KillTimer(hwnd, TIMER_AI);
        PostQuitMessage(0);
        if (A.editFont) DeleteObject(A.editFont);
        if (A.editBrush) DeleteObject(A.editBrush);
        return 0;

    case WM_MOUSEWHEEL:
        if (A.dictOpen) {
            A.dictScroll -= (GET_WHEEL_DELTA_WPARAM(wp) / WHEEL_DELTA) * 2;
            if (A.dictScroll < 0) A.dictScroll = 0;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);

}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    G::GdiplusStartupInput gin; ULONG_PTR token = 0;
    G::GdiplusStartup(&token, &gin, nullptr);
    initFonts();

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hIcon = LoadIconW(hInst, MAKEINTRESOURCEW(IDI_APPICON));
    wc.lpszClassName = L"XOHubWindow";
    RegisterClassW(&wc);

    RECT r = { 0, 0, 1100, 680 };
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    HWND hwnd = CreateWindowExW(0, L"XOHubWindow", L"Think Inside the B\U0001D5E2\U0001D5EB",
                                WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                                CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top,
                                nullptr, nullptr, hInst, nullptr);
    applyTitleBar(hwnd);
    ShowWindow(hwnd, nShow);
    UpdateWindow(hwnd);

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    A.session.reset();
    g_fonts.clear();          // لازم نمسح الخطوط قبل ما نقفل GDI+
    g_bodyFam.reset();
    g_headFam.reset();
    for (auto& logo : g_logos) logo.reset();
    G::GdiplusShutdown(token);
    return 0;
}