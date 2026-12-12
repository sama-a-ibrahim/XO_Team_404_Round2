#pragma once
#define NOMINMAX
#include <windows.h>
#include <algorithm>
using std::max;
using std::min;
#include <objidl.h>
#include <gdiplus.h>

namespace G = Gdiplus;

static const float VW = 1100.f, VH = 680.f;

struct Theme {
    const wchar_t* name;
    unsigned bg1, bg2, glow, accent, accent2, card, line, text, muted, hot1, hot2, xc, oc, field;
};
static const Theme THEMES[2] = {
    { L"Neon Violet", 0x1B1040, 0x0F0A26, 0xE11D74, 0x5EEAD4, 0xA78BFA, 0x2B1B63, 0x8E7AD6, 0xFFFFFF, 0xB8A9E8,
      0xE11D74, 0xF0561E, 0xE879F9, 0x5EEAD4, 0x0F0A26 },
    { L"Sunset",      0x2A0E3A, 0x160822, 0xFF9A3C, 0xFF9A3C, 0xFF7AB0, 0x4A1A55, 0xC88AB0, 0xFFFFFF, 0xD8B4D0,
      0xE8337A, 0xF0702A, 0xFFD166, 0xFF7AB0, 0x160822 }
};
static G::Color C(unsigned rgb, int a = 255) {
    return G::Color((BYTE)a, (BYTE)((rgb >> 16) & 255), (BYTE)((rgb >> 8) & 255), (BYTE)(rgb & 255));
}