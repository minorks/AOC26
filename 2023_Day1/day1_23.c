#include <stdio.h>
#include <string.h>
#include <regex.h>
#include "readr.h"

int getNum(const int fwd, const char *str, const char *pattern);
int match_regex(const char *string, const char *pattern);

int main(int argc, char *argv[]) {
    int* ctPtr = initialize_read();
    char** myArray = read(argv[1], ctPtr);

    int tot = 0;
    for (int i=0; i < *ctPtr; i++) {
        char* str = myArray[i];
        char* pat = "([0-9])";
        int fDigit = getNum(1,str,pat);
        int lDigit = getNum(0,str,pat);
        tot += (10*fDigit)+lDigit;
    }

    printf("Total is: %d", tot);
}

int getNum(const int fwd, const char* str, const char *pattern)  {
    if (fwd) {
        return match_regex(str, pattern);
    } else {
        return 0;
    }
}

int match_regex(const char *string, const char *pattern) {
    regex_t regex;
    int ret;

    // Compile the REGEX pattern
    ret = regcomp(&regex, pattern,  REG_EXTENDED);
    if (ret != 0) {
        char err_msg[256];
        regerror(ret, &regex, err_msg, sizeof(err_msg));
        fprintf(stderr, "Regex compilation failed: %s\n", err_msg);
        return 0; // Compilation error
    }

    // Execute regex match
    regmatch_t matches; // Only need the first match
    ret = regexec(&regex, string, 1, &matches, 0);
    regfree(&regex); // Free compiled regex

    if (ret==REG_NOMATCH) {return 0;} 
    else {
        size_t len = matches.rm_eo-matches.rm_so;
        char sub[len+1];
        memcpy(sub, string + matches.rm_so, len);
        sub[len] = '\0';
        printf("Matched substring: %s\n", sub);
        return 0;
    }
}