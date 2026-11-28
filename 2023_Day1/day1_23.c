#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <regex.h>
#include "day1_23.h"

int* procData(const readText *data, char *pat) {
    int tot = 0; // Initialize the value itslef
    int *toRet = &tot; // Initialize a pointer to the value...

    // Read each line and append the result to tot
    for (int i=0; i<data->count; i++) {
        char *myStr = data->myArray[i];
        
        getNum(myStr,pat);
        tot += (10*match_regex(myStr, pat) + 
            match_regex(revString(myStr),pat));
        //tot += getNum(1,data->myArray[i],"[0-9]");
    }

    return toRet; // Return the pointer to the value

}

void getNum(char* str, const char *pattern)  {
    int dig;
    char *rev = revString(str);
    if (rev != NULL) {
        //printf("Forward: %s; Backward: %s\n",str,revString(str));
        //printf("The 10s digit for \"%s\" is %d; the 1s digit is %d.\n",str,
        //    dig = match_regex(str,pattern), match_regex(rev,pattern));
        free(rev);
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
        //printf("Matched substring: %s\n", sub);
        return atoi(sub);
    }
}

    char* revString(const char *str) {
        size_t len = strlen(str);
        char *temp = (char*)malloc(len+1);
        if (temp==NULL){
            printf("Memory allocation for reverse string failed.\n");
            exit(0);
        }

        for (size_t i = 0; i < len; i++) {
            temp[i] = str[len-1-i];
        }

        temp[len] = '\0';
        return temp;
    }