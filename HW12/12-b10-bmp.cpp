#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

#include "12-b10-bmp.h"

/***************************************************************************
  函数功能：构造函数，读取并解析指定 bmp 文件，解码出 RGB 像素缓冲
  参数：filename  图片文件名（可带路径）
        is_debug  是否输出调试信息（本作业不要求实现）
  返回值：无
***************************************************************************/
bitmap::bitmap(const char *const filename, const bool is_debug)
    : is_debug(is_debug), m_buffer(0), m_width(0), m_height(0), m_ok(false)
{
    ifstream fin(filename, ios::binary);
    if (!fin)
        return;

    bmp_file_header fh;
    bmp_info_header ih;
    fin.read((char *)&fh, sizeof(fh));
    fin.read((char *)&ih, sizeof(ih));

    if (fh.type != 0x4D42) // 'BM'
        return;

    m_width = ih.width;
    m_height = ih.height;
    if (m_width <= 0 || m_height <= 0)
        return;

    /* 读取调色板（1/4/8 位色图） */
    unsigned int palette_count = ih.colors_used;
    if (palette_count == 0) {
        if (ih.bit_count == 1)
            palette_count = 2;
        else if (ih.bit_count == 4)
            palette_count = 16;
        else if (ih.bit_count == 8)
            palette_count = 256;
        else
            palette_count = 0;
    }

    bmp_palette_entry *palette = new bmp_palette_entry[palette_count];
    if (palette_count > 0)
        fin.read((char *)palette, palette_count * sizeof(bmp_palette_entry));

    /* 每行像素字节数按 4 字节对齐 */
    int row_bytes = ((m_width * ih.bit_count + 31) / 32) * 4;
    unsigned char *row = new unsigned char[row_bytes];
    m_buffer = new unsigned char[m_width * m_height * 3];

    for (int y = 0; y < m_height; y++) {
        /* BMP 像素自下而上存放，源最后一行对应缓冲第 0 行 */
        fin.seekg(fh.off_bits + (long)(m_height - 1 - y) * row_bytes, ios::beg);
        fin.read((char *)row, row_bytes);

        for (int x = 0; x < m_width; x++) {
            unsigned char r = 0, g = 0, b = 0;

            if (ih.bit_count == 1) {
                unsigned char idx = (row[x / 8] >> (7 - (x % 8))) & 1;
                r = palette[idx].red;
                g = palette[idx].green;
                b = palette[idx].blue;
            } else if (ih.bit_count == 4) {
                unsigned char idx = (x % 2 == 0) ? (row[x / 2] >> 4) & 0x0F : row[x / 2] & 0x0F;
                r = palette[idx].red;
                g = palette[idx].green;
                b = palette[idx].blue;
            } else if (ih.bit_count == 8) {
                unsigned char idx = row[x];
                r = palette[idx].red;
                g = palette[idx].green;
                b = palette[idx].blue;
            } else if (ih.bit_count == 24) {
                b = row[x * 3];
                g = row[x * 3 + 1];
                r = row[x * 3 + 2];
            } else if (ih.bit_count == 32) {
                b = row[x * 4];
                g = row[x * 4 + 1];
                r = row[x * 4 + 2];
            }

            int dst = (y * m_width + x) * 3;
            m_buffer[dst] = r;
            m_buffer[dst + 1] = g;
            m_buffer[dst + 2] = b;
        }
    }

    delete[] row;
    delete[] palette;
    m_ok = true;
}

/***************************************************************************
  函数功能：析构函数，释放解码缓冲
  参数：无
  返回值：无
***************************************************************************/
bitmap::~bitmap()
{
    delete[] m_buffer;
}

/***************************************************************************
  函数功能：按起点坐标、旋转角、镜像方式，逐点回调画点函数还原图像
  参数：top_left_x, top_left_y  图片左上角在 cmd 窗口中的坐标
        angle                  逆时针旋转角：0/90/180/270
        is_mirror              是否左右镜像
        draw_point             画点回调函数 (x, y, red, green, blue)
  返回值：0 成功，-1 图像数据无效
***************************************************************************/
int bitmap::show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
                 void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const
{
    if (!m_ok || m_buffer == 0)
        return -1;

    for (int y = 0; y < m_height; y++) {
        for (int x = 0; x < m_width; x++) {
            int dx = x;
            int dy = y;
            if (is_mirror)
                dx = m_width - 1 - x;

            int rx, ry;
            switch (angle) {
            case 90:
                rx = dy;
                ry = m_width - 1 - dx;
                break;
            case 180:
                rx = m_width - 1 - dx;
                ry = m_height - 1 - dy;
                break;
            case 270:
                rx = m_height - 1 - dy;
                ry = dx;
                break;
            default:
                rx = dx;
                ry = dy;
                break;
            }

            int dst = (y * m_width + x) * 3;
            draw_point(top_left_x + rx, top_left_y + ry, m_buffer[dst], m_buffer[dst + 1], m_buffer[dst + 2]);
        }
    }
    return 0;
}
