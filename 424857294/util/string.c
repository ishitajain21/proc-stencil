#include "util/string.h"

#include <stddef.h> // for NULL

// walks across chars, keeping count, until it reaches the terminating null byte
// it then returns the count
long strlen(const char *str) {
    size_t i=0;
    while (str[i] != '\0'){
        i += 1;
    }
    return i;
}

// checks each possible starting position in haystack and compares against needle, returning 
// the first match
char *strstr(const char *haystack, const char *needle) {
    size_t len_needle = strlen(needle);
    size_t len_haystack = strlen(haystack);

    for(size_t i = 0; i<=len_haystack-len_needle; ++i){
        size_t j;
        for(j=0; j<len_needle; ++j){

            // checks mismatch, which means when the starting position is not a valid match
            // and breaks and lets the code continue to the next position accordingly
            if (haystack[i+j] != needle[j]){
               break; 
            }
        }
        if (j==len_needle){
            return (char *)&haystack[i]; 
        }
    }

    return NULL;
    
}

// appends up to n chars from src to dest and preserves the null terminator
char *strncat(char *dest, const char *src, long n) {
    size_t dest_len = strlen(dest); 
    size_t src_len = strlen(src);
    size_t num_chars_we_add = n;

    // cap the number of copied bytes from src so we don't read past the end of src
    if (src_len < n){
        num_chars_we_add = src_len;
    }
    for(size_t i=dest_len; i < dest_len+num_chars_we_add+1; ++i){
        dest[i] = src[i-dest_len]; 
    }
    dest[dest_len+num_chars_we_add] = '\0';
    return dest; 
}

// compares first n bytes (via ascii values) of s1 and s2, stopping once it finds a difference 
// (or finds a length mismatch)
// returns 1 if s1 > s2 or -1 if s2 > s1
int strncmp(const char *s1, const char *s2, long n) {
    size_t s1_len = strlen(s1); 
    size_t s2_len = strlen(s2);
    size_t num_chars_we_add = n;
    if (s1_len < num_chars_we_add){
        num_chars_we_add = s1_len;
    }
    if (s2_len < num_chars_we_add){
        num_chars_we_add = s2_len;
    } 

    for(int i = 0; i<num_chars_we_add; ++i){
        int ascii_s1  = s1[i];
        int ascii_s2 = s2[i];
        if (ascii_s1 > ascii_s2){
            return 1;
        }else if (ascii_s1 < ascii_s2){
            return -1;
        }
    }

    // if all compared bytes match, compare original string lengths to break ties
    // and return 1 or -1 as needed
    if (s1_len > s2_len){
        return 1;
    }
    else if (s2_len > s1_len){
        return -1;
    }
    return 0;

}
