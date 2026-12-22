#include "IndexFileManager.h"
#include "SearchNavigation.h"
#include "Insertion.h"
#include "Splitting.h"
#include <filesystem>
#include <iostream>

using namespace std;

// Page 2 is a fixed example for demonstrating search before insertion exists.
bool createExample(const string& filename)
{
    const Node nodes[] = {
        {{1, 10, 2, 24, 3, -1, -1, -1, -1, -1, -1}},
        {{0, 3, 12, 7, 24, 10, 48, -1, -1, -1, -1}},
        {{0, 14, 72, 19, 84, 24, 60, -1, -1, -1, -1}}
    };
    if (!IndexFileManager::CreateFile(filename, 10))
        return false;

    fstream file(filename, ios::binary | ios::in | ios::out);
    for (int i = 1; i <= 3; ++i)
    {
        if (IndexFileManager::AllocateNode(file) != i ||
            !IndexFileManager::WriteNode(file, i, nodes[i - 1]))
            return false;
    }
    return true;
}

int main(int argc, char* argv[])
{
    const string index = argc > 1 ? argv[1] : "index.bin";
    const string example = "page2_demo.bin";
    string active = index;
    cout << "Modified B-Tree | File management, search and insertion\n";

    while (true)
    {
        cout << "\nActive file: " << active
             << "\n1. Create an empty index"
             << "\n2. Display nodes"
             << "\n3. Search by key"
             << "\n4. Open the page 2 example"
             << "\n5. Switch back to " << index
             << "\n6. Insert a record into the active file"
             << "\n0. Exit\nChoice: ";
        string choice;
        if (!(cin >> choice) || choice == "0")
            break;

        if (choice == "1")
        {
            if (filesystem::exists(index))
            {
                cout << index << " already exists. Keeping its contents.\n";
                continue;
            }
            int count;
            cout << "Number of nodes including header (example: 10): ";
            if (!(cin >> count))
                return 1;
            CreateIndexFileFile(index, count);
            active = index;
        }
        else if (choice == "4")
        {
            if (!filesystem::exists(example) && !createExample(example))
            {
                cerr << "Could not create example.\n";
                continue;
            }
            active = example;
            DisplayIndexFileContent(active);
        }
        else if (choice == "5")
            active = index;
        else if (choice == "2" || choice == "3" || choice == "6")
        {
            if (!ifstream(active, ios::binary))
            {
                cout << "Cannot open " << active << ". Create it or open the example.\n";
                continue;
            }
            if (choice == "2")
                DisplayIndexFileContent(active);
            else
            {
                int key;
                cout << "Key: ";
                if (!(cin >> key))
                    return 1;
                if (choice == "6")
                {
                    int byteOffset;
                    cout << "Byte offset: ";
                    if (!(cin >> byteOffset))
                        return 1;
                    int node = InsertNewRecordAtIndex(active, key, byteOffset);
                    if (node == -1)
                        cout << "Insertion failed (-1)\n";
                    else
                        cout << "Inserted into node " << node << '\n';
                    continue;
                }
                int offset = SearchARecord(active, key);
                if (offset == -1)
                    cout << "Key not found (-1)\n";
                else
                    cout << "Byte offset: " << offset << '\n';
            }
        }
        else
            cout << "Choose a number from 0 to 6.\n";
    }
}
