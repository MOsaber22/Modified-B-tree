# Modified B-Tree Index

A C++ implementation of a Modified B-Tree index using binary files for persistent storage, developed as part of the File Management and Processing course.

## 📌 Project Overview

This project implements a Modified B-Tree that stores and manages fixed-length nodes in a binary file. It supports efficient record insertion, searching, node allocation, redistribution, and splitting while maintaining a balanced tree structure.

## 🎯 Objectives

- Implement a disk-based Modified B-Tree.
- Manage fixed-length records using binary files.
- Maintain sorted keys within nodes.
- Support efficient searching and insertion.
- Handle node overflow using redistribution and splitting.
- Manage available nodes using a linked free list.

## 🛠️ Technologies

- C++
- Binary File Handling
- Standard Template Library (STL)

## 🌳 B-Tree Structure

Each node contains 11 integers, consisting of one status flag and five key-reference pairs.

```text
[Flag | K1 R1 | K2 R2 | K3 R3 | K4 R4 | K5 R5]
```

| Flag | Node Type | Reference |
|------|-----------|-----------|
| -1 | Empty Node | Next available node |
| 0 | Leaf Node | Byte offset in the data file |
| 1 | Internal Node | Child node index |

### Storage Rules

- Node 0 stores the index of the first available node.
- Node 1 is always the root node.
- Each node can contain a maximum of five entries.
- Empty nodes are connected through a linked free list.
- Unused entries are initialized to `-1`.
- Internal nodes store the maximum key of each corresponding child.

### Example

```text
                  [10 | 24]
                  /       \
                 /         \
         [3, 7, 10]    [14, 19, 24]
           Node 2          Node 3
```

## ⚙️ Core Functions

| Function | Description |
|----------|-------------|
| `CreateIndexFileFile()` | Creates and initializes the binary index file. |
| `InsertNewRecordAtIndex()` | Inserts a new key and byte offset into the tree. |
| `SearchARecord()` | Searches for a key and returns its byte offset. |
| `DisplayIndexFileContent()` | Displays the contents of the index file. |
| `ReadNode()` | Reads a node from the binary file. |
| `WriteNode()` | Writes a node to the binary file. |
| `AllocateNode()` | Allocates an available node from the free list. |
| `FindLeaf()` | Locates the appropriate leaf node. |
| `Redistribute()` | Redistributes entries between sibling nodes. |
| `SplitNode()` | Splits an overflowing node. |

## 👥 Team Responsibilities

| Member | Responsibility | Status |
|--------|----------------|--------|
| Member 1 | File Management & Storage 
| Member 2 | Searching & Navigation 
| Member 3 | Basic Insertion 
| Member 4 | Redistribution 
| Member 5 | Splitting 
| Member 6 | Display, Integration & Testing 

### Member 1 – File Management

- Design `Node` and `Entry` structures.
- Create and initialize the binary index file.
- Implement node reading and writing.
- Manage node allocation and the free list.

### Member 2 – Searching & Navigation

- Locate the appropriate leaf node.
- Determine the correct child during traversal.
- Store the traversal path.
- Implement record searching.

### Member 3 – Basic Insertion

- Implement the main insertion function.
- Handle insertion into an empty tree.
- Insert entries in ascending order.
- Handle duplicate keys according to the agreed policy.
- Update parent keys when necessary.
- Integrate redistribution and splitting functions.

### Member 4 – Redistribution

- Check left and right siblings.
- Redistribute entries when space is available.
- Maintain sorted keys.
- Update affected parent entries.

### Member 5 – Splitting

- Implement leaf node splitting.
- Implement internal node splitting.
- Handle cascading splits.
- Handle root splitting while maintaining root index 1.

### Member 6 – Display, Integration & Testing

- Implement index file display.
- Develop the main program and test driver.
- Integrate all project components.
- Test assignment examples and edge cases.
- Verify the final binary file contents.
