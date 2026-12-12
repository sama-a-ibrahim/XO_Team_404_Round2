#pragma once
#include "GUI_Draw_Utils.h"
#include "Game_Session.h"

enum class Screen { Welcome, Menu, Setup, Game, Settings };

// أرقام تعريف لكل حاجة قابلة للضغط
enum : int {
    ID_NONE = -1,
    BTN_PLAY = 1, BTN_SETTINGS, BTN_BACK, BTN_START, BTN_RESTART, BTN_MENU,
    BTN_THEME0, BTN_THEME1, BTN_SOUND, BTN_INTRO_GO, BTN_INTRO_CLOSE, BTN_SYM_X, BTN_SYM_O,
    SEG_BASE = 100,   // + player*10 + type
    CARD_BASE = 200,  // + game index
    CELL_BASE = 1000  // + row*cols + col
};
struct Hit { G::RectF r; int id; };   // مستطيل قابل للضغط + رقمه

struct App {
    Screen screen = Screen::Welcome;
    int themeIdx = 0;
    float scale = 1.f, offX = 0.f, offY = 0.f;
    int selGame = -1;             // اللعبة اللي اتضغط عليها في المنيو
    bool introOpen = false;       // نافذة المقدمة ظاهرة؟
    PlayerSetup ps[2];            // اختيارات اللاعبين (اسم / نوع / رمز)
    HWND edit[2] = { nullptr, nullptr };   // خانتين كتابة الاسم (Win32 حقيقية)
    HFONT editFont = nullptr;
    HBRUSH editBrush = nullptr;
    int editFontPx = 0;
    std::unique_ptr<GameSession> session;   // اللعبة الشغالة دلوقتي
    int score[2] = { 0, 0 };               // سكور اللاعبين
    int draws = 0;                         // عدد التعادلات
    int round = 1;                         // رقم الجولة
    bool scored = false;                   // السكور اتحسب للجولة دي؟
    bool sound = true;                     // الصوت شغال؟ (هنتحكم فيه من Settings)
    int hover = ID_NONE;          // العنصر اللي الماوس فوقه
    std::vector<Hit> hits;        // كل العناصر القابلة للضغط في الشاشة الحالية
};
static App A;
static const Theme& TH() { return THEMES[A.themeIdx]; }

static void card(G::Graphics& g, G::RectF r, float rad, bool highlighted) {
    const Theme& t = TH();
    gradRR(g, r, rad, C(t.accent2, 70), C(t.card, 235));
    strokeRR(g, r, rad, C(highlighted ? t.accent : t.line, highlighted ? 230 : 130), highlighted ? 2.f : 1.5f);
}

enum BtnStyle { S_HOT, S_GHOST };

static void button(G::Graphics& g, int id, G::RectF r, const std::wstring& label, BtnStyle st, float fs = 18) {
    const Theme& t = TH();
    bool hv = (A.hover == id);
    A.hits.push_back({ r, id });                  // سجّل الزرار علشان الضغط
    G::RectF rr = r;
    if (hv) { rr.X -= 2; rr.Y -= 2; rr.Width += 4; rr.Height += 4; }   // يكبر شوية لما الماوس فوقه
    float rad = rr.Height / 2;
    if (st == BtnStyle::S_HOT) {
        glowRR(g, rr, rad, C(t.hot2, hv ? 200 : 120), 3);
        gradRR(g, rr, rad, C(t.hot1), C(t.hot2), true);
        strokeRR(g, rr, rad, C(0xFFFFFF, 70), 1.5f);
        if (hv) { G::SolidBrush b(C(0xFFFFFF, 30)); fillRR(g, rr, rad, &b); }
        text(g, label, fs, true, C(0xFFFFFF), rr);
    } else {
        G::SolidBrush b(C(t.accent2, hv ? 80 : 40)); fillRR(g, rr, rad, &b);
        strokeRR(g, rr, rad, C(t.accent, hv ? 255 : 170), 1.6f);
        text(g, label, fs, true, C(0xFFFFFF), rr);
    }
}
static void roundIconButton(G::Graphics& g, int id, G::RectF r) {   // زرار الرجوع (السهم)
    const Theme& t = TH();
    bool hv = (A.hover == id);
    A.hits.push_back({ r, id });
    G::SolidBrush b(C(t.accent2, hv ? 90 : 45));
    g.FillEllipse(&b, r);
    G::Pen ring(C(t.accent2, hv ? 255 : 170), 1.6f); g.DrawEllipse(&ring, r);
    G::Pen p(C(0xFFFFFF), 3.f); p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound); p.SetLineJoin(G::LineJoinRound);
    float cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2;
    G::PointF pts[3] = { {cx + 4, cy - 9}, {cx - 5, cy}, {cx + 4, cy + 9} };
    g.DrawLines(&p, pts, 3);
}
// اللوجو: X أبيض + O متدرج + مدار وردي حواليهم
static void drawLogo(G::Graphics& g, float cx, float cy, float k) {
    const Theme& t = TH();
    G::GraphicsState st = g.Save();
    g.TranslateTransform(cx - 150 * k, cy - 75 * k);
    g.ScaleTransform(k, k);
    {   // المدار
        G::GraphicsState s2 = g.Save();
        g.TranslateTransform(150, 80); g.RotateTransform(-12);
        G::Pen orb(C(t.glow, 170), 2.f); g.DrawEllipse(&orb, -142.f, -46.f, 284.f, 92.f);
        g.Restore(s2);
    }
    G::LinearGradientBrush lx(G::RectF(32, 32, 86, 86), C(0xFFFFFF), C(0xC4B5FD), G::LinearGradientModeForwardDiagonal);
    G::Pen px(&lx, 30); px.SetStartCap(G::LineCapRound); px.SetEndCap(G::LineCapRound);
    g.DrawLine(&px, 32.f, 32.f, 118.f, 118.f); g.DrawLine(&px, 118.f, 32.f, 32.f, 118.f);
    G::LinearGradientBrush lo(G::RectF(168, 29, 92, 92), C(t.hot1), C(t.hot2), G::LinearGradientModeForwardDiagonal);
    G::Pen po(&lo, 30); g.DrawEllipse(&po, 168.f, 29.f, 92.f, 92.f);
    g.Restore(st);
}