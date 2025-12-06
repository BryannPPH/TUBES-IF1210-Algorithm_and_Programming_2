#include "string_utils.h"

size_t str_length(const char *str) {
    size_t length = 0;
    while (str[length] != '\0') length++;

    return length;
}

char *str_copy(char *dest, const char *src, size_t n) {
    size_t i;
    
    for (i = 0; i < n && src[i] != '\0'; i++) dest[i] = src[i];
    while (i < n) dest[i++] = '\0';

    return dest;
}

int str_compare(const char *str1, const char *str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(unsigned char *)str1 - *(unsigned char *)str2;
}

int str_cmp(const void *a, const void *b) {
    return str_compare(*(const char **)a, *(const char **)b);
}

char *str_concat(char *dest, const char *src, size_t n) {
    char *original_dest = dest;

    while (*dest) dest++;
    
    size_t i;
    for (i = 0; i < n && src[i] != '\0'; i++) dest[i] = src[i];
    dest[i] = '\0';

    return original_dest;
}

char *str_chr(const char *str, int c) {
    while (*str != '\0') {
        if (*str == (char) c) return (char *)str;
        str++;
    }
    return NULL;
}

char *str_token(char *str, const char *delim) {
    static char *last;
    if (str == NULL) {
        str = last;
        return NULL;
    }

    // Basically ignoreblanks() awal
    while (*str && str_chr(delim, *str)) str++;
    if (*str == '\0') {
        last = NULL;
        return NULL;
    }

    char *start = str;

    // Ignoreblank di akhir
    while (*str && !str_chr(delim, *str)) str++;

    if (*str) {
        *str = '\0';
        last = str + 1;
    } else {
        last = NULL;
    }

    return start;
}

char *str_trim(char *str) {
    char *end;

    // Trim leading space
    while (*str == ' ' || *str == '\t' || *str == '\n') str++;

    if (*str == 0) return str; // All spaces

    // Trim trailing space
    end = str + str_length(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t' || *end == '\n')) end--;

    // Write new null terminator
    *(end + 1) = '\0';

    return str;
}