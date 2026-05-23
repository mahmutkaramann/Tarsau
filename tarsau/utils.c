#include "tarsau.h"

int is_text_file(const char *path)
{
	FILE *fp = fopen(path, "rb");
	if (!fp) return 0;
	int ch;
	while ((ch = fgetc(fp)) != EOF) {
		if (ch == 0x09 || ch == 0x0A || ch == 0x0D) continue;
		if (ch < 0x20 || ch == 0x7F) { fclose(fp); return 0; }
	}
	fclose(fp);
	return 1;
}

int make_dirs(const char *path)
{
	char tmp[4096];
	snprintf(tmp, sizeof(tmp), "%s", path);
	size_t len = strlen(tmp);
	if (len > 0 && tmp[len-1] == '/') tmp[len-1] = '\0';
	for (char *p = tmp + 1; *p; p++) {
		if (*p == '/') {
			*p = '\0';
			if (mkdir(tmp, 0755) != 0 && errno != EEXIST) {perror(tmp); return -1; }
			*p = '/';
		}
	}
	if (mkdir(tmp, 0755) != 0 && errno != EEXIST) { perror(tmp); return -1; }
	return 0;
}

void print_usage(void)
{
	printf("Kullanim:\n");
	printf("  tarsau -b dosya1 [dosya2 ...] [-o cikti.sau]\n");
	printf("  tarsau -a arsiv.sau [hedef_dizin]\n");
}
