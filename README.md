# Inverted Search Engine in C

A modular, command-line inverted index search engine implemented from scratch in C. Designed around low-level memory management and deterministic data structures, the engine parses multiple text files, maps unique words to a **27-Bucket Hash Table** with nested linked-list chains, and supports fast keyword lookup, database serialization, and incremental state restoration.

---

## Key Features & Edge-Case Validations
* **Command-Line Argument (CLA) Sanitization (`file_validation.c`):**
  * Rejects non-`.txt` file extensions via `strrchr()`.
  * Detects missing/unreadable files and skips `0`-byte empty files via `fseek()` / `ftell()`.
  * Deduplicates repeated filenames in the argument vector before building the processing queue (`Flist`).
* **$O(1)$ Average Bucket Lookup (`get_index`):** Maps words to 27 hash buckets (`0–25` for case-insensitive alphabetical characters `A–Z`/`a–z`, and `26` for digits and special symbols).
* **Database Serialization & Overwrite Protection (`save_database.c`):** Exports the in-memory index to a structured `#index;word;file_count;filename;word_count;#` format, prompting the user to overwrite or specify a new filename if the target backup already exists.
* **Incremental Restore Optimization (`Update` $\rightarrow$ `Create`):** Restores state from a saved backup file (`update_database.c`) while automatically pruning already-indexed filenames from the pending CLA linked list (`delete_file_from_list`), avoiding redundant file I/O when indexing new files afterward.
* **State-Machine Menu Guards:** Prevents duplicate database creation (`create` $\rightarrow$ `create`), duplicate restores (`update` $\rightarrow$ `update`), and state corruption (`create` $\rightarrow$ `update`).

---

## Core Data Structures & Algorithms

The engine uses a hybrid hash-chaining architecture combining four custom structures:
1. **`Flist` (Singly Linked List):** Maintains the validated queue of input `.txt` files passed via CLI.
2. **`HashHead` (Static Array of 27 Buckets):** Serves as the primary hash table (`HT_arr[27]`), mapping the first character of each token to its corresponding collision chain.
3. **`MainNode` (Singly Linked List):** Stores each unique word, the total number of files containing that word (`file_count`), a pointer to the next `MainNode` in the bucket (`main_link`), and a head pointer (`sub_link`) to its file occurrences.
4. **`SubNode` (Singly Linked List):** Tracks per-file term frequency (`word_count`) and the source `filename` for each `MainNode`.

```text
HT_arr[27]
  ├── [0] ──► MainNode("apple", files: 2) ──► NULL
  │             └── SubNode("f1.txt", count: 2) ──► SubNode("f2.txt", count: 1) ──► NULL
  ├── [1] ──► MainNode("banana", files: 2) ──► NULL
  │             └── SubNode("f1.txt", count: 1) ──► SubNode("f2.txt", count: 1) ──► NULL
  ...
  └── [26] ─► MainNode("123", files: 1) ──► NULL
                └── SubNode("f3.txt", count: 1) ──► NULL
```

---

## Time & Space Complexity Analysis

| Operation | Time Complexity | Space Complexity | Implementation Notes |
| :--- | :--- | :--- | :--- |
| **Hash Bucket Lookup (`get_index`)** | $O(1)$ | $O(1)$ | Direct ASCII offset mapping (`0–25` alphabetic, `26` misc) |
| **Database Indexing (`create_database`)** | $O(W \times (K + F))$ | $O(U + P)$ | $W$ total words, $K$ bucket chain length, $F$ files per word, $U$ unique words, $P$ word-file pairs |
| **Keyword Search (`search_database`)** | $O(K + F)$ | $O(1)$ | Direct jump to `HT_arr[index]` followed by bucket chain traversal |
| **Display Database (`display_database`)** | $O(U + P)$ | $O(1)$ | Single pass across all 27 buckets and nested `SubNode` chains |

---

## File Architecture

```text
inverted-search-engine-c/
├── main.h               # Struct definitions, status/ANSI color macros, and prototypes
├── main.c               # Entry point, CLI validation trigger, and state-guarded menu loop
├── file_validation.c    # CLA validation, SLL insertion, deduplication, and node deletion
├── create_database.c    # Hash indexing logic, dynamic MainNode/SubNode allocation
├── display_database.c   # Formatted single-row terminal table renderer
├── search_database.c    # Hash-bucket lookup and per-file frequency reporting
├── save_database.c      # Delimited backup file exporter with overwrite confirmation
├── update_database.c    # Line-by-line backup parser (strtok) and Flist pruning
├── Makefile             # Automated multi-file compilation and cleanup rules
├── f1.txt               # Sample dataset 1
├── f2.txt               # Sample dataset 2
├── f3.txt               # Sample dataset 3
└── README.md            # Project documentation
```

---

## Build & Run Commands

### Compile with Makefile
```bash
make
```

### Alternative Direct GCC Compilation
```bash
gcc -Wall -Wextra -g *.c -o in_serach.out
```

### Execute with Sample Files
```bash
./in_serach.out f1.txt f2.txt f3.txt
```

### Clean Build Artifacts
```bash
make clean
```

---

## Sample Terminal Session

```text
$ ./in_serach.out f1.txt empty.txt invalid.c f1.txt f2.txt f3.txt
Warning: empty.txt is empty
Warning: invalid.c is not a .txt file
Warning: f1.txt is repeated in arguments
Valid files in list: f1.txt -> f2.txt -> f3.txt -> NULL

=============================
      INVERTED SEARCH MENU   
=============================
1. Create Database
2. Display Database
3. Search Database
4. Save Database
5. Update Database
6. Exit
Enter your choice: 1
Info: Database created successfully!

Enter your choice: 2
==========================================================================================
[0 ] apple           2 file(s)  f1.txt : 2 time(s)  f2.txt : 1 time(s)
[1 ] banana          2 file(s)  f1.txt : 1 time(s)  f2.txt : 1 time(s)
[2 ] cherry          2 file(s)  f1.txt : 1 time(s)  f3.txt : 1 time(s)
[3 ] date            2 file(s)  f2.txt : 1 time(s)  f3.txt : 1 time(s)
[4 ] elderberry      1 file(s)  f3.txt : 1 time(s)
[26] 123             1 file(s)  f3.txt : 1 time(s)
==========================================================================================

Enter your choice: 3
Enter word to search: apple
Word apple is present in 2 file(s)
In file f1.txt 2 time(s)
In file f2.txt 1 time(s)

Enter your choice: 4
Enter filename to save database (e.g. database.txt): backup.txt
Info: Database saved successfully in backup.txt.

Enter your choice: 6
Exiting application. Goodbye!
```
