#pragma once
#include "GUI_App_State.h"
#include "GUI_Icons.h"

#include <cctype>
#include <fstream>
#include <set>
#include <memory>
#include <string>

// سهم > (شيفرون) 
static void drawChevron(G::Graphics& g, float cx, float cy, float h, G::Color c, float w) {
    G::Pen p(c, w);
    p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound); p.SetLineJoin(G::LineJoinRound);
    G::PointF pts[3] = { {cx - h * 0.5f, cy - h}, {cx + h * 0.5f, cy}, {cx - h * 0.5f, cy + h} };
    g.DrawLines(&p, pts, 3);
}

// أيقونة ترس
static void drawGear(G::Graphics& g, float cx, float cy, float r, G::Color c, float w) {
    G::Pen p(c, w);
    p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound);
    g.DrawEllipse(&p, cx - r * 0.55f, cy - r * 0.55f, r * 1.1f, r * 1.1f);   // الدايرة الداخلية
    g.DrawEllipse(&p, cx - r * 0.25f, cy - r * 0.25f, r * 0.5f, r * 0.5f);   // الثقب
    for (int i = 0; i < 8; ++i) {                                              // 8 أسنان
        float a = i * 3.14159265f / 4.f;
        float x1 = cx + std::cos(a) * r * 0.55f, y1 = cy + std::sin(a) * r * 0.55f;
        float x2 = cx + std::cos(a) * r,         y2 = cy + std::sin(a) * r;
        g.DrawLine(&p, x1, y1, x2, y2);
    }
}

// نجمة براقة رباعية
static void sparkle4(G::Graphics& g, float x, float y, float r, G::Color c) {
    G::Pen p(c, 1.8f); p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound);
    g.DrawLine(&p, x - r, y, x + r, y);
    g.DrawLine(&p, x, y - r, x, y + r);
    G::Pen q(G::Color((BYTE)(c.GetA() * 0.5f), c.GetR(), c.GetG(), c.GetB()), 1.2f);
    g.DrawLine(&q, x - r * 0.45f, y - r * 0.45f, x + r * 0.45f, y + r * 0.45f);
    g.DrawLine(&q, x - r * 0.45f, y + r * 0.45f, x + r * 0.45f, y - r * 0.45f);
}

// علامة # (شبكة صغيرة)
static void hashMark(G::Graphics& g, float cx, float cy, float s, G::Color c) {
    G::Pen p(c, 2.4f); p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound);
    float a = s * 0.18f, b = s * 0.5f;
    g.DrawLine(&p, cx - a, cy - b, cx - a, cy + b);
    g.DrawLine(&p, cx + a, cy - b, cx + a, cy + b);
    g.DrawLine(&p, cx - b, cy - a, cx + b, cy - a);
    g.DrawLine(&p, cx - b, cy + a, cx + b, cy + a);
}

// كوكب: دايرة بحلقة مائلة
static void ringO(G::Graphics& g, float cx, float cy, float r, G::Color c, float w) {
    G::Pen p(c, w); g.DrawEllipse(&p, cx - r, cy - r, 2 * r, 2 * r);
    G::GraphicsState st = g.Save();
    g.TranslateTransform(cx, cy); g.RotateTransform(-22);
    G::Pen o(G::Color((BYTE)(c.GetA() * 0.7f), c.GetR(), c.GetG(), c.GetB()), 1.6f);
    g.DrawEllipse(&o, -r * 1.7f, -r * 0.45f, r * 3.4f, r * 0.9f);
    g.Restore(st);
}

// نجمة رباعية مليانة
static void diamondStar(G::Graphics& g, float x, float y, float r, G::Color c) {
    float k = r * 0.18f;
    G::GraphicsPath p;
    p.AddBezier(x, y - r, x + k, y - k, x + k, y - k, x + r, y);
    p.AddBezier(x + r, y, x + k, y + k, x + k, y + k, x, y + r);
    p.AddBezier(x, y + r, x - k, y + k, x - k, y + k, x - r, y);
    p.AddBezier(x - r, y, x - k, y - k, x - k, y - k, x, y - r);
    p.CloseFigure();
    G::SolidBrush b(c);
    g.FillPath(&b, &p);
}

// موجة في ركن الشاشة. sx و sy بيعكسوا الشكل حسب الركن
static void waveCorner(G::Graphics& g, float x, float y, float sx, float sy,
                       const G::PointF* p, unsigned col) {
    G::GraphicsState st = g.Save();
    g.TranslateTransform(x, y);
    g.ScaleTransform(sx, sy);

    G::GraphicsPath area;
    area.AddBeziers(p, 7);
    area.AddLine(p[6], G::PointF(0, 0));
    area.AddLine(G::PointF(0, 0), p[0]);
    area.CloseFigure();

    G::SolidBrush outer(C(col, 30));
    g.FillPath(&outer, &area);

    G::GraphicsState inner = g.Save();
    g.ScaleTransform(0.65f, 0.65f);
    G::SolidBrush in(C(col, 35));
    g.FillPath(&in, &area);
    g.Restore(inner);

    // خط منور: عريض وشفاف، وبعدين رفيع وواضح
    G::Pen glow1(C(col, 25), 14.f), glow2(C(col, 55), 7.f), line(C(col, 220), 2.2f);
    g.DrawBeziers(&glow1, p, 7);
    g.DrawBeziers(&glow2, p, 7);
    g.DrawBeziers(&line, p, 7);

    g.Restore(st);
}

