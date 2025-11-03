#include <sys/stat.h>
#include <stdio.h>
#include <time.h>
#include <stdint.h>

struct tarHeaderBlock {
    char name[100];
    char mode[8];
    int64_t uid;
    int64_t gid;
    uint8_t size[12];
}

int main(int argc, char *argv[]) {
    struct stat file_stat;

    if (stat(argv[1], &file_stat) == 0) {
        printf("File: %s\n", argv[1]);
        printf("Size: %lld bytes\n", (long long)file_stat.st_size);
        printf("Permissions: %o\n", file_stat.st_mode & 0777); // Extract octal permissions
        printf("Last modified: %s", ctime(&file_stat.st_mtime));
    } else {
        perror("Error getting file status");
    }

    return 0;
}



