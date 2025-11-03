#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    printf("Program name is %s\n", argv[0]);
    printf("argc is %d\n", argc);


    if (!(strcmp("cf", argv[1]))) {
        printf("Create tar file\n");
    }
    else if (!(strcmp("tf", argv[1]))) {
        printf("List tar file\n");
    }
    else if (!(strcmp("xf", argv[1]))) {
        printf("Extract tar file\n");
    } else {
        printf("Unknown command");
        return 1;
    }

    return 0;
}