// لوحة XO صغيرة مايلة. marks: 9 خانات ('X' أو 'O' أو '.')
static void miniBoard(G::Graphics& g, float cx, float cy, float angle, const char* marks) {
    const Theme& t = TH();
    G::GraphicsState st = g.Save();
    g.TranslateTransform(cx, cy);
    g.RotateTransform(angle);

    G::Pen p(C(t.accent2, 190), 3.f);
    p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound);
    g.DrawLine(&p, -16.f, -46.f, -16.f, 46.f);
    g.DrawLine(&p,  16.f, -46.f,  16.f, 46.f);
    g.DrawLine(&p, -46.f, -16.f, 46.f, -16.f);
    g.DrawLine(&p, -46.f,  16.f, 46.f,  16.f);

    for (int i = 0; i < 9; ++i) {
        float x = (i % 3 - 1) * 32.f, y = (i / 3 - 1) * 32.f;
        if (marks[i] == 'X')      drawX(g, x, y, 7, C(t.accent), 4);
        else if (marks[i] == 'O') drawO(g, x, y, 8, C(t.xc), 3);
    }
    g.Restore(st);
}

static void drawLiveDecor(G::Graphics& g) {
    const Theme& t = TH();
    float tm = GetTickCount64() / 1000.f;

    // حدود الشاشة الحقيقية (أعرض من 1100x680 لما الويندو تكبر)
    G::RectF v;
    g.GetVisibleClipBounds(&v);
    float L = v.X, T = v.Y, R = v.X + v.Width, B = v.Y + v.Height;

    // ---- الموجات ----
    static const G::PointF tl[7] = { {316,0}, {300,40}, {265,60}, {210,62}, {120,66}, {125,165}, {0,162} };
    static const G::PointF tr[7] = { {310,0}, {270,80}, {220,70}, {170,80}, {80,95},  {120,245}, {0,245} };
    static const G::PointF bl[7] = { {0,245}, {130,245}, {90,90}, {215,80}, {300,74}, {335,50},  {345,0} };
    static const G::PointF br[7] = { {320,0}, {285,75},  {220,80}, {165,85}, {60,100}, {100,250}, {0,250} };

    waveCorner(g, L, T,  1,  1, tl, t.xc);
    waveCorner(g, R, T, -1,  1, tr, t.accent2);
    waveCorner(g, L, B,  1, -1, bl, t.accent2);
    waveCorner(g, R, B, -1, -1, br, t.accent);

    // ---- اللوحات الصغيرة ----
    float bob = std::sin(tm * 0.9f) * 6.f;
    miniBoard(g, 80,   328 + bob, -15.f, "X...O.X..");
    miniBoard(g, 1024, 307 - bob,  15.f, "O.X.O...O");

    // ---- X و O الطايرين ----
    // من غير static عشان الألوان تتغير مع الثيم
    struct Item { bool isX; float x, y, s, ph; unsigned col; };
    const Item items[] = {
        { true,  205, 160, 20, 0.0f, t.xc },
        { false, 900, 176, 18, 1.3f, t.hot2 },
        { true,  960, 471, 12, 2.1f, t.accent },
        { false, 150, 521, 12, 0.7f, t.accent2 },
    };
    for (const auto& it : items) {
        float x = it.x + std::sin(tm * 0.8f + it.ph) * 5.f;
        float y = it.y + std::cos(tm * 0.7f + it.ph) * 7.f;
        if (it.isX) drawX(g, x, y, it.s, C(it.col), it.s * 0.7f);
        else        drawO(g, x, y, it.s, C(it.col), it.s * 0.7f);
    }

    // ---- النجوم ----
    struct Star { float x, y, r; unsigned col; };
    const Star stars[] = {
        { 71, 200, 9, t.accent },  { 72, 480, 17, t.muted },
        { 1026, 144, 17, t.muted }, { 1048, 475, 9, t.accent2 },
    };
    for (const auto& s : stars) {
        float k = 0.85f + 0.15f * std::sin(tm * 2.f + s.x);
        diamondStar(g, s.x, s.y, s.r * k, C(s.col, 190));
    }

    // ---- النقط الصغيرة ----
    static const float dots[][2] = {
        {70,125}, {185,429}, {298,630}, {943,243}, {1067,199},
        {1029,551}, {837,59}, {1147,395}, {-23,318}, {5,385}
    };
    G::SolidBrush dot(C(t.muted, 120));
    for (const auto& d : dots)
        g.FillEllipse(&dot, d[0] - 2.5f, d[1] - 2.5f, 5.f, 5.f);
}

// صورة اللوجو لكل ثيم
static std::unique_ptr<G::Image> g_logos[6];

static G::Image* themeLogo() {
    static bool tried[6] = {};
    int i = A.themeIdx;
    if (!tried[i]) {                       // نحمّل كل صورة مرة واحدة بس
        tried[i] = true;
        std::wstring name = L"XO_logo" + std::to_wstring(i) + L".png";
        for (const wchar_t* dir : { L"", L"../" }) {
            std::wstring path = dir + name;
            auto img = std::make_unique<G::Image>(path.c_str());
            if (img->GetLastStatus() == G::Ok) {
                g_logos[i] = std::move(img);
                break;
            }
        }
    }
    return g_logos[i].get();
}

