#include <stdio.h>
#include <stdlib.h>

enum { MAX_COLUMNS = 4096, ASCII_COUNT = 128 };

static int read_row(FILE *file, unsigned char row[MAX_COLUMNS], size_t *length)
{
    *length = 0;
    for (;;) {
        int value = fgetc(file);
        if (value == EOF) {
            if (ferror(file)) {
                return -1;
            }
            return *length ? 1 : 0;
        }
        if (value == '\r') {
            return fgetc(file) == '\n' ? 1 : -1;
        }
        if (value == '\n') {
            return 1;
        }
        if (value < 33 || value > 126 || value == ':' || value == '|' || *length == MAX_COLUMNS) {
            return -1;
        }
        row[(*length)++] = (unsigned char)value;
    }
}

static size_t digits(size_t value)
{
    size_t result = 1;
    while (value >= 10) {
        value /= 10;
        result++;
    }
    return result;
}

static int profile(FILE *file)
{
    unsigned char row[MAX_COLUMNS];
    size_t counts[ASCII_COUNT] = {0};
    size_t width = 0;
    size_t height = 0;
    size_t run_bytes = 0;
    size_t length;
    int state;
    printf("row\twidth\truns\tencoded_bytes\n");
    while ((state = read_row(file, row, &length)) == 1) {
        if (!length || (height && length != width)) {
            fprintf(stderr, "Row %zu must have the same nonzero width as the first row.\n", height + 1);
            return 2;
        }
        width = length;
        height++;
        size_t bytes = 0;
        size_t runs = 0;
        size_t start = 0;
        for (size_t index = 0; index < length; index++) {
            counts[row[index]]++;
            if (index + 1 == length || row[index + 1] != row[index]) {
                bytes += digits(index - start + 1) + 2 + (runs ? 1 : 0);
                runs++;
                start = index + 1;
            }
        }
        run_bytes += bytes;
        printf("%zu\t%zu\t%zu\t%zu\n", height, width, runs, bytes);
    }
    if (state < 0 || height == 0) {
        fprintf(stderr, "Row %zu is missing or violates the printable ASCII grid format.\n", height + 1);
        return 2;
    }
    printf("Grid: %zu x %zu | Raw bytes: %zu | Encoded bytes: %zu\n", width, height, width * height, run_bytes);
    printf("Symbols:");
    for (int value = 33; value < 127; value++) {
        if (counts[value]) {
            printf(" %c=%zu", value, counts[value]);
        }
    }
    puts("");
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fputs("Usage: row-profile picture.txt\n", stderr);
        return 2;
    }
    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Could not open the picture");
        return 2;
    }
    int result = profile(file);
    fclose(file);
    return result;
}
