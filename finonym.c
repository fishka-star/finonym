#include <string.h>
#include <stdio.h>

#define WORDLEN 16
#define MAXSYNS 32
#define MAXTEMPSLEN 128

typedef struct {
    char sum[WORDLEN];
    char syns[MAXSYNS][WORDLEN];
} fink;

void transfer(const char *one, FILE *f) {
    if (f == NULL || one == NULL) {
        printf("ERROR_NULL_FILLING\n");
        return;
    }
    
    for (int i = 0; one[i] != '\0'; i++) {
        putc(one[i], f);
    }
}

void write(FILE *f, fink *base) {
    transfer("\"", f);
    transfer(base->sum, f);
    transfer("\"={", f);
    int i = 0;
    for (; i < MAXSYNS && base->syns[i][0] != '\0'; i++) {
        if (i > 0) {
            transfer(", ", f);
        }
        transfer("\"", f);
        transfer(base->syns[i], f);
        transfer("\"", f);
    }
    
    transfer("};\n", f);
}

void read(fink *base, FILE *f) {
    char temp[MAXTEMPSLEN];
    int now;
    int i = 0;

    while ((now = getc(f)) != ';' && now != EOF) {
        if (i < MAXTEMPSLEN - 1) {
            temp[i] = (char)now;
        }
        i++;
    }
    temp[i < MAXTEMPSLEN ? i : MAXTEMPSLEN - 1] = '\0'; // Закрываем строку

    if (now == ';') {
        printf("found on %i: %s\n", i, temp);
    } else {
        printf("not found\n");
    }
}

int main() {
    FILE *f = fopen("base.fib", "a+");
    if (f != NULL) {
        printf("done\n");
        fink base = {
            "test",
            {"a", "b", "c"}
        };
        write(f, &base);
        fseek(f, 0, SEEK_SET);
        read(&base, f);
        fclose(f);
        f = NULL;
    } else {
        printf("ERROR_FILE_OPEN\n");
    }
    
    return 0;
}