static void drawThemeLogo(G::Graphics& g) {
    G::Image* img = themeLogo();
    if (!img) {                            // لو الصورة مش موجودة
        drawLogo(g, 550, 175, 1.1f);
        return;
    }
    float iw = (float)img->GetWidth(), ih = (float)img->GetHeight();
    float k = min(400.f / iw, 270.f / ih); // نحافظ على نسبة الصورة
    float w = iw * k, h = ih * k;

    G::GraphicsState st = g.Save();
    g.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
    g.DrawImage(img, G::RectF(550 - w / 2, 165 - h / 2, w, h));
    g.Restore(st);
}
// شاشة الترحيب
static void drawWelcome(G::Graphics& g) {
    const Theme& t = TH();

    drawLiveDecor(g); 
    drawThemeLogo(g);
    spacedText(g, L"THINK INSIDE THE B", 20, false, C(t.text), 534, 292, 6.f);
    spacedText(g, L"O", 30, true, C(t.oc, 40), 695, 292, 6.f);
    spacedText(g, L"O", 26, true, C(t.oc, 70), 695, 292, 6.f);
    spacedText(g, L"X", 30, true, C(t.xc, 40), 713, 292, 6.f);
    spacedText(g, L"X", 26, true, C(t.xc, 70), 713, 292, 6.f);

    spacedText(g, L"O", 23, true, C(t.oc), 695, 292, 6.f);
    spacedText(g, L"X", 23, true, C(t.xc), 713, 292, 6.f); 
       
    text(g, L"Your favourite games, all in one place.", 16, false, C(t.muted), G::RectF(300, 318, 500, 28));

    G::RectF play(380, 385, 340, 64);
    button(g, BTN_PLAY, play, L"Play Now", S_HOT, 20);
    // ▶ قبل النص
    G::PointF tri[3] = { {play.X + 96, play.Y + 22}, {play.X + 96, play.Y + 42}, {play.X + 112, play.Y + 32} };
    G::SolidBrush wb(C(0xFFFFFF)); g.FillPolygon(&wb, tri, 3);
    // > بعد النص
    drawChevron(g, play.X + 236, play.Y + 32, 9, C(0xFFFFFF), 3.f);

    G::RectF sett(380, 466, 340, 56);
    button(g, BTN_SETTINGS, sett, L"Settings", S_GHOST, 17);
    // ترس قبل النص
    drawGear(g, sett.X + 112, sett.Y + 28, 11, C(TH().accent), 2.2f);
    
    spacedText(g, L"CTRL + WIN", 12, false, C(t.muted), 550, 640, 5.f);
}

// منيو الألعاب
static void drawMenu(G::Graphics& g) {
    const Theme& t = TH();
    roundIconButton(g, BTN_BACK, G::RectF(48, 40, 48, 48));
    text(g, L"CHOOSE A GAME", 28, true, C(t.text), G::RectF(116, 40, 500, 48), 0, 1, true);
    text(g, L"Every board has a secret. Pick one and find out.", 14, false, C(t.muted),
         G::RectF(48, 96, 800, 24), 0, 1);

    // كبسولة "كام لعبة جاهزة"
    const auto& games = all_games();
    int ready = 0; for (auto& gi : games) ready += gi.playable();
    chip(g, std::to_wstring(ready) + L" of " + std::to_wstring(games.size()) + L" ready to play",
         G::RectF(VW - 48 - 220, 50, 220, 30), C(t.accent, 25), C(t.accent, 150), C(t.accent), 13);

    // شبكة الكروت: 4 في الصف
    float cw = (VW - 96 - 54) / 4.f, ch = 150.f;
    for (size_t i = 0; i < games.size(); ++i) {
        const GameInfo& gi = games[i];
        float x = 48 + (float)(i % 4) * (cw + 18), y = 134 + (float)(i / 4) * (ch + 16);
        G::RectF r(x, y, cw, ch);
        int id = CARD_BASE + (int)i;
        bool ok = gi.playable();
        bool hv = ok && A.hover == id;
        if (ok) {
            A.hits.push_back({ r, id });                          // الكارت الجاهز بس هو اللي يتضغط
            if (hv) glowRR(g, r, 18, C(t.accent, 160), 3);
            card(g, r, 18, hv);
        } else {                                                  // كارت مقفول: حدود متقطعة
            G::SolidBrush b(C(t.field, 150)); fillRR(g, r, 18, &b);
            G::Pen dash(C(t.line, 90), 1.5f); dash.SetDashStyle(G::DashStyleDash);
            G::GraphicsPath p; rrect(p, r, 18); g.DrawPath(&dash, &p);
        }

        drawIcon(g, TH(), gi.icon, x + cw / 2 - 30, y + 12, 60, !ok);
        wchar_t num[8]; swprintf(num, 8, L"%02d", (int)i + 1);
        text(g, num, 13, true, ok ? C(t.accent) : C(t.muted, 150), G::RectF(x + 14, y + 10, 40, 20), 0, 1, true);   
        text(g, W(gi.name), 15, true, ok ? C(0xFFFFFF) : C(t.muted, 190), G::RectF(x + 8, y + 82, cw - 16, 24));
        if (ok) {
            std::wstring modes = gi.has_ai ? L"Human  \u00B7  Random  \u00B7  AI" : L"Human  \u00B7  Random";
            text(g, modes, 11.5f, true, C(t.accent, 230), G::RectF(x + 8, y + 112, cw - 16, 22));
        } else {
            text(g, L"COMING SOON", 11, true, C(t.muted, 170), G::RectF(x + 8, y + 112, cw - 16, 22));
        }
    }
}
// نافذة المقدمة المرحة (بتظهر فوق المنيو لما تدوسي على لعبة)
static void drawIntro(G::Graphics& g) {
    const Theme& t = TH();
    const GameInfo& gi = all_games()[A.selGame];

    A.hits.clear();   // المنيو اللي ورا ميتضغطش عليه والنافذة مفتوحة
    G::SolidBrush dimmer(C(0x05020F, 190)); g.FillRectangle(&dimmer, -2000.f, -2000.f, 5000.f, 5000.f);   // تعتيم

    G::RectF c(300, 130, 500, 420);
    glowRR(g, c, 24, C(t.accent2, 200), 3);
    gradRR(g, c, 24, C(t.card), C(t.bg2));
    strokeRR(g, c, 24, C(t.accent, 200), 2.f);

    drawIcon(g, TH(), gi.icon, 550 - 44, 152, 88, false);
    text(g, upper(W(gi.name)), 22, true, C(t.text), G::RectF(310, 252, 480, 36), 1, 1, true);
    text(g, W(gi.tagline), 14, true, C(t.accent), G::RectF(310, 290, 480, 24));

    text(g, W(gi.intro), 14, false, C(t.text, 235), G::RectF(330, 318, 440, 28), 1, 1);

    if (!gi.how_to.empty()) {
        text(g, L"HOW TO PLAY", 11, true, C(t.accent), G::RectF(310, 352, 480, 18), 1, 1, true);
        for (size_t k = 0; k < gi.how_to.size() && k < 3; ++k) {
            float y = 374.f + k * 24.f;
            G::RectF badge(348, y + 2, 20, 20);
            gradRR(g, badge, 10, C(t.accent2), C(t.accent), true);
            text(g, std::to_wstring(k + 1), 12, true, C(0x0F0A26), badge, 1, 1, true);
            text(g, W(gi.how_to[k]), 13, false, C(t.text, 235), G::RectF(378, y, 420, 24), 0, 1);
        }
    }

    button(g, BTN_INTRO_GO, G::RectF(325, 474, 270, 54), L"Let's play!", S_HOT, 18);
    button(g, BTN_INTRO_CLOSE, G::RectF(612, 474, 163, 54), L"Not now", S_GHOST, 16);
}
// ---- شاشة إعداد اللاعبين ----
static const float CARD_Y = 130.f;                                // مكان أول كارت من فوق
static float setupCardX(int i) { return 160.f + i * 420.f; }      // مكان الكارت (شمال/يمين)

