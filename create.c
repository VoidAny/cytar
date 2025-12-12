#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdint.h>
#include "offsets.h"


int main(int argc, char *argv[]) {
    struct stat file_stat;

    if (argc < 2) {
        puts("requires at least one input file\n");
        return EXIT_FAILURE;
    }

    // Offset of header block of current file being written, in bytes
    long long currentHeaderOffset = 0; 

    // Make tar file based on input
    FILE* tfp = fopen("out.tar", "w+");
    if (tfp == NULL) {
        perror("Failed to open out.tar file");
        return EXIT_FAILURE;
    }

    for (int argnumber = 1; argnumber < argc; argnumber++) {
        if (stat(argv[argnumber], &file_stat) != 0) {
            perror("Error getting file stats");
            return EXIT_FAILURE;
        }

        // Name
        if (fseek(tfp, currentHeaderOffset + nameOffset, SEEK_SET) != 0) {
            perror("Failed to seek to nameOffset");
            return EXIT_FAILURE;
        }
        fputs(argv[argnumber], tfp);

        // Mode
        if (fseek(tfp, currentHeaderOffset + modeOffset, SEEK_SET) != 0) {
            perror("Failed to seek to modeOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "%0*o ", modeLength-2, file_stat.st_mode);
        
        // UID
        if (fseek(tfp, currentHeaderOffset + uidOffset, SEEK_SET) != 0) {
            perror("Failed to seek to uidOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "%0*o ", uidLength-2, file_stat.st_uid);
        
        // GID
        if (fseek(tfp, currentHeaderOffset + gidOffset, SEEK_SET) != 0) {
            perror("Failed to seek to gidOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "%0*o ", gidLength-2, file_stat.st_gid);
        
        // size
        if (fseek(tfp, currentHeaderOffset + sizeOffset, SEEK_SET) != 0) {
            perror("Failed to seek to sizeOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "%0*lo ", sizeLength-1, file_stat.st_size);
        
        // mtime
        if (fseek(tfp, currentHeaderOffset + mtimeOffset, SEEK_SET) != 0) {
            perror("Failed to seek to mtimeOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "%0*lo ", mtimeLength-1, file_stat.st_mtime);

        // chksum
        // For the checksum field, we will write spaces, 
        // then comeback and fill it correctly after the rest of the header has been complete
        if (fseek(tfp, currentHeaderOffset + chksumOffset, SEEK_SET) != 0) {
            perror("Failed to seek to chksumOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "%*s ", chksumLength-1, " ");

        // typeflag
        // TODO: change assumption of plain file type when implementing different file types
        if (fseek(tfp, currentHeaderOffset + typeflagOffset, SEEK_SET) != 0) {
            perror("Failed to seek to typeflagOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "0");

        // linkname -- skipped
        // magic
        /*
        if (fseek(tfp, magicOffset, SEEK_SET) != 0) {
            perror("Failed to seek to magicOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "ustar");
        */
        
        // version
        if (fseek(tfp, currentHeaderOffset + versionOffset, SEEK_SET) != 0) {
            perror("Failed to seek to versionOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "00");

        // write file contents
        if (fseek(tfp, currentHeaderOffset + BLOCK_SIZE, SEEK_SET) != 0) {
            perror("Failed to seek to end of header block");
            return EXIT_FAILURE;
        }
        FILE* fp = fopen(argv[argnumber], "r");
        if (fp == NULL) {
            perror("Failed to open source file for reading");
            return EXIT_FAILURE;
        }

        char c;
        while ((c = fgetc(fp)) != EOF) {
            fputc(c, tfp);
        }

        fclose(fp);

        // calculate chksum
        if (fseek(tfp, currentHeaderOffset, SEEK_SET) != 0) {
            perror("Failed to seek to beginning of header block");
            return EXIT_FAILURE;
        }
        int chksum = 0;
        for (int i = 0; i < 512; i++) {
            c = fgetc(tfp);
            chksum += c;
        }
        //write the checksum
        if (fseek(tfp, currentHeaderOffset + chksumOffset, SEEK_SET) != 0) {
            perror("Failed to seek to chksumOffset");
            return EXIT_FAILURE;
        }
        fprintf(tfp, "%0*o ", chksumLength-1, chksum);

        // update current header position
        currentHeaderOffset = currentHeaderOffset + BLOCK_SIZE + ((BLOCK_SIZE - 1 + fileSize) / BLOCK_SIZE)*BLOCK_SIZE;

    }
    // end of tar file

    // write 2 logical blocks of zeros at end of file
    if (fseek(tfp, currentHeaderOffset, SEEK_SET) != 0) {
        perror("Failed to seek to end of file data");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < 1024; i++) {
        fputc('\0', tfp);
    }

    fclose(tfp);

    return EXIT_SUCCESS;
}



