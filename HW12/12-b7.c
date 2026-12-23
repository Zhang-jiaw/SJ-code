#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

static int hexValue(char c)
{
	if (c >= '0' && c <= '9') return c - '0';
	if (c >= 'A' && c <= 'F') return c - 'A' + 10;
	if (c >= 'a' && c <= 'f') return c - 'a' + 10;
	return -1;
}

static void cleanName(char *s)
{
	int len = (int)strlen(s);
	int b = 0, e = len - 1;
	while (b <= e && (s[b] == ' ' || s[b] == '\t')) b++;
	while (e >= b && (s[e] == ' ' || s[e] == '\t')) e--;
	if (b <= e && s[b] == '"' && s[e] == '"') { b++; e--; }
	{
		int n = e - b + 1;
		int i;
		if (n < 0) n = 0;
		for (i = 0; i < n; i++) s[i] = s[b + i];
		s[n] = '\0';
	}
}

static void stripNewline(char *s)
{
	size_t l = strlen(s);
	if (l > 0 && s[l - 1] == '\n') s[l - 1] = '\0';
	l = strlen(s);
	if (l > 0 && s[l - 1] == '\r') s[l - 1] = '\0';
}

int main(void)
{
	char hexName[1024];
	char outName[1024];
	char line[1024];
	FILE *fin;
	FILE *fout;
	int first = 1;
	int i;

	fprintf(stderr, "文件格式示例如下：\n");
	fprintf(stderr, "  a.hex                     : 相对路径格式\n");
	fprintf(stderr, "  ..\\data\\b.txt            : 相对路径格式\n");
	fprintf(stderr, "  C:\\Windows\\System32\\c.hex : 绝对路径格式\n");
	fprintf(stderr, "请输入被转换的hex格式文件 : ");

	if (fgets(hexName, sizeof(hexName), stdin) == NULL) return 0;
	stripNewline(hexName);
	cleanName(hexName);

	fprintf(stderr, "请输入转换后文件\n: ");
	if (fgets(outName, sizeof(outName), stdin) == NULL) return 0;
	stripNewline(outName);
	cleanName(outName);

	fin = fopen(hexName, "rb");
	if (fin == NULL) {
		fprintf(stderr, "打开失败!\n");
		return 0;
	}

	fout = fopen(outName, "wb");
	if (fout == NULL) {
		fprintf(stderr, "创建失败!\n");
		fclose(fin);
		return 0;
	}

	while (fgets(line, sizeof(line), fin) != NULL) {
		int len = (int)strlen(line);
		int start = 0;
		if (len > 0 && line[len - 1] == '\n') {
			line[len - 1] = '\0';
			len--;
		}
		if (len > 0 && line[len - 1] == '\r') {
			line[len - 1] = '\0';
			len--;
		}

		if (first) {
			if (len >= 3 &&
				(unsigned char)line[0] == 0xEF &&
				(unsigned char)line[1] == 0xBB &&
				(unsigned char)line[2] == 0xBF) {
				start = 3;
			}
			first = 0;
		}

		for (i = 0; i < 16; i++) {
			int pos;
			int h1, h2;
			if (i <= 7) {
				pos = 11 + 3 * i;
			} else {
				pos = 13 + 3 * i;
			}
			pos += start;

			if (pos + 1 >= len) break;

			h1 = hexValue(line[pos]);
			h2 = hexValue(line[pos + 1]);
			if (h1 < 0 || h2 < 0) break;

			fputc((int)((unsigned char)((h1 << 4) | h2)), fout);
		}
	}

	fclose(fin);
	fclose(fout);
	return 0;
}