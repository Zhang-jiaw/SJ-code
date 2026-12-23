#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include "12-b10-bmp.h"

struct P { int x, y; unsigned char r, g, b; };
static std::vector<P> pts;
static void cb(int x, int y, unsigned char r, unsigned char g, unsigned char b)
{
    pts.push_back({ x, y, r, g, b });
}

int main(int argc, char **argv)
{
    if (argc < 2) return 0;
    bitmap bmp(argv[1], false);
    int ret = bmp.show(0, 0, 0, false, cb);
    std::cout << "ret=" << ret << " points=" << pts.size() << "\n";
    if (!pts.empty()) {
        const P &p = pts[0];
        std::cout << "first=" << (int)p.r << "," << (int)p.g << "," << (int)p.b << "\n";
        const P &q = pts.back();
        std::cout << "last=" << (int)q.r << "," << (int)q.g << "," << (int)q.b << "\n";
    }
    return 0;
}
