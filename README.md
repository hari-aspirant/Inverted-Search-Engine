
# Inverted Search Using C

## Project Overview

The Inverted Search project is a file-based search engine developed using the C programming language. It uses hashing and linked lists to efficiently store, organize, and retrieve words from multiple text files.

The system creates an inverted index that maps each word to the files in which it appears, along with its frequency of occurrence. It also supports saving and restoring the database, allowing previously indexed information to be reused.

## Features

- Multiple text file processing.
- File validation and duplicate file detection.
- Empty and nonexistent file handling.
- Database creation using hashing.
- Efficient word searching across multiple files.
- Word frequency tracking in individual files.
- Structured database display.
- Database backup using text files.
- Database restoration using backup files.
- Prevention of duplicate file indexing.
- Menu-driven user interface.
- Modular programming using multiple source files.

## Technologies Used

- C Programming
- Data Structures
- Hash Tables
- Singly Linked Lists
- File Handling
- Dynamic Memory Allocation
- Structures and Pointers
- GCC Compiler
- Makefile
- Linux

## Data Structures Used

### Hash Table

A hash table consisting of 26 buckets is used to organize words based on their first alphabetic character.

- A/a → Index 0
- B/b → Index 1
- C/c → Index 2
- ...
- Z/z → Index 25

### Main Node

Each main node stores:

- Word
- Number of files containing the word
- Pointer to the next main node
- Pointer to the corresponding sub-node list

### Sub Node

Each sub-node stores:

- File name
- Word occurrence count in the file
- Pointer to the next sub-node

## Working Principle

1. Accept multiple text files through command-line arguments.
2. Validate the input files.
3. Store valid file names in a linked list.
4. Read each file word by word.
5. Calculate the hash index based on the first character.
6. Search for the word in the corresponding hash bucket.
7. Create a main node if the word does not exist.
8. Create or update sub-nodes based on the file name.
9. Maintain the occurrence count of each word.
10. Perform database operations through a menu-driven interface.

## Database Structure

```text
Hash Table
    |
    +-- [0] --> Apple --> Ant --> NULL
    |             |        |
    |             |        +--> f2.txt (1)
    |             |
    |             +--> f1.txt (2)
    |             |
    |             +--> f2.txt (1)
    |
    +-- [1] --> Ball --> NULL
    |             |
    |             +--> f1.txt (3)
    |
    +-- [2] --> Cat --> NULL
    |             |
    |             +--> f3.txt (2)
    |
    ...
    |
    +-- [25] --> NULL
```

## Project Structure

```text
Inverted-Search/
|
|-- main.c
|-- header.h
|-- validate.c
|-- create_database.c
|-- display_database.c
|-- search.c
|-- save_database.c
|-- update_database.c
|-- Makefile
|-- f1.txt
|-- f2.txt
|-- f3.txt
|-- back.txt
|-- README.md
```

## Database Operations

### 1. Create Database

Reads the validated text files and creates an inverted index using a hash table and linked lists.

### 2. Display Database

Displays the indexed words along with their hash index, file count, file names, and occurrence counts.

### 3. Search Database

Searches for a given word and displays the files containing that word along with its frequency in each file.

### 4. Save Database

Stores the created database in a backup text file for future use.

### 5. Update Database

Restores the previously saved database from a backup file and removes already indexed files from the pending file list to prevent duplicate indexing.

## Compilation and Execution

### Compile Using Makefile

```bash
make
```

### Execute the Program

```bash
./a.out f1.txt f2.txt f3.txt
```

### Manual Compilation

```bash
gcc main.c validate.c create_database.c display_database.c search.c save_database.c update_database.c -o a.out
```

## Sample Input

### f1.txt

```text
Hello World Hello
```

### f2.txt

```text
Hello Embedded Systems
```

### f3.txt

```text
Hello Hello Programming
```

## Sample Database Output

```text
Index   Word          FileCount   FileName   WordCount
------------------------------------------------------
4       Embedded      1           f2.txt     1
7       Hello         3           f1.txt     2
                                  f2.txt     1
                                  f3.txt     2
15      Programming   1           f3.txt     1
18      Systems       1           f2.txt     1
22      World         1           f1.txt     1
```

## Sample Search Operation

```text
Enter the word to search: Hello

Word found: Hello
Number of files: 3

File Name       Word Count
--------------------------
f1.txt          2
f2.txt          1
f3.txt          2
```

## Backup File Format

The database is stored in a structured format for easy restoration.

```text
#7;Hello;3;f1.txt;2;f2.txt;1;f3.txt;2#
#4;Embedded;1;f2.txt;1#
#18;Systems;1;f2.txt;1#
```

### Format

```text
#Index;Word;FileCount;FileName;WordCount;...#
```

## Technical Concepts Implemented

- Hashing and collision handling using separate chaining.
- Linked list creation and traversal.
- Dynamic memory allocation.
- File input and output operations.
- Command-line argument processing.
- String manipulation.
- Database serialization and restoration.
- Duplicate detection.
- Error handling and input validation.
- Modular software development.
- Automated compilation using Makefile.

## Real-World Applications

- Search engines.
- Document indexing systems.
- Digital libraries.
- Information retrieval systems.
- Log file analysis.
- Keyword-based document searching.
- Text processing applications.

## Learning Outcomes

Through this project, I gained practical experience in implementing hash tables, linked lists, efficient searching techniques, file handling, and dynamic memory management using C.

The project also strengthened my understanding of modular programming, debugging, database management, and problem-solving using data structures.

## Future Enhancements

- Case-insensitive word searching.
- Support for additional file formats.
- Phrase-based searching.
- Search result ranking based on word frequency.
- Improved memory and performance optimization.
- Graphical user interface.

## Author

**Hari Hara Ganesh A**

- B.E. Electrical and Electronics Engineering
- Advanced Embedded Systems Training at Emertxe, Bengaluru
- Interested in Embedded Systems, C Programming and Software Development

GitHub: https://github.com/hari-aspirant
