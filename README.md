# Inverted Search

A command-line tool in C that indexes text files and tells you, for any word, **which files contain it and how many times**. It is the same idea a search engine uses: instead of scanning every file for each search, the program builds a database once and answers from memory.

The database is a **hash table of linked lists**, written from scratch with no external libraries.

## Features

- **Create** a database from any number of `.txt` files
- **Display** the whole database as a table
- **Search** a word (case-insensitive) and see its files and counts
- **Save** the database to a file
- **Update**: load a saved database back, then Create adds only the files that are not in it yet
- Input checks: `.txt` extension, file exists, file not empty, duplicate file names ignored, and a corrupt saved database is rejected with the line number

## How it works

Words are sorted into 28 buckets by their first character, so a search only walks one short chain.

```
hash table (28 buckets)     word nodes               file nodes
 [ 2] ---> [ c     | 1 file  ] ---> [h2.txt | 1]
 [ 7] ---> [ hello | 2 files ] ---> [h1.txt | 2] ---> [h3.txt | 1]
 [22] ---> [ world | 3 files ] ---> [h1.txt | 1] ---> [h2.txt | 1] ---> [h3.txt | 1]
```

| First character | Bucket |
|---|---|
| `a` to `z` (any case) | 0 to 25 |
| `0` to `9` | 26 |
| anything else | 27 |

Three structures are used:

| Structure | One node per | Holds |
|---|---|---|
| `File_node` | validated input file | file name |
| `Main_node` | unique word | word, `file_count`, link to its file nodes |
| `Sub_node` | word and file pair | file name, `word_count` |

For every word read from a file, the program applies one of three cases:

1. **New word:** create a main node and a sub node (`file_count = 1`, `word_count = 1`).
2. **Known word, new file:** add a sub node and increase `file_count`.
3. **Known word, same file:** increase `word_count`.

## Build and run

```
gcc *.c -o a.out
./a.out file1.txt file2.txt file3.txt
```

A menu appears:

```
1. Create database
2. Display database
3. Search database
4. Update database
5. Save database
6. Exit
```

## Example

Files used: `h1.txt` = `hello world hello`, `h2.txt` = `world of c`, `h3.txt` = `world hello new`.

Display:

```
------------------------------------------------------------
Index  Word                 Files  File (word count)
------------------------------------------------------------
2      c                    1      h2.txt(1)
7      hello                2      h1.txt(2) h3.txt(1)
13     new                  1      h3.txt(1)
14     of                   1      h2.txt(1)
22     world                3      h1.txt(1) h2.txt(1) h3.txt(1)
------------------------------------------------------------
```

Search for `world`:

```
Word "world" is present in 3 file(s):
  h1.txt               : 1 time(s)
  h2.txt               : 1 time(s)
  h3.txt               : 1 time(s)
```

## Save file format

One line per word:

```
#index;word;file_count;file1;count1;file2;count2;#
```

```
#7;hello;2;h1.txt;2;h3.txt;1;#
#22;world;3;h1.txt;1;h2.txt;1;h3.txt;1;#
```

Update reads these lines back and checks each one: the `#` markers, a valid index that matches the word's bucket, exactly `file_count` file and count pairs, and no repeated word. If a line is invalid, nothing is loaded and the line number is reported.

Update is allowed only while the database is empty. Files that were stored in the loaded backup are removed from the file list, so Create does not count them twice. Update followed by Create gives the same result as one Create over all the files.

## Project structure

| File | Purpose |
|---|---|
| `inverted.h` | structures, constants, prototypes |
| `main.c` | menu and program flow |
| `validate.c` | argument checks and the file list |
| `hash.c` | hash function |
| `create_db.c` | reading words, inserting into the table, freeing the table |
| `display.c` | prints the database |
| `search.c` | looks up one word |
| `save.c` | writes the database to a file |
| `update.c` | loads and validates a saved database |

## Concepts used

Hash table, singly linked lists (nested), dynamic memory with `malloc` and `free` , pointer-to-pointer parameters, file handling with `fopen`, `fscanf`, `fgets` and `fprintf`, string parsing with `strtok` and `strtol`.

## Limitations

- A word is anything between spaces, so `hello,` and `hello` are different words.
- A word containing `;` would break the save format.
- Words are limited to 49 characters and file names to 49 characters.
