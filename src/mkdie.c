#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <limits.h>

struct dir_file {
	const char *dir;
	const char *filename;
	mode_t dmode;
	mode_t fmode;
};

static const char *const art_lines[] = {
	"   _____\n",
	"  /     \\\n",
	" |  x x  |\n",
	" |   ^   |\n",
	" |  ---  |\n",
	"  \\_____/ \n",
	"    | |   \n",
	"   _| |_  \n",
	"  /_/ \\_\\ \n",
	NULL,
};

static int create_dir_file(struct dir_file *df)
{
	int fd, i;
	char path[PATH_MAX];

	if (!df->dir || df->dir[0] == '\0') {
		fprintf(stderr, "invalid directory name\n");
		return -1;
	}

	if (snprintf(path, sizeof(path), "%s/%s", df->dir, df->filename) >= (int)sizeof(path)) {
		fprintf(stderr, "path too long\n");
		return -1;
	}

	if (mkdir(df->dir, df->dmode) < 0 && errno != EEXIST) {
		fprintf(stderr, "mkdir('%s') failed: %s\n", df->dir, strerror(errno));
		return -1;
	}

	fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, df->fmode);
	if (fd < 0) {
		fprintf(stderr, "open('%s') failed: %s\n", path, strerror(errno));
		return -1;
	}

	for (i = 0; art_lines[i]; i++) {
		const char *p = art_lines[i];
		size_t len = strlen(p);

		while (len > 0) {
			ssize_t w = write(fd, p, len);
			if (w < 0) {
				if (errno == EINTR)
					continue;
				fprintf(stderr, "write failed: %s\n", strerror(errno));
				close(fd);
				return -1;
			}
			p += w;
			len -= w;
		}
	}

	close(fd);
	return 0;
}

int main(int argc, char **argv)
{
	struct dir_file df;

	char dir[PATH_MAX];
	char file[NAME_MAX];

	const char *prefix = "dead_";
	size_t base_len;
	
	if (argc < 2) {
		fprintf(stderr, "%s:  missing opperant\n", argv[0]);
	       return EXIT_FAILURE;
	}

	base_len = strnlen(argv[1], PATH_MAX);
	if (base_len == 0 || base_len >= PATH_MAX) {
		fprintf(stderr, "invalid name\n");
		return EXIT_FAILURE;
	}

	if (snprintf(dir, sizeof(dir), "%s%s", prefix, argv[1]) >= (int)sizeof(dir)) {
		fprintf(stderr, "directory name too long\n");
		return EXIT_FAILURE;
	}

	if(snprintf(file, sizeof(file), "%s%s", prefix, argv[1]) >= (int)sizeof(file)) {
		fprintf(stderr, "File name too long\n");
		return EXIT_FAILURE;
	}

	df.dir = dir;
	df.filename = file;
	df.dmode = 0755;
	df.fmode = 0644;

	if (create_dir_file(&df) < 0) {
		fprintf(stderr, "failed to create '%s/%s'\n", dir, file);
		return EXIT_FAILURE;
	}

	printf("created '%s/%s'\n", dir, file);
	return EXIT_SUCCESS;
}
