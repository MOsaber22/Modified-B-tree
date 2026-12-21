# Modified B-Tree

The shared 44-byte node layout lives in `include/Node.h`. File management and search each have a header in `include/` and an implementation in `src/`. Basic insertion lives in `include/Insertion.h` and `src/Insertion.cpp`.

## Run the program

Open the project folder in VS Code and press Ctrl+Shift+B to run the default B-Tree task. It compiles main.cpp together with src/*.cpp and uses include/ for headers. The active-file button only builds one file.

From PowerShell with MinGW g++ on PATH you can also run

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o build/btree.exe
./build/btree.exe
```

Choose 1 and enter 10 to create index.bin. Choose 2 to display it. Existing files are preserved. Choose 4 to open the separate page2_demo.bin example, then 3 and key 19 to see offset 84. Key 11 returns -1. Choose 5 to return to index.bin or 0 to quit.

The demo loads a fixed snapshot. Option 6 inserts into the active file, including the demo if selected. Changes persist. Duplicate keys, key -1 and negative offsets are rejected. Full leaves return -1 until redistribution and splitting are implemented. Page 2 lists offset 96 for key 30, while later tables show 196. Search returns the value stored in the file.

## Team workflow

Use one entry point in `main.cpp`. Each member adds implementation files under `src/` and shared declarations under `include/`. The build script picks up every source file automatically. Use the same program menu to exercise all operations.

Option 6 calls InsertNewRecordAtIndex. Redistribution and splitting are internal steps of insertion and need no separate menu options.

## Insertion notes

`SearchNavigation::FindLeaf(file, key, path)` includes both the root and the leaf in the path. It returns -1 for an unallocated root and for errors. Check the header and root before allocating the first node. `IndexFileManager::AllocateNode` clears all fields to -1, so set `data[0]` to 0 for a leaf before writing it back. Keys occupy odd positions and references follow each key.
