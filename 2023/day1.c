#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <inttypes.h>
#include <stdbool.h>
#include <string.h>


enum { buf_max = 64 };
char numberstrings[10][6] = { "zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine" };

int detect_numberstrings(char string[], char key[][6], bool reverse);

int main(int argc, char* argv[argc+1]){
    char buffer[buf_max] = { };
    
    size_t sum = 0;

    FILE* inputfile = fopen("day1.input", "r");

    char *choice = "1";
    if (argc > 1){
        choice = argv[1];
    }
    if (strcmp(choice, "1") == 0) printf("Solving part 1: \n");
    else printf("Solving part 2:\n");
    if (!inputfile) {
        perror("fopen failed");
        return EXIT_FAILURE;
    }
    else {
        
        while (fgets(buffer, buf_max, inputfile)){
            int integer = 0;
            size_t factorten = 0;
            //fputs(buffer, stdout);
            // Parsing strings in C makes me feel pretty stupid!
            size_t parsed_number = 0;
            if (strcmp(choice, "1") == 0){
                int numberarray[buf_max] = {0};
                size_t j = buf_max - 1; // The number will be reversed in numberarray, but that's fine
                for (size_t i = 0; i < strlen(buffer); ++i) {
                    if (isdigit(buffer[i])){
                        //printf("%c\n", buffer[i]);
                        //printf("%zu\n", i);
                        integer = (size_t) buffer[i] - '0';
                        //printf("%i\n", integer);
                        numberarray[j] = integer;
                        --j;
                    }
                }
                        int pass = 0;
                        for (size_t i = 0; i < buf_max; i++){
                            if (pass + numberarray[i] > 0){ // Skip leading zeroes
                                pass = 1;
                                //parsed_number += (numberarray[i] * factor);
                                //factor*=10;
                                parsed_number += numberarray[i];
                                break;
                            }
                        }
                        pass = 0;
                        for (size_t i = buf_max - 1; i > 0; i--){
                            if (pass + numberarray[i] > 0){ // Skip leading zeroes
                                pass = 1;
                                //parsed_number += (numberarray[i] * factor);
                                //factor*=10;
                                factorten = numberarray[i];
                                break;
                            }
                        }
                    parsed_number += (10 * factorten);
            }
            else { // Solution for part 2 starts here
                char comparisonstring[6] = "";
                for (size_t i = 0; i < strlen(buffer); ++i) {
                    if (isdigit(buffer[i])){
                        factorten = (size_t) buffer[i] - '0';
                    }
                    else if ( strlen(buffer) - i > 2 ) {
                        strncpy(comparisonstring, buffer + i, 5);
                        //printf("%s\n" ,comparisonstring);
                        factorten = detect_numberstrings(comparisonstring, numberstrings, false);
                    }
                    if ( factorten != 0 ) break; // a number has been found  
                }
                parsed_number += factorten * 10;
                for ( size_t i = strlen(buffer); i >= 0; --i){
                    if (isdigit(buffer[i])){
                        integer = (int) buffer[i] - '0';
                    }
                    else {
                        strncpy(comparisonstring, buffer + i, 5);
                        //printf("%s\n" ,comparisonstring);
                        integer = detect_numberstrings(comparisonstring, numberstrings, true);
                    }
                    if ( integer != 0 ) break;
                }
                parsed_number += integer;
            }
            //printf("%s", buffer);
            //printf("%zu\n\n", parsed_number);
            sum += parsed_number;
        }
        fclose(inputfile);
        printf("%zu\n", sum);
        return EXIT_SUCCESS;
    }
}

int detect_numberstrings(char string[], char key[][6], bool reverse){
    for (int i = 1; i < 10; ++i){ // Skip zero, it's not in the brief
        bool match = true;
        if ( strlen(string) >= strlen(key[i]) ) {
            for (int j = 0; j < strlen(key[i]); ++j){
                    if (key[i][j] != string[j]){
                        match = false;
                        break;
                    }
                    //else printf("%c ", string[j]);
                }
            if (match) {
                //fputs(key[i], stdout);
                //printf("\n");
                return i; // The strings match
                }
            }
        }
    
    return 0; // Since we're skipping zero, I'm using it as a non-result
}