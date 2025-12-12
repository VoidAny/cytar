/* This file contains the numerical offsets 
 * and lengths of each field in the header block 
 *
 * Lenghts and offsets are in Octets
 * See: https://pubs.opengroup.org/onlinepubs/9699919799/utilities/pax.html#tag_20_92_13_06 */

const int nameOffset = 0;
const int nameLength = 100;
const int modeOffset = 100;
const int modeLength = 8;
const int uidOffset = 108;
const int uidLength = 8;
const int gidOffset = 116;
const int gidLength = 8;
const int sizeOffset = 124;
const int sizeLength = 12;
const int mtimeOffset = 136;
const int mtimeLength = 12;
const int chksumOffset = 148;
const int chksumLength = 8;
const int typeflagOffset = 156;
const int typeflagLength = 1;
const int linknameOffset = 157;
const int linknameLength = 100;
const int magicOffset = 257;
const int magicLength = 6;
const int versionOffset = 263;
const int versionLength = 2;
const int unameOffset = 265;
const int unameLength = 32;
const int gnameOffset = 297;
const int gnameLength = 32;
const int devmajorOffset = 329;
const int devmajorLength = 8;
const int devminorOffset = 337;
const int devminorLength = 8;
const int prefixOffset = 345;
const int prefixLength = 155;

const int BLOCK_SIZE = 512;
