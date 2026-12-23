#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <set>
#include <utility>
#include "12-b10-bmp.h"

static std::set<std::pair<int, int>> pts;
static void cb(int x, int y, unsigned char, unsigned char, unsigned char) { pts.insert({ x, y }); }

static int run(const char *fn, int angle, bool mirror, int w, int h)
{
    bitmap bmp(fn, false);
    pts.clear();
    bmp.show(0, 0, angle, mirror, cb);
    std::set<std::pair<int, int>> expect;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int dx = mirror ? w - 1 - x : x;
            int dy = y, rx, ry;
            if (angle == 90)      { rx = dy; ry = w - 1 - dx; }
            else if (angle == 180){ rx = w - 1 - dx; ry = h - 1 - dy; }
            else if (angle == 270){ rx = h - 1 - dy; ry = dx; }
            else                  { rx = dx; ry = dy; }
            expect.insert({ rx, ry });
        }
    bool ok = (pts == expect);
    std::cout << "angle=" << angle << " mirror=" << mirror << " pts=" << pts.size()
              << " expect=" << expect.size() << " " << (ok ? "OK" : "MISMATCH") << "\n";
    return ok ? 0 : 1;
}

int main(int argc, char **argv)
{
    if (argc < 2) return 0;
    int bad = 0;
    int w = 392, h = 334;
    bad += run(argv[1], 0, false, w, h);
    bad += run(argv[1], 0, true, w, h);
    bad += run(argv[1], 90, false, w, h);
    bad += run(argv[1], 180, false, w, h);
    bad += run(argv[1], 270, false, w, h);
    bad += run(argv[1], 90, true, w, h);
    std::cout << "BAD=" << bad << "\n";
    return bad;
}
