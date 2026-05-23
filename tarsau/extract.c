#include "tarsau.h"

static int parse_index(char *buf, FileEntry *e, int max)
{
    int count = 0; char *p = buf;
    while (*p == '|' && count < max) {
        p++;
        char *end = strchr(p, '|'); if (!end) break; *end = '\0';
        char *nm = strtok(p, ","), *pr = strtok(NULL, ","), *sz = strtok(NULL, ",");
        if (!nm || !pr || !sz) { fprintf(stderr, "Arsiv dosyasi uygunsuz veya bozuk!\n"); return -1; }
        strncpy(e[count].name, nm, 511);
        e[count].perms = (mode_t)strtol(pr, NULL, 8);
        e[count].size  = atol(sz);
        count++; p = end + 1;
    }
    return count;
}

int extract_archive(const char *archive, const char *dest_dir)
{
    FILE *fp = fopen(archive, "rb");
    if (!fp) { fprintf(stderr, "Arsiv dosyasi uygunsuz veya bozuk!\n"); return 1; }

    char sf[11] = {0};
    if (fread(sf, 1, 10, fp) != 10) { fprintf(stderr, "Arsiv dosyasi uygunsuz veya bozuk!\n"); fclose(fp); return 1; }
    long isz = strtol(sf, NULL, 10);
    if (isz <= 0) { fprintf(stderr, "Arsiv dosyasi uygunsuz veya bozuk!\n"); fclose(fp); return 1; }

    char *ibuf = malloc(isz + 1);
    fread(ibuf, 1, isz, fp); ibuf[isz] = '\0';

    FileEntry entries[MAX_FILES];
    int count = parse_index(ibuf, entries, MAX_FILES);
    free(ibuf);
    if (count <= 0) { fclose(fp); return 1; }

    if (strcmp(dest_dir, ".") != 0) make_dirs(dest_dir);

    char path[4096], buf[65536];
    for (int i = 0; i < count; i++) {
        const char *bn = strrchr(entries[i].name, '/');
        bn = bn ? bn + 1 : entries[i].name;
        if (strcmp(dest_dir, ".") == 0) snprintf(path, sizeof(path), "%s", bn);
        else snprintf(path, sizeof(path), "%s/%s", dest_dir, bn);

        FILE *out = fopen(path, "wb");
        if (!out) { fprintf(stderr, "Hata: '%s' yazılamadi!\n", path); fclose(fp); return 1; }

        long rem = entries[i].size;
        while (rem > 0) {
            size_t tr = rem > (long)sizeof(buf) ? sizeof(buf) : (size_t)rem;
            size_t n  = fread(buf, 1, tr, fp);
            if (n == 0) break;
            fwrite(buf, 1, n, out);
            rem -= n;
        }
        fclose(out);
        chmod(path, entries[i].perms);
    }
    fclose(fp);

    printf("%s dizininde ", dest_dir);
    for (int i = 0; i < count; i++) {
        const char *bn = strrchr(entries[i].name, '/');
        printf("%s%s", bn ? bn+1 : entries[i].name, i < count-1 ? ", " : "");
    }
    printf(" dosyalari acildi.\n");
    return 0;
}
