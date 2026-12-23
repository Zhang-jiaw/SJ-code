#pragma once

// 不允许包含 <Windows.h>/<Wingdi.h>，否则扣 20 分，结构体按需自行定义

#pragma pack(push, 1)
// BMP 文件头（14 字节）
struct bmp_file_header {
    unsigned short type;        // 标识，应为 'BM'
    unsigned int   size;        // 文件大小
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int   off_bits;    // 像素数据偏移
};

// BMP 信息头（40 字节，BITMAPINFOHEADER）
struct bmp_info_header {
    unsigned int   size;
    int            width;       // 图像宽度（像素）
    int            height;      // 图像高度（像素，正数表示自下而上）
    unsigned short planes;      // 平面数，恒为 1
    unsigned short bit_count;   // 位深：1/4/8/24/32
    unsigned int   compression; // 压缩方式，0 为不压缩
    unsigned int   size_image;  // 像素数据大小
    int            x_pels;
    int            y_pels;
    unsigned int   colors_used;     // 使用的调色板条目数，0 表示按位深默认
    unsigned int   colors_important;
};

// 调色板条目（4 字节，B、G、R、保留）
struct bmp_palette_entry {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char reserved;
};
#pragma pack(pop)

class bitmap {
  private:
    const bool is_debug;
    unsigned char *m_buffer;    // 解码后的 RGB 缓冲，按行从上到下存放，每像素 3 字节
    int m_width;
    int m_height;
    bool m_ok;

  public:
    bitmap(const char *const filename, const bool is_debug);
    ~bitmap();
    int show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
             void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const;
};
