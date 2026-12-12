#pragma once
#include "GUI_Draw_Utils.h"
#include "Games.h"

static void drawIcon(G::Graphics& g, const Theme& t, Icon ic, float x, float y, float s, bool dim) {
    int a = dim ? 90 : 255;
    G::Color line = C(t.accent2, dim ? 70 : 190), xc = C(t.xc, a), oc = C(t.oc, a), tx = C(t.text, dim ? 120 : 255);

    // خطوط شبكة n×n
    auto gridLines = [&](int n) {
        G::Pen p(line, 2.5f); p.SetStartCap(G::LineCapRound); p.SetEndCap(G::LineCapRound);
        for (int k = 1; k < n; ++k) {
            float v = s * k / n;
            g.DrawLine(&p, x + v, y + s * 0.04f, x + v, y + s * 0.96f);
            g.DrawLine(&p, x + s * 0.04f, y + v, x + s * 0.96f, y + v);
        }
    };
    // مركز الخانة (صف/عمود) في شبكة n×n
    auto cx = [&](int i, int n) { return x + s * (i + 0.5f) / n; };
    auto cy = [&](int i, int n) { return y + s * (i + 0.5f) / n; };
    auto mx = [&](int r, int c, int n) { drawX(g, cx(c, n), cy(r, n), s / n * 0.26f, xc, s * 0.065f); };
    auto mo = [&](int r, int c, int n) { drawO(g, cx(c, n), cy(r, n), s / n * 0.27f, oc, s * 0.065f); };
    auto glyph = [&](const wchar_t* str, float px, float py, float size, G::Color col) {
        text(g, str, size, true, col, G::RectF(px - size, py - size, size * 2, size * 2), 1, 1, true);
    };

    switch (ic) {
    case Icon::Classic_XO:
        gridLines(3); mx(0, 0, 3); mo(0, 2, 3); mx(1, 1, 3); mo(2, 0, 3); mx(2, 2, 3);
        break;
    
    case Icon::SUS: case Icon::Word: {
        const wchar_t* L3[3] = { ic == Icon::SUS ? L"S" : L"W", ic == Icon::SUS ? L"U" : L"I", ic == Icon::SUS ? L"S" : L"N" };
        float tw = s * 0.3f, gap = s * 0.05f, ty = y + s * 0.28f;
        for (int i = 0; i < 3; ++i) {
            G::RectF tile(x + i * (tw + gap), ty, tw, tw * 1.25f);
            G::SolidBrush b(C(t.accent2, dim ? 30 : 70)); fillRR(g, tile, s * 0.06f, &b);
            strokeRR(g, tile, s * 0.06f, line, 2.f);
            text(g, L3[i], s * 0.26f, true, (i == 1) ? oc : xc, tile, 1, 1, true);
        }
        break;
    }
    case Icon::FourInRow: {
        G::RectF board(x, y + s * 0.04f, s, s * 0.92f);
        G::SolidBrush bb(C(t.accent2, dim ? 70 : 150)); fillRR(g, board, s * 0.1f, &bb);
        float cs = s / 4.6f;
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c) {
                float px = x + s * 0.1f + c * cs + cs * 0.3f, py = board.Y + s * 0.08f + r * cs + cs * 0.3f;
                G::Color col = C(0x0F0A26, dim ? 120 : 220);
                if (r + c == 3) col = xc;
                else if (r == 3 && c < 3) col = oc;
                G::SolidBrush b(col); g.FillEllipse(&b, px, py, cs * 0.78f, cs * 0.78f);
            }
        break;
    }
    case Icon::Grid4X4:
        gridLines(4); mx(0, 0, 4); mo(1, 1, 4); mx(2, 2, 4); mo(3, 3, 4); mo(0, 3, 4);
        break;

    case Icon::Grid5X5:
        gridLines(5); mx(0, 0, 5); mo(1, 1, 5); mx(2, 2, 5); mo(3, 3, 5); mx(4, 4, 5); mo(0, 4, 5);
        break;

    case Icon::Misere: {
        gridLines(3); mx(0, 0, 3); mx(0, 1, 3); mo(1, 1, 3); mo(2, 2, 3);
        float bx = x + s * 0.80f, by = y + s * 0.80f, br = s * 0.19f;     // علامة "ممنوع"
        G::SolidBrush back(C(0x1B1040, dim ? 160 : 235)); g.FillEllipse(&back, bx - br, by - br, 2 * br, 2 * br);
        G::Pen red(C(0xFF4D6D, a), s * 0.06f); red.SetStartCap(G::LineCapRound); red.SetEndCap(G::LineCapRound);
        g.DrawEllipse(&red, bx - br, by - br, 2 * br, 2 * br);
        g.DrawLine(&red, bx - br * 0.7f, by + br * 0.7f, bx + br * 0.7f, by - br * 0.7f);
        break;
    }
    case Icon::Diamond: {
        G::PointF d[4] = { {x + s / 2, y + s * 0.02f}, {x + s * 0.98f, y + s / 2}, {x + s / 2, y + s * 0.98f}, {x + s * 0.02f, y + s / 2} };
        G::Pen p(line, 2.5f); p.SetLineJoin(G::LineJoinRound);
        g.DrawPolygon(&p, d, 4);
        g.DrawLine(&p, x + s / 2, y + s * 0.02f, x + s / 2, y + s * 0.98f);
        g.DrawLine(&p, x + s * 0.02f, y + s / 2, x + s * 0.98f, y + s / 2);
        drawX(g, x + s / 2, y + s / 2, s * 0.09f, xc, s * 0.065f);
        drawO(g, x + s / 2, y + s * 0.27f, s * 0.08f, oc, s * 0.06f);
        drawX(g, x + s * 0.27f, y + s / 2, s * 0.07f, xc, s * 0.06f);
        break;
    }
    case Icon::Pyramid: {
        float cs = s / 5.4f, gap = cs * 0.12f;
        for (int r = 0; r < 3; ++r) {
            int n = 1 + 2 * r;                                   // صف 1 فيه خانة، 2 فيه 3، 3 فيه 5
            float rowW = n * cs + (n - 1) * gap;
            float sx = x + (s - rowW) / 2, sy = y + s * 0.12f + r * (cs + gap) * 1.25f;
            for (int c = 0; c < n; ++c) {
                G::RectF cell(sx + c * (cs + gap), sy, cs, cs);
                strokeRR(g, cell, cs * 0.2f, line, 2.f);
                if (r == 0) drawX(g, cell.X + cs / 2, cell.Y + cs / 2, cs * 0.24f, xc, cs * 0.18f);
                if (r == 1 && c == 1) drawO(g, cell.X + cs / 2, cell.Y + cs / 2, cs * 0.26f, oc, cs * 0.18f);
                if (r == 2 && c == 2) drawX(g, cell.X + cs / 2, cell.Y + cs / 2, cs * 0.24f, xc, cs * 0.18f);
            }
        }
        break;
    }
    case Icon::Numerical:
        gridLines(3);
        glyph(L"1", cx(0, 3), cy(0, 3), s * 0.17f, xc); glyph(L"5", cx(1, 3), cy(1, 3), s * 0.17f, oc);
        glyph(L"9", cx(2, 3), cy(2, 3), s * 0.17f, xc); glyph(L"3", cx(2, 3), cy(0, 3), s * 0.17f, oc);
        break;
    case Icon::Memory:
        gridLines(3);
        glyph(L"?", cx(1, 3), cy(0, 3), s * 0.2f, tx); glyph(L"?", cx(0, 3), cy(1, 3), s * 0.2f, tx);
        glyph(L"?", cx(2, 3), cy(2, 3), s * 0.2f, tx); mx(1, 1, 3); mo(0, 0, 3);
        break;
    case Icon::Infinity: {
        G::LinearGradientBrush lg(G::RectF(x, y, s, s), C(t.accent, a), C(t.hot1, a), G::LinearGradientModeHorizontal);
        G::Pen p(&lg, s * 0.1f);
        g.DrawEllipse(&p, x + s * 0.03f, y + s * 0.3f, s * 0.5f, s * 0.4f);
        g.DrawEllipse(&p, x + s * 0.47f, y + s * 0.3f, s * 0.5f, s * 0.4f);
        break; }
    }
}