#include <stdio.h>
#include <stdlib.h>
#include "offsets.h"
#include <sys/stat.h>

#define tarFileName argv[1]

int main(int argc, char* argv[]) {
    FILE* tfp = fopen(tarFileName, "r");

    if (tfp == NULL) {
        perror("Failed to open file given at argv1");
        return EXIT_FAILURE;
    }

    struct stat file_stat;
    if (stat(tarFileName, &file_stat) != 0) {
        perror("Failed to get file stats");
        return EXIT_FAILURE;
    }

    long long currentHeaderOffset = 0;

    char fileName[100]; // name of file read from tar file
    char prefix[155]; // prefix of file read from tar file
    char filePath[256]; // relative path of file to write

    long long fileSize = 0;

    while (currentHeaderOffset < file_stat.st_size) {
        // Get file name
        if (fseek(tfp, currentHeaderOffset + nameOffset, SEEK_SET) != 0) {
            perror("Failed to seek to nameOffset");
            return EXIT_FAILURE;
        }
        fread(fileName, sizeof(char), 100, tfp);
        // If name is null characters, assume we have hit end of file
        if (fileName[0] == '\0') {
            break;
        }
            
        // Get file prefix
        if (fseek(tfp, currentHeaderOffset + prefixOffset, SEEK_SET) != 0) {
            perror("Failed to seek to prefixOffset");
            return EXIT_FAILURE;
        }
        fread(prefix, sizeof(char), 155, tfp);

        // Get file size
        if (fseek(tfp, currentHeaderOffset + sizeOffset, SEEK_SET) != 0) {
            perror("Failed to seek to sizeOffset");
            return EXIT_FAILURE;
        }
        fscanf(tfp, "%llo", &fileSize);

        // write file
        if (prefix[0] != '\0') {
            sprintf(filePath, "%s/%s", prefix, fileName);
        } else {
            sprintf(filePath, "%s", fileName);
        }
        FILE* fp = fopen(filePath, "w");
        if (fp == NULL) {
            printf("Failed to open %s for writing\n", filePath);
            perror("Failed to open file for writing");
            return EXIT_FAILURE;
        }
        if (fseek(tfp, currentHeaderOffset + BLOCK_SIZE, SEEK_SET) != 0) {
            perror("Failed to seek to file contents");
            return EXIT_FAILURE;
        }
        for (int i = 0; i < fileSize; i++) 
            fputc(fgetc(tfp), fp);

        // update currentHeaderOffset
        currentHeaderOffset = currentHeaderOffset + BLOCK_SIZE + ((BLOCK_SIZE - 1 + fileSize) / BLOCK_SIZE)*BLOCK_SIZE;
    }

    fclose(tfp);

}
