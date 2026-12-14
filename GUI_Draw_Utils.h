#pragma once
#include "GUI_Theme.h"
#include <cwctype>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <cmath>


static std::wstring W(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], n);
    w.resize(n - 1);
    return w;
}
static std::string U(const std::wstring& w) {
    if (w.empty()) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, &s[0], n, nullptr, nullptr);
    s.resize(n - 1);
    return s;
}
static std::wstring upper(std::wstring s) {
    for (auto& ch : s) ch = (wchar_t)std::towupper(ch);
    return s;
}
static std::unique_ptr<G::FontFamily> g_bodyFam, g_headFam;
static std::map<int, std::unique_ptr<G::Font>> g_fonts;   // كاش للخطوط

static void initFonts() {
    g_bodyFam = std::make_unique<G::FontFamily>(L"Segoe UI");
    auto head = std::make_unique<G::FontFamily>(L"Bahnschrift");
    if (head->IsAvailable()) g_headFam = std::move(head);
    else g_headFam = std::make_unique<G::FontFamily>(L"Segoe UI");
}
static G::Font* font(float size, bool bold, bool head) {
    int key = (int)(size * 10) * 4 + (bold ? 2 : 0) + (head ? 1 : 0);
    auto it = g_fonts.find(key);
    if (it != g_fonts.end()) return it->second.get();
    auto f = std::make_unique<G::Font>(head ? g_headFam.get() : g_bodyFam.get(), size,
                                       bold ? G::FontStyleBold : G::FontStyleRegular, G::UnitPixel);
    G::Font* raw = f.get();
    g_fonts[key] = std::move(f);
    return raw;
}

// ha: 0 شمال 1 وسط 2 يمين | va: 0 فوق 1 وسط 2 تحت
static void text(G::Graphics& g, const std::wstring& s, float size, bool bold, G::Color col, G::RectF r,
                 int ha = 1, int va = 1, bool head = false, bool wrap = false) {
    G::StringFormat sf;
    sf.SetAlignment(ha == 0 ? G::StringAlignmentNear : ha == 1 ? G::StringAlignmentCenter : G::StringAlignmentFar);
    sf.SetLineAlignment(va == 0 ? G::StringAlignmentNear : va == 1 ? G::StringAlignmentCenter : G::StringAlignmentFar);
    if (!wrap) sf.SetFormatFlags(G::StringFormatFlagsNoWrap);
    G::SolidBrush b(col);
    g.DrawString(s.c_str(), -1, font(size, bold, head), r, &sf, &b);
}

