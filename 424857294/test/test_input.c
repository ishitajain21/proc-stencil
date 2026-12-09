#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

// check that user input is normalized correctly (in this case, removing newline char)
void test_clean_simple() {
    char buf[64] = {0};
    char *cmd = buf;
    char *raw = "ls\n";
    long n = handle_user_input(raw, strlen(raw), &cmd);

    assert(n == 2);
    assert(strcmp(buf, "ls") == 0);
}

// check that repeated spaces and trailing whitespace are cleaned up
void test_clean_whitespace() {
    char buf[64] = {0};
    char *cmd = buf;
    char *raw = "    ls    -l    /home/user  \n";
    long n = handle_user_input(raw, strlen(raw), &cmd);

    assert(n == 16);
    assert(strcmp(buf, "ls -l /home/user") == 0);
}

// check that a single command (ls) is stored as one token
void test_tokenize_simple() {
    char **toks = NULL;
    long n = tokenize_input("ls", 2, &toks);

    assert(n == 1);
    assert(strcmp(toks[0], "ls") == 0);
    assert(toks[1] == NULL);

    free(toks[0]);
    free(toks);
}

// check that command, flags, and paths are separated into individual tokens
void test_tokenize_flags() {
    char **toks = NULL;
    char *s = "ls -l /home/user";
    long n = tokenize_input(s, strlen(s), &toks);

    assert(n == 3);
    assert(strcmp(toks[0], "ls") == 0);
    assert(strcmp(toks[1], "-l") == 0);
    assert(strcmp(toks[2], "/home/user") == 0);
    assert(toks[3] == NULL);

    free(toks[0]);
    free(toks[1]);
    free(toks[2]);
    free(toks);
}

// check that quoted text and multiple flags are tokenized correctly
void test_tokenize_grep() {
    char **toks = NULL;
    char *s = "grep -i -n \"pattern\" file.txt";
    long n = tokenize_input(s, strlen(s), &toks);

    assert(n == 5);
    assert(strcmp(toks[0], "grep") == 0);
    assert(strcmp(toks[1], "-i") == 0);
    assert(strcmp(toks[2], "-n") == 0);
    assert(strcmp(toks[3], "\"pattern\"") == 0);
    assert(strcmp(toks[4], "file.txt") == 0);
    assert(toks[5] == NULL);

    free(toks[0]);
    free(toks[1]);
    free(toks[2]);
    free(toks[3]);
    free(toks[4]);
    free(toks);
}

int main(void) {
    test_clean_simple();
    test_clean_whitespace();
    test_tokenize_simple();
    test_tokenize_flags();
    test_tokenize_grep();
    return 0;
}
