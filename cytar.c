#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "cytar.h"

// TODO: Print usage/help menu
static void help() {
    printf("Cytar version 1\n");
    printf("See README.md for usage instructions\n");
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        help();
        return EXIT_SUCCESS;
    }

    if (!(strcmp("cf", argv[1]))) {
        int numFiles = argc - 3;
        if (numFiles <= 0) {
            fprintf(stderr, "Too few arguments given\n\n");
            help();
            return EXIT_FAILURE;
        }
        char *files[numFiles];
        for (int i = 0; i < numFiles; i++)
             files[i] = argv[i+3];
        return create(argv[2], files, numFiles);
    }
    else if (!(strcmp("tf", argv[1]))) {
        // only takes one tar file
        if (argc != 3) {
            fprintf(stderr, "Only give one .tar file as an argument\n\n");
            return EXIT_FAILURE;
        }
        return list(argv[2]);
    }
    else if (!(strcmp("xf", argv[1]))) {
        // only takes one tar file
        if (argc != 3) {
            fprintf(stderr, "Only give one .tar file as an argument\n\n");
            return EXIT_FAILURE;
        }
        return extract(argv[2]);
    } else {
        printf("Unknown command\n");
        return EXIT_FAILURE;
    }

}
