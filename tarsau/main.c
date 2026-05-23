#include "tarsau.h"

int main(int argc, char *argv[])
{
	if (argc < 3) { print_usage(); return 1;}

	if (strcmp(argv[1], "-b") == 0) {
		char *files[MAX_FILES];
		int count = 0;
		char *output = DEFAULT_OUTPUT;

		for (int i = 2; i < argc; i++) {
			if (strcmp(argv[i], "-o") == 0) {
				if (i + 1 >= argc) {
					fprintf(stderr, "Hata: -o'dan sonra dosya adi gerekli!\n");
					return 1;
				}
				output = argv[++i];
			} else {
				if (count >= MAX_FILES) {
					fprintf(stderr, "Hata: En fazla %d dosya!\n", MAX_FILES);
					return 1;
				}
				files[count++] = argv[i];
			}
		}
		if (count == 0) { fprintf(stderr, "Hata: Dosya belirtilmedi!\n"); return 1; }
		return build_archive(count, files, output);
	}
	if (strcmp(argv[1], "-a") == 0) {
		if (argc < 3 || argc > 4) { print_usage(); return 1; }
		const char *dest = (argc == 4) ? argv[3] : ".";
		return extract_archive(argv[2], dest);
	}
	fprintf(stderr, "Hata: Gecersiz parametre '%s'\n", argv[1]);
	print_usage();
	return 1;
}
