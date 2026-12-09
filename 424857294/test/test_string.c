#include <string.h>
#include <assert.h>

// check that strlen counts characters correctly
void test_strlen() {
    assert(strlen("") == 0);
    assert(strlen("a") == 1);
    assert(strlen("qa_engineering") == 14);
}

// check that strncmp compares strings in the correct order (using ascii values)
void test_strncmp() {
    // check that strncmp compares the first byte by raw byte value
    // (it's like telling strncmp to compare two ascii values directly instead of two string literals)
    unsigned char high = 0xFF;
    unsigned char low = 0x01;
    assert(strncmp((char*)&high, (char*)&low, 1) > 0);
    
    assert(strncmp("abc", "abd", 2) == 0);
    assert(strncmp("abc", "abd", 3) < 0);
    assert(strncmp("abc", "abc", 0) == 0);
    assert(strncmp("short", "shorter", 10) < 0);
}

// check that strncat appends at most n characters and keeps a null terminator at the end
void test_strncat() {
    char dest[6] = "AB"; 
    char *res = strncat(dest, "CDEFGH", 3);
    assert(strcmp(dest, "ABCDE") == 0);
    assert(dest[5] == '\0');
    assert(res == dest);
}

// check that strstr finds the first valid substring match
void test_strstr() {
    char *h = "aabaabac";
    char *m = "mississippi";
    char *e = "exact";

    assert(strstr(h, "aabac") == h + 3);
    assert(strstr(m, "iss") == m + 1);
    assert(strstr(e, "exact") == e);
    assert(strstr("a", "ab") == NULL);
    assert(strstr(h, "") == h);
}

int main(void) {
    test_strlen();
    test_strncmp();
    test_strncat();
    test_strstr();
    return 0;
}