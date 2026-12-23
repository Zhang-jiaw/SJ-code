#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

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

int main(void)
{
	char name[1024];
	unsigned char buf[16];
	FILE *fin;
	long offset = 0;
	int i;
	size_t n;

	fprintf(stderr, "文件格式示例如下：\n");
	fprintf(stderr, "  a.txt                     : 相对路径格式\n");
	fprintf(stderr, "  ..\\data\\b.dat            : 相对路径格式\n");
	fprintf(stderr, "  C:\\Windows\\System32\\c.dat : 绝对路径格式\n");
	fprintf(stderr, "请输入文件名 : ");

	if (fgets(name, sizeof(name), stdin) == NULL) return 0;
	{
		size_t l = strlen(name);
		if (l > 0 && name[l - 1] == '\n') name[l - 1] = '\0';
		l = strlen(name);
		if (l > 0 && name[l - 1] == '\r') name[l - 1] = '\0';
	}
	cleanName(name);

	fin = fopen(name, "rb");
	if (fin == NULL) {
		fprintf(stderr, "打开失败!\n");
		return 0;
	}

	while (1) {
		n = fread(buf, 1, 16, fin);
		if (n == 0) break;

		printf("%08lX:  ", offset);

		for (i = 0; i < 16; i++) {
			if (i < (int)n) {
				printf("%02X", (unsigned int)buf[i]);
			} else {
				printf("  ");
			}
			if (i == 7) {
				if (n > 8) {
					printf(" - ");
				} else {
					printf("   ");
				}
			} else if (i != 15) {
				printf(" ");
			}
		}

		printf("  ");
		for (i = 0; i < (int)n; i++) {
			int c = (int)buf[i];
			if (c >= 33 && c <= 126) {
				putchar(c);
			} else {
				putchar('.');
			}
		}
		printf("\n");

		offset += (long)n;
	}

	fclose(fin);
	return 0;
}