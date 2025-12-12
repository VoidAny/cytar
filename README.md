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
gcc cytar.c create.c extract.c list.c -o cytar
```

### Basic Commands

#### Create an archive
```bash
./cytar cf archive.tar file1.txt file2.txt file3.c
```
Creates `archive.tar` containing the listed files.

#### List contents of an archive
```bash
./cytar tf archive.tar
```
Displays a list of files stored in the archive.

#### Extract files from an archive
```bash
./cytar xf archive.tar
```
Extracts all files contained in the archive into the current directory.



## 🧩 Program Structure


```
cytar/
│
├── cytar.c          # Main program
├── create.c         # Create tar file fuctionality
├── list.c           # List tar file fuctionality
├── extract.c        # Extract tar file fuctionality
├── cytar.h          # Header file (contains cross file functions)
└── README.md        # Project documentation
```

**Core components:**
- **Structures:** store file metadata (name, size, etc.)
- **Functions:** handle archiving, extracting, and listing

## 🔨 Improvements/TODO
- [ ] Support for non-regular file types
- [ ] Write metadata to files when extracting an archive
- [ ] Store user name and group name when creating archives

## 🧑‍💻 Team Members

- Michael Stocki
- Yassin Younes
- Bhargava Malya

**Course:** EE 2850  
**Instructor:** Prof. Ahmed Shakil  
**Semester:** Fall 2025

[Proposal Document](https://iastate.box.com/s/v37qfc9w0dheqs1e6vgwtn0h6sjqc8sd)

### References
- https://pubs.opengroup.org/onlinepubs/9699919799/utilities/pax.html#tag_20_92_13_06
- https://www.libarchive.org/
- https://www.gnu.org/software/tar/

---
