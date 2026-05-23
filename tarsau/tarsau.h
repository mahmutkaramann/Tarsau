#ifndef TARSAU_H
#define TARSAU_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_FILES	32
#define MAX_TOTAL_SIZE	(200LL * 1024 * 1024)
#define INDEX_FIELD_SIZE 10
#define DEFAULT_OUTPUT	"a.sau"

typedef struct {
	char name[512];
	mode_t perms;
	long size;
} FileEntry;

int build_archive(int file_count, char *fles[], const char *output);
int extract_archive(const char *archive, const char *dest_dir);
int is_text_file(const char *path);
int make_dirs(const char *path);
void print_usage(void);

#endif