// نص بمسافات بين الحروف (للعناوين)
static void spacedText(G::Graphics& g, const std::wstring& s, float size, bool bold, G::Color col,
                       float cx, float cy, float spacing) {
    G::Font* f = font(size, bold, true);
    G::StringFormat sf(G::StringFormat::GenericTypographic());
    std::vector<float> adv;
    float total = 0;
    for (wchar_t ch : s) {
        G::RectF box;
        g.MeasureString(&ch, 1, f, G::PointF(0, 0), &sf, &box);
        float a = (ch == L' ') ? size * 0.35f : box.Width;
        adv.push_back(a);
        total += a + spacing;
    }
    total -= spacing;
    float x = cx - total / 2.f;
    float y = cy - f->GetHeight(&g) / 2.f;
    G::SolidBrush b(col);
    for (size_t i = 0; i < s.size(); ++i) {
        g.DrawString(&s[i], 1, f, G::PointF(x, y), &sf, &b);
        x += adv[i] + spacing;
    }
}
static void rrect(G::GraphicsPath& p, G::RectF r, float rad) {   // مستطيل بحواف مدورة
    float d = rad * 2;
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    p.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    p.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    p.CloseFigure();
}
static void fillRR(G::Graphics& g, G::RectF r, float rad, G::Brush* b) {
    G::GraphicsPath p; rrect(p, r, rad); g.FillPath(b, &p);
}
static void strokeRR(G::Graphics& g, G::RectF r, float rad, G::Color c, float w) {
    G::GraphicsPath p; rrect(p, r, rad); G::Pen pen(c, w); g.DrawPath(&pen, &p);
}
static void gradRR(G::Graphics& g, G::RectF r, float rad, G::Color c1, G::Color c2, bool horizontal = false) {
    G::LinearGradientBrush b(r, c1, c2, horizontal ? G::LinearGradientModeHorizontal : G::LinearGradientModeForwardDiagonal);
    fillRR(g, r, rad, &b);
}
static void glowRR(G::Graphics& g, G::RectF r, float rad, G::Color c, int layers = 4) {   // توهج حوالين مستطيل
    for (int i = layers; i >= 1; --i)
        strokeRR(g, r, rad, G::Color((BYTE)(c.GetA() * 0.16f), c.GetR(), c.GetG(), c.GetB()), (float)i * 4.f);
}
static void chip(G::Graphics& g, const std::wstring& s, G::RectF r, G::Color fill, G::Color border, G::Color txt, float fs = 12) {
    G::SolidBrush b(fill); fillRR(g, r, r.Height / 2, &b);
    strokeRR(g, r, r.Height / 2, border, 1.f);
    text(g, s, fs, true, txt, r);
}
static void drawX(G::Graphics& g, float cx, float cy, float h, G::Color c, float w) {
    G::Pen glow(G::Color((BYTE)(c.GetA() * 0.2f), c.GetR(), c.GetG(), c.GetB()), w + 8);
    G::Pen p(c, w);
    for (G::Pen* pen : { &glow, &p }) {
        pen->SetStartCap(G::LineCapRound); pen->SetEndCap(G::LineCapRound);
        g.DrawLine(pen, cx - h, cy - h, cx + h, cy + h);
        g.DrawLine(pen, cx - h, cy + h, cx + h, cy - h);
    }
}
static void drawO(G::Graphics& g, float cx, float cy, float r, G::Color c, float w) {
    G::Pen glow(G::Color((BYTE)(c.GetA() * 0.2f), c.GetR(), c.GetG(), c.GetB()), w + 8);
    G::Pen p(c, w);
    g.DrawEllipse(&glow, cx - r, cy - r, 2 * r, 2 * r);
    g.DrawEllipse(&p, cx - r, cy - r, 2 * r, 2 * r);
}
// S مرسومة بقوس واحد بيتلوى (منحنى Bezier) + توهج
static void drawS(G::Graphics& g, float cx, float cy, float h, G::Color c, float w) {
    G::Pen glow(G::Color((BYTE)(c.GetA() * 0.2f), c.GetR(), c.GetG(), c.GetB()), w + 8);
    G::Pen p(c, w);
    for (G::Pen* pen : { &glow, &p }) {
        pen->SetStartCap(G::LineCapRound); pen->SetEndCap(G::LineCapRound);
        pen->SetLineJoin(G::LineJoinRound);
        g.DrawBezier(pen,
            G::PointF(cx + h * 0.85f, cy - h * 0.75f), G::PointF(cx - h * 0.2f, cy - h * 1.5f),
            G::PointF(cx - h * 1.1f, cy - h * 0.35f), G::PointF(cx, cy));
        g.DrawBezier(pen,
            G::PointF(cx, cy), G::PointF(cx + h * 1.1f, cy + h * 0.35f),
            G::PointF(cx + h * 0.2f, cy + h * 1.5f), G::PointF(cx - h * 0.85f, cy + h * 0.75f));
    }
}

// U مرسومة: عمودين + قوس من تحت
static void drawU(G::Graphics& g, float cx, float cy, float h, G::Color c, float w) {
    G::Pen glow(G::Color((BYTE)(c.GetA() * 0.2f), c.GetR(), c.GetG(), c.GetB()), w + 8);
    G::Pen p(c, w);
    for (G::Pen* pen : { &glow, &p }) {
        pen->SetStartCap(G::LineCapRound); pen->SetEndCap(G::LineCapRound);
        pen->SetLineJoin(G::LineJoinRound);
        float r = h * 0.8f;
        g.DrawLine(pen, cx - r, cy - h, cx - r, cy + h - r);
        g.DrawLine(pen, cx + r, cy - h, cx + r, cy + h - r);
        g.DrawArc(pen, cx - r, cy + h - 2 * r, 2 * r, 2 * r, 0.f, 180.f);
    }
}
static void drawLetter(G::Graphics& g, const std::wstring& s, G::RectF cell, float size, G::Color c) {
    G::GraphicsPath path;
    G::StringFormat sf;
    sf.SetAlignment(G::StringAlignmentCenter);
    sf.SetLineAlignment(G::StringAlignmentCenter);
    path.AddString(s.c_str(), -1, g_headFam.get(), G::FontStyleBold, size, cell, &sf);

    // توهج ناعم (نفس أسلوب drawX/drawO)
    G::Pen glow(G::Color((BYTE)(c.GetA() * 0.2f), c.GetR(), c.GetG(), c.GetB()), 9.f);
    glow.SetLineJoin(G::LineJoinRound);
    g.DrawPath(&glow, &path);

    // الحرف نفسه بلون اللاعب
    G::SolidBrush b(c);
    g.FillPath(&b, &path);
    G::Pen edge(c, 2.f); edge.SetLineJoin(G::LineJoinRound);
    g.DrawPath(&edge, &path);
}