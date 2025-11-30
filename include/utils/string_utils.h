#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <stdlib.h>

size_t str_length(const char *str);

char *str_copy(char *dest, const char *src, size_t n);

int str_compare(const char *str1, const char *str2);

int str_cmp(const void *a, const void *b);

char *str_concat(char *dest, const char *src, size_t n);

char *str_chr(const char *str, int c);

char *str_token(char *str, const char *delim);

char *str_trim(char *str);

#endif