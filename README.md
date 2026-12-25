# Modified B-Tree

A Modified B-tree index stored in a binary file (File Management and Processing, Assignment 2). It supports creating the index, displaying it, searching and inserting. Insertion uses redistribution and splitting when a leaf is full.

## Project structure

| Files | Content |
|---|---|
| `include/Node.h` | The shared 44-byte node (11 integers) |
| `IndexFileManager` | Create the file, read, write and allocate nodes, display |
| `SearchNavigation` | Find the leaf and search for a key |
| `Insertion` | Insert a record and update the parent keys |
| `Redistribution` | Move one entry from a full leaf to a sibling |
| `Splitting` | Split a leaf, a non-leaf node or the root |
| `Tests` | Assignment examples and test cases |
| `main.cpp` | The menu |

Each module has a header in `include/` and an implementation in `src/`.

## Run the program

In VS Code run the task "B-Tree: build and run", or run `./run.ps1` from PowerShell.

With MinGW g++ on PATH you can also run

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o build/btree.exe
./build/btree.exe
```

The `build` folder must exist before compiling.

## Menu

- **1**: Create an empty index file. It asks before erasing an existing one.
- **2**: Display the content of the active file, one node per line.
- **3**: Search for a key.
- **4**: Run the assignment examples on a new `pdf_examples.bin` and compare each step with the PDF table. This file then becomes the active file.
- **5**: Insert a new record into the active file.
- **6**: Run the test cases on a temporary file.
- **7**: Switch back to `index.bin`.
- **0**: Exit.

## Node layout

- `data[0]` is 0 for a leaf, 1 for a non-leaf node and -1 for a free node or the header.
- Keys are in `data[1], data[3], ...` and the reference of each key follows it: a byte offset in a leaf, a child node index in a non-leaf node.
- Each key in a non-leaf node is the largest key of its child.
- Node 0 holds the first free node in `data[1]`. Free nodes form a linked list the same way.
- The root is always node 1.

## Insertion rules

- Insertion returns the index of the node that received the record, or -1 if it was not inserted.
- A full leaf tries its left sibling, then its right sibling, and moves one entry. If both are full or missing, it splits.
- Redistribution applies to leaves only. A full non-leaf node is split.
- If there are not enough free nodes for a split, insertion returns -1 and the file does not change.
- Duplicate keys, key -1 and negative offsets are rejected.