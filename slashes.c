#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

// Простая замена всех вхождений old на new_str
void do_replace(char *str, const char *old, const char *new_str) {
    char temp[MAX_SIZE];
    int i, j, k;
    int old_len = strlen(old);
    int new_len = strlen(new_str);
    
    if (old_len == 0) return; // Защита от пустого паттерна

    i = 0; j = 0;
    while (str[i] != '\0') {
        // Если нашли паттерн
        if (strncmp(&str[i], old, old_len) == 0) {
            // Копируем замену
            for (k = 0; k < new_len; k++) {
                temp[j++] = new_str[k];
            }
            i += old_len;
        } else {
            // Копируем один символ
            temp[j++] = str[i++];
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

char* compile_slashes(const char *input) {
    char *code = (char*)malloc(MAX_SIZE);
    strcpy(code, input);
    
    char *output = (char*)malloc(MAX_SIZE);
    int out_idx = 0;
    int i = 0;
    int n = strlen(code);

    while (i < n) {
        if (code[i] == '\\') {
            if (i + 1 < n) {
                output[out_idx++] = code[i+1];
                i += 2;
            } else {
                output[out_idx++] = '\\';
                i++;
            }
        } else if (code[i] == '/') {
            i++;
            int pat_start = i;
            while (i < n && code[i] != '/') {
                if (code[i] == '\\' && i + 1 < n) i += 2;
                else i++;
            }
            if (i >= n) {
                output[out_idx++] = '/';
                for (int k = pat_start; k < i; k++) output[out_idx++] = code[k];
                break;
            }
            int pat_len = i - pat_start;
            char pattern[256] = {0};
            strncpy(pattern, code + pat_start, pat_len);
            i++; // Пропускаем /

            int rep_start = i;
            while (i < n && code[i] != '/') {
                if (code[i] == '\\' && i + 1 < n) i += 2;
                else i++;
            }
            if (i >= n) {
                output[out_idx++] = '/';
                for (int k = pat_start; k < i; k++) output[out_idx++] = code[k];
                break;
            }
            int rep_len = i - rep_start;
            char replacement[256] = {0};
            strncpy(replacement, code + rep_start, rep_len);
            i++; // Пропускаем /

            // Выполняем замену в остатке кода
            do_replace(code + i, pattern, replacement);
            n = strlen(code); // Обновляем длину
        } else {
            output[out_idx++] = code[i];
            i++;
        }
    }
    output[out_idx] = '\0';
    free(code);
    return output;
}

int main(int argc, char *argv[]) {
    if (argc < 2) return 1;
    
    FILE *f = fopen(argv[1], "rb");
    if (!f) return 1;
    
    char *buffer = (char*)malloc(MAX_SIZE);
    size_t len = fread(buffer, 1, MAX_SIZE - 1, f);
    buffer[len] = '\0';
    fclose(f);
    
    char *result = compile_slashes(buffer);
    printf("%s", result);
    
    free(buffer);
    free(result);
    return 0;
}