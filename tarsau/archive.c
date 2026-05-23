#include "tarsau.h"

static long file_size(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0) return -1;
    return (long)st.st_size;
}

static mode_t file_perms(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0) return 0;
    return st.st_mode & 0777;
}

static int copy_content(FILE *dst, const char *src_path)
{
    FILE *src = fopen(src_path, "rb");
    if (!src) { fprintf(stderr, "Hata: '%s' acilamadi!\n", src_path); return -1; }
    char buf[65536]; size_t n;
    while ((n = fread(buf, 1, sizeof(buf), src)) > 0)
        fwrite(buf, 1, n, dst);
    fclose(src);
    return 0;
}

int build_archive(int file_count, char *files[], const char *output)
{
    FileEntry entries[MAX_FILES];
    long total = 0;

    for (int i = 0; i < file_count; i++) {
        if (!is_text_file(files[i])) {
            fprintf(stderr, "%s giris dosyasinin formati uyumsuzdur!\n", files[i]);
            return 1;
        }
        long sz = file_size(files[i]);
        if (sz < 0) { fprintf(stderr, "Hata: '%s' okunamadi!\n", files[i]); return 1; }
        total += sz;
        if (total > MAX_TOTAL_SIZE) { fprintf(stderr, "Hata: 200 MB siniri asildi!\n"); return 1; }
        strncpy(entries[i].name, files[i], 511);
        entries[i].size  = sz;
        entries[i].perms = file_perms(files[i]);
    }

    char index_buf[65536]; int index_len = 0;
    for (int i = 0; i < file_count; i++) {
        index_len += snprintf(index_buf + index_len, sizeof(index_buf) - index_len,
                              "|%s,%04o,%ld|", entries[i].name,
                              (unsigned int)entries[i].perms, entries[i].size);
    }

    FILE *out = fopen(output, "wb");
    if (!out) { fprintf(stderr, "Hata: '%s' olusturulamadi!\n", output); return 1; }

    char size_field[11];
    snprintf(size_field, sizeof(size_field), "%010d", index_len);
    fwrite(size_field, 1, 10, out);
    fwrite(index_buf, 1, index_len, out);
    for (int i = 0; i < file_count; i++) copy_content(out, entries[i].name);

    fclose(out);
    printf("Dosyalar birlestirildi.\n");
    return 0;
}