static const wchar_t* SEG_LABEL[3] = { L"Human", L"Random", L"Smart AI" };
static bgf::PlayerType segType(int i) {
    return i == 0 ? bgf::PlayerType::HUMAN : i == 1 ? bgf::PlayerType::RANDOM : bgf::PlayerType::AI;
}
static int segIndex(bgf::PlayerType t) {
    return t == bgf::PlayerType::HUMAN ? 0 : t == bgf::PlayerType::RANDOM ? 1 : 2;
}

// اسم افتراضي حسب نوع اللاعب
static std::wstring defaultName(int pl, bgf::PlayerType ty) {
    if (ty == bgf::PlayerType::AI) return L"Smart AI";
    if (ty == bgf::PlayerType::RANDOM) return L"Random Bot";
    return L"Player " + std::to_wstring(pl + 1);
}
// بتقرا الاسم من خانة الكتابة (وتشيل المسافات من الأطراف)
static std::wstring readEdit(int i) {
    wchar_t buf[64] = {};
    GetWindowTextW(A.edit[i], buf, 63);
    std::wstring s = buf;
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    size_t p = 0; while (p < s.size() && iswspace(s[p])) ++p;
    return s.substr(p);
}

// شريط اختيار من 3 (Human / Random / Smart AI)
static void segmented(G::Graphics& g, int player, G::RectF r, bool aiOk) {
    const Theme& t = TH();
    G::SolidBrush bg(C(t.field)); fillRR(g, r, 12, &bg);
    strokeRR(g, r, 12, C(t.line, 120), 1.5f);
    float w = (r.Width - 8) / 3.f;
    int sel = segIndex(A.ps[player].type);
    for (int i = 0; i < 3; ++i) {
        G::RectF c(r.X + 4 + i * w, r.Y + 4, w, r.Height - 8);
        bool enabled = (i != 2) || aiOk;                       // Smart AI متعطل لو اللعبة ملهاش AI
        int id = SEG_BASE + player * 10 + i;
        if (enabled) A.hits.push_back({ c, id });
        bool hv = enabled && A.hover == id;
        if (sel == i) {
            gradRR(g, c, 9, C(t.accent2), C(t.accent), true);
            text(g, SEG_LABEL[i], 14, true, C(0x0F0A26), c);
        } else {
            if (hv) { G::SolidBrush b(C(t.accent2, 60)); fillRR(g, c, 9, &b); }
            text(g, SEG_LABEL[i], 14, true, enabled ? C(t.text, 235) : C(t.muted, 110), c);
        }
    }
}

// زرار اختيار الرمز (X أو O)
static void symbolButton(G::Graphics& g, int id, G::RectF r, bool isX, bool selected) {
    const Theme& t = TH();
    bool hv = (A.hover == id);
    A.hits.push_back({ r, id });
    G::SolidBrush b(C(t.field)); fillRR(g, r, 12, &b);
    if (selected) { glowRR(g, r, 12, C(t.accent, 150), 2); strokeRR(g, r, 12, C(t.accent, 255), 2.f); }
    else strokeRR(g, r, 12, C(t.line, hv ? 220 : 120), 1.5f);
    float cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2;
    bool sus = (all_games()[A.selGame].icon == Icon::SUS);
    G::Color col = C(isX ? t.xc : t.oc, selected ? 255 : 150);

    if (sus) { if (isX) 
        drawS(g, cx, cy, 9, col, 5); 
    else
        drawU(g, cx, cy, 9, col, 5); }

    else if (isX) 
        drawX(g, cx, cy, 10, col, 5);
    else          
        drawO(g, cx, cy, 11, col, 5);
}

