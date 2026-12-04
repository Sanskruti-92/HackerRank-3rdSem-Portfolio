#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* timeConversion(char* s) {
    static char result[9];
    int hour;

    sscanf(s, "%2d", &hour);

    if (strcmp(s + 8, "AM") == 0) {
        if (hour == 12) {
            hour = 0;
        }
    } else {
        if (hour != 12) {
            hour += 12;
        }
    }

    snprintf(result, 9, "%02d%.6s", hour, s + 2);

    return result;
}
