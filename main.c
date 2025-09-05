#include "linenoise.h"

#include <stdio.h>
#include <stdlib.h>

int main() {
    char *input = linenoise("Enter something: ");
    if (input) {
        printf("You typed: %s\n", input);
        linenoiseHistoryAdd(input);
        
        free(input);
    }
    return 0;
}