static void drawSetup(G::Graphics& g) {
    const Theme& t = TH();
    const GameInfo& gi = all_games()[A.selGame];
    bool xo = gi.xo_symbols;
    roundIconButton(g, BTN_BACK, G::RectF(48, 40, 48, 48));
    text(g, upper(W(gi.name)), 30, true, C(t.text), G::RectF(100, 30, 900, 44), 1, 1, true);
    text(g, L"Set up your match", 15, false, C(t.muted), G::RectF(100, 76, 900, 26));

    char sym1 = A.ps[0].symbol, sym2 = (sym1 == 'X') ? 'O' : 'X';

    for (int i = 0; i < 2; ++i) {
        float x = setupCardX(i);
        G::RectF c(x, CARD_Y, 360, xo ? 350.f : 262.f);
        card(g, c, 20, false);
        text(g, i == 0 ? L"PLAYER 1" : L"PLAYER 2", 13, true, C(t.accent), G::RectF(x + 24, CARD_Y + 20, 150, 24), 0, 1, true);

        if (xo) {
        char sm = (i == 0) ? sym1 : sym2;
        
        bool susG = (gi.icon == Icon::SUS);
        if (sm == 'X') {
            if (susG)
                drawS(g, x + 318, CARD_Y + 32, 9, C(t.xc), 6);
            else
                drawX(g, x + 318, CARD_Y + 32, 10, C(t.xc), 6);
        }
        else {
            if (susG)
                drawU(g, x + 318, CARD_Y + 32, 9, C(t.oc), 6);
            else 
                drawO(g, x + 318, CARD_Y + 32, 10, C(t.oc), 6);
        }
    }

        text(g, L"Name", 13, true, C(t.muted), G::RectF(x + 24, CARD_Y + 62, 200, 22), 0, 1);
        G::RectF field(x + 24, CARD_Y + 92, 312, 46);
        G::SolidBrush fb(C(t.field)); fillRR(g, field, 12, &fb);
        strokeRR(g, field, 12, C(t.line, 170), 1.5f);

        text(g, L"Player type", 13, true, C(t.muted), G::RectF(x + 24, CARD_Y + 158, 200, 22), 0, 1);
        segmented(g, i, G::RectF(x + 24, CARD_Y + 186, 312, 52), gi.has_ai);

        if (xo) {
            if (i == 0) {
                text(g, L"Choose your symbol", 13, true, C(t.muted), G::RectF(x + 24, CARD_Y + 256, 250, 22), 0, 1);
                symbolButton(g, BTN_SYM_X, G::RectF(x + 24, CARD_Y + 284, 150, 46), true,  sym1 == 'X');
                symbolButton(g, BTN_SYM_O, G::RectF(x + 186, CARD_Y + 284, 150, 46), false, sym1 == 'O');
            }
            else {
                text(g, L"Symbol", 13, true, C(t.muted), G::RectF(x + 24, CARD_Y + 256, 250, 22), 0, 1);
                G::RectF box(x + 24, CARD_Y + 284, 312, 46);
                G::SolidBrush bb(C(t.field, 150)); fillRR(g, box, 12, &bb);
                strokeRR(g, box, 12, C(t.line, 90), 1.5f);

                bool susG2 = (gi.icon == Icon::SUS);
                wchar_t shown = susG2 ? (sym2 == 'X' ? L'S' : L'U') : (wchar_t)sym2;

                text(g, std::wstring(L"Plays ") + shown + L" (automatic)", 14, true, C(t.muted), box);
            }
        }
    }
    if (xo && !gi.has_ai)
        text(g, L"Smart AI is not available for this game yet.", 13, false, C(t.muted), G::RectF(100, 492, 900, 24));
    if (!gi.setup_hint.empty())
        text(g, W(gi.setup_hint), 14, false, C(t.muted), G::RectF(100, 408, 900, 28));

    button(g, BTN_START, G::RectF(380, xo ? 524.f : 452.f, 340, 64), L"Start Game", S_HOT, 20);
}
// ---- شاشة الإعدادات ----
static void drawSettings(G::Graphics& g) {
    const Theme& t = TH();
    roundIconButton(g, BTN_BACK, G::RectF(48, 40, 48, 48));
    text(g, L"SETTINGS", 30, true, C(t.text), G::RectF(100, 36, 900, 44), 1, 1, true);

    // ---- الثيم ----
    const int NT = (int)(sizeof(THEMES) / sizeof(THEMES[0]));
        int rowsT = (NT + 1) / 2;
        float tcH = 70 + rowsT * 124.f;
        G::RectF tc(190, 110, 720, tcH);
        card(g, tc, 20, false);
        text(g, L"Theme", 17, true, C(t.text), G::RectF(214, 126, 300, 28), 0, 1);
        for (int i = 0; i < NT; ++i) {
            const Theme& th = THEMES[i];
            G::RectF r(214 + (i % 2) * 346.f, 168 + (i / 2) * 124.f, 322, 108);
            int id = BTN_THEME0 + i;
            A.hits.push_back({ r, id });
            bool sel = (A.themeIdx == i), hv = (A.hover == id);
            G::LinearGradientBrush lg(r, C(th.card), C(th.bg2), G::LinearGradientModeForwardDiagonal);
            fillRR(g, r, 16, &lg);
            strokeRR(g, r, 16, sel ? C(th.accent) : C(th.line, hv ? 220 : 110), sel ? 3.f : 1.5f);
            unsigned dots[4] = { th.bg1, th.accent2, th.accent, th.hot1 };
            for (int d = 0; d < 4; ++d) {
                G::SolidBrush db(C(dots[d])); g.FillEllipse(&db, r.X + 18 + d * 36.f, r.Y + 18, 28.f, 28.f);
                G::Pen dp(C(th.text, 120), 1.f); g.DrawEllipse(&dp, r.X + 18 + d * 36.f, r.Y + 18, 28.f, 28.f);
            }
            text(g, th.name, 16, true, C(th.text), G::RectF(r.X + 18, r.Y + 58, 200, 24), 0, 1);
            text(g, sel ? L"Selected" : L"Tap to switch", 12, true, sel ? C(th.accent) : C(th.muted), G::RectF(r.X + 18, r.Y + 80, 200, 20), 0, 1);
        }
    // ---- الصوت ---- (نزّلناه تحت الثيمات)
        float sy = tc.Y + tc.Height + 20;
        G::RectF sc(190, sy, 720, 84);
        card(g, sc, 20, false);
        text(g, L"Sound effects", 17, true, C(t.text), G::RectF(214, sy + 14, 400, 28), 0, 1);
        text(g, L"Move beeps and the end-of-round sound", 13, false, C(t.muted), G::RectF(214, sy + 44, 450, 22), 0, 1);
        G::RectF sw(910 - 24 - 64, sy + 26, 64, 32);
        A.hits.push_back({ sw, BTN_SOUND });
        if (A.sound) gradRR(g, sw, 16, C(t.accent2), C(t.accent), true);
        else { G::SolidBrush off(C(t.field)); fillRR(g, sw, 16, &off); strokeRR(g, sw, 16, C(t.line, 160), 1.5f); }
        G::SolidBrush knob(C(0xFFFFFF));
        g.FillEllipse(&knob, A.sound ? sw.X + sw.Width - 28 : sw.X + 4, sw.Y + 4, 24.f, 24.f);
}

