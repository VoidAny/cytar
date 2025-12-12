# CyTar

### *A Simple Tar Archive Utility written in C*



## 📘 Project Overview

CyTar is a simplified implementation of the Unix `tar` (tape archive) utility, developed as part of our **EE2850** course project.  
This program enables users to **bundle multiple files into a single archive** and **extract them later**, illustrating how file I/O, command-line arguments, and data structures can be utilized in C to manage file operations.



## 🧠 Learning Objectives

This project was designed to help students:
- Understand **file input/output** operations in C.
- Work with **command-line arguments** and **file handling**.
- Gain experience with **binary and text-based file manipulation**.
- Practice **modular programming** and **documentation**.



## 🖥️ Usage

### Compilation
Compile the program using `gcc`:
```bash
gcc cytar -o cytar.c
```

### Basic Commands

#### Create an archive
```bash
./cytar c archive.cytar file1.txt file2.txt file3.c
```
Creates `archive.cytar` containing the listed files.

#### List contents of an archive
```bash
./cytar t archive.cytar
```
Displays a list of files stored in the archive.

#### Extract files from an archive
```bash
./cytar x archive.cytar
```
Extracts all files contained in the archive into the current directory.



## 🧩 Program Structure

```
cytar/
│
├── cytar.c          # Main source code
├── cytar.h          # Header file (function declarations & structures)
├── Makefile         # Optional, for easy compilation
└── README.md        # Project documentation
```

**Core components:**
- **Structures:** store file metadata (name, size, etc.)
- **Functions:** handle archiving, extracting, and listing



## 🧑‍💻 Team Members

- Michael Stocki
- Yassin Younes
- Bhargava Malya

**Course:** EE 2850  
**Instructor:** Prof. Ahmed Shakil  
**Semester:** Fall 2025

### References
- https://pubs.opengroup.org/onlinepubs/9699919799/utilities/pax.html#tag_20_92_13_06
- https://www.libarchive.org/
- https://www.gnu.org/software/tar/

---
