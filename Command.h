#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "function.c"

char *functionCommand(char *command) {
    char str[strlen(command)];
    strcpy(str, command);
    /* input1: Der er for ændring af original str string.
     * input2: Tager en anden argument, er der ingen så vil NULL være givet.*/
    char * input1 = strtok(str, " ");
    char * input2 = strtok(NULL, " ");

    /*Input vil være ugyldig hvis der er mere end 2 argumenter.*/
    if (strtok(NULL, " ") != NULL) {
        return "Error";
    } else {
        /*Lige for at få testet det igennem*/
        printf("Standard: %s , input1: %s , input2: %s", command, input1, input2);
        if (!strcmp(input1, "LD")) {
            /*Retunere string'en 'OK' hvis det er succesful, hvis ikke er det en fejl besked.*/
            return pLD(input2);
        } else if (strcmp(input1, "SW") != 0) {
            if (!strcmp(input1, "SI")) {
                return pSI(input2);
            } else if (!strcmp(input1, "SR")) {
                /*SR tager kun en argument.*/
                if (input2 != NULL) {
                    return "Error";
                }
                return pSR();
            } else if (strcmp(input1, "SD") != 0) {
                if (!strcmp(input1, "QQ")) {
                    /*QQ tager kun en argument.*/
                    if (input2 != NULL) {
                        return "Error";
                    }
                    return pQQ();
                } else if (!strcmp(input1, "P")) {
                    /*P tager kun en argument.*/
                    if (input2 != NULL) {
                        return "Error";
                    }
                    return pP();
                } else if (!strcmp(input1, "Q")) {
                    /*Q tager kun en argument.*/
                    if (input2 != NULL) {
                        return "Error";
                    }
                    return pQ();
                }
            } else {
                return pSD(input2);
            }
        } else {
            /*SW tager kun en argument.*/
            if (input2 == NULL) return pSW();
            return return "Error";
        }

        return "Det indtastede kommando er ikke tilgængelig.";
    }
}