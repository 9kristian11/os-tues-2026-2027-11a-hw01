#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int multi = argc > 2;
    int first = 1;

    for (int i = 1; i < argc; i++) {
        char *path = argv[i];
        int fd = open(path, O_RDONLY);
        if (fd < 0) {
            fprintf(stderr, "%s: cannot open '%s': %s\n", argv[0], path, strerror(errno));
            continue;
        }

        off_t end = lseek(fd, 0, SEEK_END);
        if (end < 0) {
            fprintf(stderr, "%s: error reading '%s': %s\n", argv[0], path, strerror(errno));
            close(fd);
            continue;
        }

        off_t start = 0;
        int lines = 0;
        int skip_last = 0;

        for (off_t pos = end - 1; pos >= 0; pos--) {
            char c;
            if (lseek(fd, pos, SEEK_SET) < 0 || read(fd, &c, 1) < 0) {
                fprintf(stderr, "%s: error reading '%s': %s\n", argv[0], path, strerror(errno));
                lines = -1;
                break;
            }
            if (c == '\n') {
                if (pos == end - 1 && !skip_last) {
                    skip_last = 1;
                    continue;
                }
                lines++;
                if (lines == 10) {
                    start = pos + 1;
                    break;
                }
            }
        }

        if (lines < 0) {
            close(fd);
            continue;
        }

        if (multi) {
            if (!first) {
                if (write(1, "\n", 1) < 0) {
                    fprintf(stderr, "%s: error writing 'standard output': %s\n", argv[0], strerror(errno));
                    close(fd);
                    return 1;
                }
            }
            if (write(1, "==> ", 4) < 0 || write(1, path, strlen(path)) < 0 || write(1, " <==\n", 5) < 0) {
                fprintf(stderr, "%s: error writing 'standard output': %s\n", argv[0], strerror(errno));
                close(fd);
                return 1;
            }
        }

        lseek(fd, start, SEEK_SET);
        char buf[1024];
        ssize_t n;
        while ((n = read(fd, buf, sizeof(buf))) > 0) {
            if (write(1, buf, n) < 0) {
                fprintf(stderr, "%s: error writing 'standard output': %s\n", argv[0], strerror(errno));
                close(fd);
                return 1;
            }
        }
        if (n < 0) {
            fprintf(stderr, "%s: error reading '%s': %s\n", argv[0], path, strerror(errno));
        } else {
            first = 0;
        }

        close(fd);
    }

    return 0;
}