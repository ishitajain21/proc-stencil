#include "input.h"
#include <stdio.h>
#include "util/memset.h"
#include "util/string.h"

#include <stdlib.h> // for malloc, realloc, free only


// initialize the shell input to be empty
void userinput_init() {
    tokens = NULL;
    num_tokens = 0;
    input_length = 0;
}

// free memory for all token strings and the token array itself
void userinput_reset() {
    if (tokens != NULL) {
        size_t i;
        for (i = 0; i < num_tokens; i++) {
            free(tokens[i]);
            tokens[i] = NULL;
        }
        free(tokens);
        tokens = NULL;
    }
    num_tokens = 0;
    input_length = 0;
}

// release the current tokenized input state (free memory)
void userinput_cleanup() {
    userinput_reset();
}

// modify user input by removing extra spaces and trailing whitespace
long handle_user_input(const char *user_input, long strlen_v, char **command) {
    // reuse the caller's storage buffer rather than allocating memory for a new string
    char *clean_str = *command;

    int cur_ptr_user_input = 0;
    int cur_ptr_clean_str = 0;
    int in_while = 0;
    while ((cur_ptr_user_input < strlen_v) && (user_input[cur_ptr_user_input] != '\n')) {
        while ((cur_ptr_user_input < strlen_v) && user_input[cur_ptr_user_input] == ' ') {
            ++cur_ptr_user_input;
            in_while = 1;
        }
        if (in_while) {
            // collapse repeated spaces into a single space (assuming the repeated spaces
            // aren't at the beginning of the user_input)
            --cur_ptr_user_input;
            if (cur_ptr_clean_str != 0 && clean_str[cur_ptr_clean_str - 1] != ' ') {
                clean_str[cur_ptr_clean_str] = ' ';
                ++cur_ptr_clean_str;
            }
            in_while = 0;
        }

        if ((cur_ptr_user_input < strlen_v) && user_input[cur_ptr_user_input] != '\0'
            && user_input[cur_ptr_user_input] != ' ') {
            // copy the next non-space character into the buffer for the cleaned string
            clean_str[cur_ptr_clean_str] = user_input[cur_ptr_user_input];
            ++cur_ptr_clean_str;
        }
        ++cur_ptr_user_input;
    }

    int i = cur_ptr_clean_str - 1;
    while (i >= 0 && clean_str[i] == ' ') {
        clean_str[i] = '\0';
        i -= 1;
    }

    if ((cur_ptr_user_input < strlen_v) && user_input[cur_ptr_user_input] != '\n') {
        return -1;
    }

    return i + 1;
}

// split the cleaned input string into a array of tokens for executing commands
long tokenize_input(char *str, long strlen_v, char ***tokens) {
    *tokens = malloc(sizeof(char *) * (strlen_v + 1));

    size_t len_curr_word = 0;
    size_t n = 0;
    char *curr_word = malloc(sizeof(char) * (strlen_v + 1));

    size_t i;
    for (i = 0; i < (size_t)strlen_v; ++i) {
        if (str[i] == ' ' && len_curr_word != 0) {
            // finish the current word when we hit a space
            char *temp = realloc(curr_word, (len_curr_word + 1) * sizeof(char));
            if (temp != NULL) {
                curr_word = temp;
                curr_word[len_curr_word] = '\0';
                (*tokens)[n] = curr_word;
                ++n;
                len_curr_word = 0;
                curr_word = malloc(sizeof(char) * (strlen_v + 1));
            }

        }
        else{
            
            curr_word[len_curr_word] = str[i];
            ++len_curr_word;
        }
    }

    if (len_curr_word != 0) {
        char *temp = realloc(curr_word, (len_curr_word + 1) * sizeof(char));
        if (temp != NULL) {
            curr_word = temp;
            curr_word[len_curr_word] = '\0';
            (*tokens)[n] = curr_word;
            ++n;
        }
    } else {
        free(curr_word);
    }

    *tokens = realloc(*tokens, sizeof(char *) * (n + 1));
    (*tokens)[n] = NULL;

    num_tokens = (long)n;
    return (long)n;
}
