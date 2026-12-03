#include "kstring.h"

uint16_t get_length(const char *s1){
    int i = 0;
    while(s1[i] != '\0') i++;
    return i;
}

bool streq(const char *s1, const char *s2){
    int i = 0;
    while(s1[i] != '\0' && s2[i] != '\0'){
        if(s1[i] != s2[i]) return false;
        i++;
    }
    return s1[i] == s2[i];
}


bool starts_with(const char *s, const char *prefix){
    int i = 0;
    while(prefix[i] != '\0'){
        if(s[i] != prefix[i]) return false;
        i++;
    }
    return true;
}