// كارت اللاعب (الاسم + السكور + الحالة)
static void scoreCard(G::Graphics& g, int idx, G::RectF r) {
    const Theme& t = TH();
    GameSession& s = *A.session;
    bool xo = all_games()[A.selGame].xo_symbols;
    bool over = s.is_over();
    bool active = !over && s.current_index() == idx;
    bool winner = over && s.winner_index() == idx;
    if (active || winner) glowRR(g, r, 18, C(winner ? t.hot2 : t.accent, 190), 3);
    card(g, r, 18, active || winner);

    std::wstring nm = W(A.ps[idx].name);
    if (xo) nm += L"  (" + std::wstring(1, (wchar_t)s.player_symbol(idx)) + L")";
    bool sus = (all_games()[A.selGame].icon == Icon::SUS);
    G::Color nc = C(t.text);
    if (sus) nc = (s.player_symbol(idx) == 'S') ? C(t.xc) : C(t.oc);
    else if (all_games()[A.selGame].icon == Icon::Numerical) nc = (idx == 0 ? C(t.xc) : C(t.oc));
    else if (!xo) nc = (idx == 0 ? C(t.xc) : C(t.oc));
    text(g, nm, 15, true, nc, G::RectF(r.X + 8, r.Y + 12, r.Width - 16, 26));
    text(g, std::to_wstring(A.score[idx]), 58, true, C(t.text), G::RectF(r.X, r.Y + 42, r.Width, 66), 1, 1, true);

    std::wstring tag = (A.ps[idx].type == bgf::PlayerType::HUMAN) ? L"HUMAN"
                     : (A.ps[idx].type == bgf::PlayerType::RANDOM) ? L"RANDOM BOT" : L"SMART AI";
    G::Color tc = C(t.muted);
    if (winner) { tag = L"WINNER!"; tc = C(t.hot2 == 0xF0561E ? 0xFFB470 : t.accent); }
    else if (active) { tag = (A.ps[idx].type == bgf::PlayerType::HUMAN) ? L"YOUR TURN" : L"THINKING\u2026"; tc = C(t.accent); }
    text(g, tag, 12, true, tc, G::RectF(r.X, r.Y + 112, r.Width, 26), 1, 1, true);
}

