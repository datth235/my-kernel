#ifndef STRING_H
#define STRING_H          /* chống include 2 lần */

#include <stdint.h>
// thư viện chuỗi

uint16_t get_length(const char *s1);
bool streq(const char *s1, const char *s2);
bool starts_with(const char *s, const char *prefix);

#endif