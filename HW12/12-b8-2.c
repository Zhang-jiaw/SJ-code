#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int readAll(const char *name, unsigned char **buf, long *len)
{
    FILE *fp = fopen(name, "rb");
    long n;
    unsigned char *p;

    if (fp == NULL)
        return -1;
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return -2; }
    n = ftell(fp);
    if (n < 0) { fclose(fp); return -2; }
    if (fseek(fp, 0, SEEK_SET) != 0) { fclose(fp); return -2; }

    p = (unsigned char *)malloc((size_t)(n > 0 ? n : 1) * sizeof(unsigned char));
    if (p == NULL) { fclose(fp); return -2; }
    if (n > 0 && fread(p, 1, (size_t)n, fp) != (size_t)n) {
        free(p);
        fclose(fp);
        return -2;
    }
    fclose(fp);
    *buf = p;
    *len = n;
    return 0;
}

static int detect(const unsigned char *buf, long len, int *crlfCount, int *lfCount)
{
    long i;
    int hasCrlf = 0, hasLf = 0;
    *crlfCount = 0;
    *lfCount = 0;

    for (i = 0; i < len; i++) {
        if (buf[i] == 0x0A) {
            if (i > 0 && buf[i - 1] == 0x0D) {
                hasCrlf = 1;
                (*crlfCount)++;
            } else {
                hasLf = 1;
                (*lfCount)++;
            }
        }
    }
    if (hasCrlf && hasLf)
        return 0;
    if (hasCrlf)
        return 1;
    if (hasLf)
        return 2;
    return 0;
}

int main(int argc, char *argv[])
{
    unsigned char *buf = NULL;
    long len = 0;
    int crlfCount, lfCount, type;

    if (argc < 2)
        return 0;

    if (strcmp(argv[1], "--check") == 0) {
        int r;
        if (argc != 3)
            return 0;
        r = readAll(argv[2], &buf, &len);
        if (r == -1) {
            printf("文件打开失败\n");
            return 0;
        }
        if (r == -2) {
            printf("文件打开失败\n");
            return 0;
        }
        type = detect(buf, len, &crlfCount, &lfCount);
        free(buf);
        if (type == 1)
            printf("Windows格式\n");
        else if (type == 2)
            printf("Linux格式\n");
        else
            printf("文件格式无法识别\n");
    } else if (strcmp(argv[1], "--convert") == 0) {
        int r;
        FILE *out = NULL;
        long i;
        int changed = 0;

        if (argc != 5)
            return 0;
        r = readAll(argv[3], &buf, &len);
        if (r == -1 || r == -2) {
            printf("文件打开失败\n");
            return 0;
        }
        type = detect(buf, len, &crlfCount, &lfCount);

        if (strcmp(argv[2], "wtol") == 0) {
            if (type != 1) {
                printf("文件格式无法识别\n");
                free(buf);
                return 0;
            }
            out = fopen(argv[4], "wb");
            if (out == NULL) {
                printf("文件打开失败\n");
                free(buf);
                return 0;
            }
            for (i = 0; i < len; i++) {
                if (buf[i] == 0x0D && i + 1 < len && buf[i + 1] == 0x0A) {
                    fputc(0x0A, out);
                    i++;
                    changed++;
                } else {
                    fputc(buf[i], out);
                }
            }
            fclose(out);
            printf("转换完成，去除%d个0x0D\n", changed);
        } else if (strcmp(argv[2], "ltow") == 0) {
            if (type != 2) {
                printf("文件格式无法识别\n");
                free(buf);
                return 0;
            }
            out = fopen(argv[4], "wb");
            if (out == NULL) {
                printf("文件打开失败\n");
                free(buf);
                return 0;
            }
            for (i = 0; i < len; i++) {
                if (buf[i] == 0x0A) {
                    fputc(0x0D, out);
                    fputc(0x0A, out);
                    changed++;
                } else {
                    fputc(buf[i], out);
                }
            }
            fclose(out);
            printf("转换完成，加入%d个0x0D\n", changed);
        }
        free(buf);
    }

    return 0;
}
