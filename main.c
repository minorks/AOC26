#include <stdio.h>
#include <string.h>
#include "readr.h"
#include "2023_Day1/day1_23.h"

void getOptions() {
    printf("r: Read text file\n");
    printf("v: View text file\n");
    printf("0: 2023 Day 1 Puzzle\n");
    printf("q: Quit\n");
}

int* runModule(char *val, readText *data, char* isTest) {
    int toRet;
    switch(*val) {
        case 'q':
            return NULL;
        case 'v':
            if (data == NULL) {
                printf("No data loaded.\n");
                break;
            }
            print_all_entries(data);
            toRet = 1;
            break;

        case 'r':  
            printf("Enter a file name to read in: ");
            char file[120];
            if (fgets(file,sizeof(file),stdin) != NULL) {
                file[strcspn(file, "\n")] = '\0';
                readText temp = read(file, *isTest);
                *data = temp;
            }
            toRet = 1;
            break;
        case '0':
            printf("Enter a regex pattern: ");
            char ptn[120];
            if (fgets(ptn,sizeof(ptn),stdin) != NULL) {
                ptn[strcspn(ptn, "\n")] = '\0';
                printf("Total is: %d\n",*procData(data,ptn));
            }
            toRet = 1;
            break;
        default:
            printf("Invalid input - try again!\n");
            toRet = 1;
    }
    int *ptr = &toRet;
    return ptr;
}

int main() {
    printf("Welcome to Kyle's Advent of Code program!\n");

    char isTest[10];
    printf("Is this a production run? 0 for 'yes', 1 for 'no': ");
    while (1) {
        if(fgets(isTest,sizeof(isTest),stdin) != NULL) {
            isTest[strcspn(isTest,"\n")] = '\0';
        }
        if (isTest[0] == '0' || isTest[0] == '1') {
            break;
        } else {
            printf("Invalid entry - please select '0' for production mode and '1' otherwise: ");
        }
    }

    char resp[10];
    readText data;
    int* val;
    getOptions();

    while(1) {
        if(fgets(resp,sizeof(resp),stdin) != NULL) {
            resp[strcspn(resp, "\n")] = '\0';
            val = runModule(resp,&data,isTest);
            if (val == NULL) {
                printf("Exiting program!\n");
                return 0; // Exit program
            }
            getOptions();
        } else {return 1;}
    }
}