static void drawGame(G::Graphics& g) {
    const Theme& t = TH();
    const GameInfo& gi = all_games()[A.selGame];
    bool xo = gi.xo_symbols;
    GameSession& s = *A.session;

    text(g, upper(W(gi.name)), 20, true, C(t.muted), G::RectF(0, 28, VW, 34), 1, 1, true);

    scoreCard(g, 0, G::RectF(90, 84, 220, 150));
    scoreCard(g, 1, G::RectF(790, 84, 220, 150));
    chip(g, L"Round " + std::to_wstring(A.round), G::RectF(90 + 60, 250, 100, 30), C(t.field, 180), C(t.line, 150), C(t.text), 12);
    chip(g, L"Draws: " + std::to_wstring(A.draws), G::RectF(790 + 60, 250, 100, 30), C(t.field, 180), C(t.line, 150), C(t.text), 12);

    // ---- اللوح ----
    G::RectF b(350, 84, 400, 400);
    glowRR(g, b, 24, C(t.accent2, 160), 3);
    gradRR(g, b, 24, C(t.accent2, 70), C(t.field, 240));
    strokeRR(g, b, 24, C(t.line, 200), 1.5f);
    

    // مقاس الخانة بيتحسب من عدد الصفوف والأعمدة، فنفس الكود يرسم 3x3 و4x4 و5x5
    int R = s.rows(), Cc = s.cols(), n = max(R, Cc);
    bool isDiamond = (gi.icon == Icon::Diamond && R == Cc);
    float pad = 14, gap = (n > 3) ? 6.f : 8.f;
    float cs = isDiamond ? 42.f : (400 - 2 * pad - gap * (n - 1)) / n;
    float ox = (400 - 2 * pad - (Cc * cs + (Cc - 1) * gap)) / 2.f;
    float oy = (400 - 2 * pad - (R * cs + (R - 1) * gap)) / 2.f;
    auto cellRect = [&](int r, int c) {
        if (isDiamond) {
            float stepX = 36.f, stepY = 34.f;
            float topY = b.Y + (b.Height - (2 * (n - 1) * stepY + cs)) * 0.5f;
            float cx = b.X + b.Width * 0.5f + (c - r) * stepX;
            float cy = topY + cs * 0.5f + (r + c) * stepY;
            return G::RectF(cx - cs * 0.5f, cy - cs * 0.5f, cs, cs);
        }
        return G::RectF(b.X + pad + ox + c * (cs + gap), b.Y + pad + oy + r * (cs + gap), cs, cs);
    };
    
    bool canClick = !s.is_over() && s.current_is_human();     // الإنسان بس هو اللي يضغط
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < Cc; ++c) {
            if (!s.cell_visible(r, c)) continue; 
            G::RectF cr = cellRect(r, c);
            std::string txt = s.cell_text(r, c);              // اللي في الخانة (من get_display_matrix)
            int id = CELL_BASE + r * Cc + c;
            bool clickable = canClick && s.cell_clickable(r, c);   
            if (clickable) A.hits.push_back({ cr, id });
            bool hv = clickable && A.hover == id;
            G::SolidBrush cb(C(0xFFFFFF, hv ? 30 : 10)); fillRR(g, cr, 14, &cb);
            strokeRR(g, cr, 14, hv ? C(t.accent, 230) : C(t.line, 90), hv ? 2.f : 1.f);
            float mcx = cr.X + cs / 2, mcy = cr.Y + cs / 2;

            bool sus = (gi.icon == Icon::SUS);

            if (xo && txt == "X") drawX(g, mcx, mcy, cs * 0.26f, C(t.xc), cs * 0.085f);
            else if (xo && txt == "O") drawO(g, mcx, mcy, cs * 0.28f, C(t.oc), cs * 0.085f);
            else if (sus && txt == "S") drawS(g, mcx, mcy, cs * 0.24f, C(t.xc), cs * 0.085f);
            else if (sus && txt == "U") drawU(g, mcx, mcy, cs * 0.24f, C(t.oc), cs * 0.085f);

            else if (gi.icon == Icon::Numerical && !txt.empty()) {
                int n = std::atoi(txt.c_str());
                drawLetter(g, W(txt), cr, cs * 0.62f, (n % 2 == 1) ? C(t.xc) : C(t.oc));   // فردي = لاعب 1، زوجي = لاعب 2
            }
            else if (!txt.empty()) {
                if (!xo) {
                    int ow = s.cell_owner(r, c);
                    drawLetter(g, W(txt), cr, cs * 0.62f, (ow == 1) ? C(t.oc) : C(t.xc));
                } else {
                    text(g, W(txt), cs * 0.5f, true, C(t.text), cr, 1, 1, true);
                }
            }
        }

        for (auto& sc : s.selected_cells()) {
        G::RectF sr = cellRect(sc.first, sc.second);
        glowRR(g, sr, 14, C(t.accent, 150), 3);
        strokeRR(g, sr, 14, C(t.hot2, 255), 3.f);
        }

    // ---- خط الفوز ----
    for (const auto& hl : s.highlights()) {
        if (hl.size() < 2) continue;
        G::RectF a = cellRect(hl.front().first, hl.front().second), z = cellRect(hl.back().first, hl.back().second);
        float x1 = a.X + cs / 2, y1 = a.Y + cs / 2, x2 = z.X + cs / 2, y2 = z.Y + cs / 2;
        float dx = x2 - x1, dy = y2 - y1, len = std::sqrt(dx * dx + dy * dy);
        if (len > 0) { dx /= len; dy /= len; x1 -= dx * cs * 0.3f; y1 -= dy * cs * 0.3f; x2 += dx * cs * 0.3f; y2 += dy * cs * 0.3f; }
        G::LinearGradientBrush lg(G::RectF(b.X, b.Y, b.Width, b.Height), C(t.hot1), C(t.hot2), G::LinearGradientModeForwardDiagonal);
        G::Pen glow(C(t.hot2, 70), 18), p(&lg, 8);
        glow.SetStartCap(G::LineCapRound); glow.SetEndCap(G::LineCapRound);
        p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound);
        g.DrawLine(&glow, x1, y1, x2, y2); g.DrawLine(&p, x1, y1, x2, y2);
    }

    // ---- شريط الحالة ----
    G::RectF pill(310, 504, 480, 44);
    std::wstring msg;
    if (s.is_over()) {
        msg = W(s.status_message());                           // "Alice wins!" أو "Draw!" من الـ engine
        gradRR(g, pill, 22, C(t.hot1, 110), C(t.hot2, 110), true);
        strokeRR(g, pill, 22, C(t.hot2, 220), 1.5f);
    }
    else {
        if (gi.icon == Icon::Word && s.current_is_human()) {
            msg = W(s.current_name()) +L" \u00B7  Pick a letter on your keyboard, then click a cell";
        } else {
            msg = L"Turn: " + W(s.current_name());
            if (xo) msg += L" (" + std::wstring(1, (wchar_t)s.player_symbol(s.current_index())) + L")";
            if (!s.current_is_human()) msg += L"  is thinking\u2026";
        }
        G::SolidBrush pb(C(t.card, 235)); fillRR(g, pill, 22, &pb);
        strokeRR(g, pill, 22, C(t.line, 200), 2.f);
    }
    text(g, msg, 14, true, C(s.is_over() ? t.onHot : t.text), pill);

        if (gi.icon == Icon::Numerical) {
        for (int pl = 0; pl < 2; ++pl) {
            auto pool = s.pool_numbers(pl);
            float px = (pl == 0) ? 90.f : 790.f;
            text(g, L"Your numbers", 13, true, C(pl == 0 ? t.xc : t.oc), G::RectF(px, 298, 220, 22));
            for (size_t k = 0; k < pool.size(); ++k) {
                int n = pool[k];
                float bx = px + (k % 3) * 74.f, by = 326.f + (k / 3) * 64.f;
                G::RectF nb(bx, by, 68, 56);
                bool used = s.number_used(n);
                bool mine = (s.current_index() == pl) && s.current_is_human() && !s.is_over();
                bool chosen = mine && s.pending_number() == n;
                int id = NUM_BASE + n;
                if (mine && !used) A.hits.push_back({ nb, id });
                G::Color col = C(pl == 0 ? t.xc : t.oc, used ? 60 : 255);
                G::SolidBrush bb(C(t.field, used ? 100 : 200)); fillRR(g, nb, 12, &bb);
                strokeRR(g, nb, 12, chosen ? C(t.accent, 255) : C(t.line, used ? 60 : 150), chosen ? 3.f : 1.5f);
                drawLetter(g, std::to_wstring(n), nb, 30.f, col);
                if (used) {
                    G::Pen sl(C(t.muted, 170), 2.f);
                    g.DrawLine(&sl, nb.X + 10, nb.Y + nb.Height - 10, nb.X + nb.Width - 10, nb.Y + 10);
                }
            }
        }
    }


    button(g, BTN_RESTART, G::RectF(350, 566, 190, 52), s.is_over() ? L"Next Round" : L"Restart", S_HOT, 16);
    button(g, BTN_MENU, G::RectF(560, 566, 190, 52), L"Main Menu", S_GHOST, 16);

    if (gi.icon == Icon::Word) {
        button(g, BTN_DICT, G::RectF(90, 300, 220, 48), L"Word list", S_GHOST, 15);

        if (!s.is_over() && s.current_is_human()) {
            G::RectF panel(90, 364, 220, 80);
            card(g, panel, 16, false);
            text(g, L"Your letter", 13, true, C(t.muted), G::RectF(panel.X, panel.Y + 8, panel.Width, 20));
            G::RectF box(panel.X + panel.Width / 2 - 22, panel.Y + 32, 44, 40);
            wchar_t pl[2] = { (wchar_t)s.picked_letter(), 0 };
            gradRR(g, box, 10, C(t.accent2), C(t.accent), true);
            text(g, pl, 22, true, C(0x0F0A26), box, 1, 1, true);
        }
    }
}

