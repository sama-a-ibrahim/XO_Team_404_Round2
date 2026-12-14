#pragma once
#include "GUI_Draw_Utils.h"
#include "Game_Session.h"

enum class Screen { Welcome, Menu, Setup, Game, Settings };

// أرقام تعريف لكل حاجة قابلة للضغط
enum : int {
    ID_NONE = -1,
    BTN_PLAY = 1, BTN_SETTINGS, BTN_BACK, BTN_START, BTN_RESTART, BTN_MENU,
    BTN_THEME0, BTN_THEME1, BTN_THEME2, BTN_THEME3, BTN_THEME4, BTN_THEME5, BTN_SOUND, BTN_INTRO_GO, BTN_INTRO_CLOSE, BTN_SYM_X, BTN_SYM_O, BTN_DICT, BTN_DICT_CLOSE,
    SEG_BASE = 100,   // + player*10 + type
    CARD_BASE = 200,  // + game index
    NUM_BASE = 400,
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
    bool dictOpen = false;          // نافذة الكلمات مفتوحة؟
    int dictScroll = 0;             // السكرول (بالصفوف)
    std::wstring dictFilter;        // فلتر الكتابة
    std::vector<Hit> hits;        // كل العناصر القابلة للضغط في الشاشة الحالية
};
static App A;
static const Theme& TH() { return THEMES[A.themeIdx]; }

static void card(G::Graphics& g, G::RectF r, float rad, bool highlighted) {
    const Theme& t = TH();
    bool light = (A.themeIdx == 4);
    gradRR(g, r, rad, light ? C(0xFFE3B8, 255) : C(t.accent2, 70), C(t.card, 235));
    strokeRR(g, r, rad, C(highlighted ? t.accent : t.line, highlighted ? 255 : (light ? 200 : 130)), highlighted ? 2.5f : (light ? 2.f : 1.5f));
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
        text(g, label, fs, true, C(t.onHot), rr);
    }
    else {
        G::SolidBrush b(C(t.accent2, hv ? 80 : 40)); fillRR(g, rr, rad, &b);
        strokeRR(g, rr, rad, C(t.accent, hv ? 255 : 170), 1.6f);
        text(g, label, fs, true, C(0xFFFFFF), rr);
        text(g, label, fs, true, C(t.text), rr);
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
// خط سميك بحواف مدورة: توهج + جسم متدرج + لمعة بيضاء فوق
static void glossyStroke(G::Graphics& g, G::PointF a, G::PointF b, float w,
                         G::Color c1, G::Color c2, G::Color glowC) {
    G::RectF box(std::min(a.X, b.X) - w, std::min(a.Y, b.Y) - w,
                 std::abs(a.X - b.X) + 2 * w, std::abs(a.Y - b.Y) + 2 * w);
    // توهج
    for (int i = 3; i >= 1; --i) {
        G::Pen gp(G::Color((BYTE)(glowC.GetA() * 0.12f), glowC.GetR(), glowC.GetG(), glowC.GetB()), w + i * 7.f);
        gp.SetStartCap(G::LineCapRound); gp.SetEndCap(G::LineCapRound);
        g.DrawLine(&gp, a, b);
    }
    // الجسم المتدرج
    G::LinearGradientBrush lg(box, c1, c2, G::LinearGradientModeForwardDiagonal);
    G::Pen body(&lg, w);
    body.SetStartCap(G::LineCapRound); body.SetEndCap(G::LineCapRound);
    g.DrawLine(&body, a, b);
    // لمعة رفيعة فوق (مزاحة لفوق شمال)
    G::Pen hi(C(0xFFFFFF, 90), w * 0.28f);
    hi.SetStartCap(G::LineCapRound); hi.SetEndCap(G::LineCapRound);
    float dx = b.X - a.X, dy = b.Y - a.Y, len = std::sqrt(dx * dx + dy * dy);
    float nx = dy / len, ny = -dx / len;                 // عمودي على الخط
    float off = -w * 0.22f;
    g.DrawLine(&hi, G::PointF(a.X + nx * off + dx * 0.12f, a.Y + ny * off + dy * 0.12f),
                    G::PointF(b.X + nx * off - dx * 0.30f, b.Y + ny * off - dy * 0.30f));
}

static void drawLogo(G::Graphics& g, float cx, float cy, float k) {
    const Theme& t = TH();
    G::GraphicsState st = g.Save();
    g.TranslateTransform(cx - 150 * k, cy - 75 * k);
    g.ScaleTransform(k, k);

    // المدار (خلف الحروف)
    auto orbit = [&](bool front) {
        G::GraphicsState s2 = g.Save();
        g.TranslateTransform(150, 88); g.RotateTransform(-12);
        G::Pen glow(C(t.glow, 50), 7.f);
        G::Pen orb(C(t.glow, 210), 2.2f);
        // النص الخلفي (فوق) والأمامي (تحت) علشان يبان إنه بيلف حوالين الحروف
        float start = front ? 0.f : 180.f;
        g.DrawArc(&glow, -150.f, -48.f, 300.f, 96.f, start, 180.f);
        g.DrawArc(&orb,  -150.f, -48.f, 300.f, 96.f, start, 180.f);
        g.Restore(s2);
    };
    orbit(false);

    // X
    float w = 32.f;
    glossyStroke(g, G::PointF(44, 40), G::PointF(120, 120), w, C(t.xc), C(t.accent2), C(t.xc, 255));
    glossyStroke(g, G::PointF(120, 40), G::PointF(44, 120), w, C(t.xc), C(t.accent2), C(t.xc, 255));

    // O: حلقة متدرجة + لمعة
    G::RectF oR(170, 36, 88, 88);
    for (int i = 3; i >= 1; --i) {
        G::Pen gp(C(t.hot1, 30), w + i * 7.f);
        g.DrawEllipse(&gp, oR);
    }
    G::LinearGradientBrush lo(G::RectF(oR.X - 20, oR.Y - 20, oR.Width + 40, oR.Height + 40),
                              C(t.hot2), C(t.hot1), G::LinearGradientModeForwardDiagonal);
    G::Pen po(&lo, w);
    g.DrawEllipse(&po, oR);
    G::Pen hi(C(0xFFFFFF, 95), w * 0.26f);
    hi.SetStartCap(G::LineCapRound); hi.SetEndCap(G::LineCapRound);
    G::RectF hR(oR.X + w * 0.12f, oR.Y + w * 0.12f, oR.Width - w * 0.24f, oR.Height - w * 0.24f);
    g.DrawArc(&hi, hR, 200.f, 80.f);                     // لمعة قوس فوق شمال

    orbit(true);                                         // النص الأمامي من المدار فوق الحروف

    // نجوم صغيرة ديكور
    auto sparkle = [&](float x, float y, float r, G::Color c) {
        G::Pen sp(c, 1.8f); sp.SetStartCap(G::LineCapRound); sp.SetEndCap(G::LineCapRound);
        g.DrawLine(&sp, x - r, y, x + r, y); g.DrawLine(&sp, x, y - r, x, y + r);
    };
    sparkle(18, 56, 6, C(t.accent, 230));
    sparkle(282, 120, 7, C(t.hot1, 230));
    G::SolidBrush dot(C(t.hot1)); g.FillEllipse(&dot, 232.f, 8.f, 6.f, 6.f);

    g.Restore(st);
}