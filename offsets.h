/* This file contains the numerical offsets 
 * and lengths of each field in the header block 
 *
 * Lenghts and offsets are in Octets
 * See: https://pubs.opengroup.org/onlinepubs/9699919799/utilities/pax.html#tag_20_92_13_06 */

#define nameOffset 0
#define nameLength 100
#define modeOffset 100
#define modeLength 8
#define uidOffset 108
#define uidLength 8
#define gidOffset 116
#define gidLength 8
#define sizeOffset 124
#define sizeLength 12
#define mtimeOffset 136
#define mtimeLength 12
#define chksumOffset 148
#define chksumLength 8
#define typeflagOffset 156
#define typeflagLength 1
#define linknameOffset 157
#define linknameLength 100
#define magicOffset 257
#define magicLength 6
#define versionOffset 263
#define versionLength 2
#define unameOffset 265
#define unameLength 32
#define gnameOffset 297
#define gnameLength 32
#define devmajorOffset 329
#define devmajorLength 8
#define devminorOffset 337
#define devminorLength 8
#define prefixOffset 345
#define prefixLength 155

#define BLOCK_SIZE 512