static const std::vector<std::wstring>& dictWords() {
    static std::vector<std::wstring> words;
    static bool tried = false;
    if (!tried) {
        tried = true;
        std::ifstream f("dic.txt");
        if (!f) f.open("../dic.txt");
        std::set<std::wstring> uniq;
        std::string line;
        while (std::getline(f, line)) {
            std::wstring w;
            for (unsigned char ch : line) if (std::isalpha(ch)) w += (wchar_t)std::toupper(ch);
            if (w.size() == 3) uniq.insert(w);
        }
        words.assign(uniq.begin(), uniq.end());
    }
    return words;
}

static void drawDict(G::Graphics& g) {
    const Theme& t = TH();
    A.hits.clear();                                           // اللي ورا ميتضغطش
    G::SolidBrush dimmer(C(0x05020F, 190));
    g.FillRectangle(&dimmer, -2000.f, -2000.f, 5000.f, 5000.f);

    G::RectF c(250, 40, 600, 600);
    glowRR(g, c, 24, C(t.accent2, 200), 3);
    gradRR(g, c, 24, C(t.card), C(t.bg2));
    strokeRR(g, c, 24, C(t.accent, 200), 2.f);

    const auto& all = dictWords();
    std::vector<const std::wstring*> list;
    for (const auto& w : all)
        if (A.dictFilter.empty() || w.find(A.dictFilter) != std::wstring::npos) list.push_back(&w);

    text(g, L"ALLOWED WORDS", 22, true, C(t.text), G::RectF(250, 56, 600, 36), 1, 1, true);
    text(g, std::to_wstring(list.size()) + L" of " + std::to_wstring(all.size()) +
            L" words  \u00B7  type to filter, scroll for more",
         13, false, C(t.muted), G::RectF(250, 94, 600, 24));

    // خانة الفلتر
    G::RectF ff(274, 128, 552, 40);
    G::SolidBrush fb(C(t.field)); fillRR(g, ff, 12, &fb);
    strokeRR(g, ff, 12, C(t.accent, 170), 1.5f);
    if (A.dictFilter.empty()) text(g, L"Type letters to filter...", 14, false, C(t.muted), ff);
    else                      text(g, A.dictFilter, 18, true, C(t.text), ff);

    // الشبكة
    const int COLS = 8, VIS = 12;
    const float ROW_H = 32.f, CELL_W = 64.f, GX = 284.f, GY = 184.f;
    int rows = ((int)list.size() + COLS - 1) / COLS;
    int maxScroll = std::max(0, rows - VIS);
    A.dictScroll = std::max(0, std::min(A.dictScroll, maxScroll));

    if (all.empty())
        text(g, L"dic.txt not found. Put it next to the program.", 15, true, C(t.muted), G::RectF(274, GY, 552, 200));
    else if (list.empty())
        text(g, L"No words match.", 15, true, C(t.muted), G::RectF(274, GY, 552, 200));

    for (int r = 0; r < VIS; ++r)
        for (int k = 0; k < COLS; ++k) {
            size_t idx = (size_t)(A.dictScroll + r) * COLS + k;
            if (idx >= list.size()) break;
            G::RectF cell(GX + k * CELL_W + 2, GY + r * ROW_H + 2, CELL_W - 4, ROW_H - 4);
            G::SolidBrush cb(C(t.accent2, 35)); fillRR(g, cell, 8, &cb);
            text(g, *list[idx], 14, true, C(t.text), cell);
        }

    // شريط السكرول
    if (rows > VIS) {
        G::RectF track(GX + COLS * CELL_W + 8, GY, 6, VIS * ROW_H);
        G::SolidBrush tb(C(t.line, 60)); fillRR(g, track, 3, &tb);
        float thH = std::max(24.f, track.Height * VIS / rows);
        float thY = track.Y + (track.Height - thH) * (maxScroll ? (float)A.dictScroll / maxScroll : 0.f);
        G::SolidBrush thb(C(t.accent, 200)); fillRR(g, G::RectF(track.X, thY, 6, thH), 3, &thb);
    }

    button(g, BTN_DICT_CLOSE, G::RectF(400, 578, 300, 48), L"Close", S_HOT, 17);
}