#include "IndexFileManager.h"
#include "SearchNavigation.h"
#include "Insertion.h"
#include "Tests.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool readNumber(const string& prompt, int& value)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return false;
        stringstream input(line);
        string extra;
        if (input >> value && !(input >> extra))
            return true;
        cout << "Please enter a whole number.\n";
    }
}

bool fileExists(const string& filename)
{
    ifstream file(filename, ios::binary);
    return file.good();
}

void createIndex(const string& filename)
{
    if (fileExists(filename))
    {
        string answer;
        cout << filename << " already exists. Erase it and start again? (y/n): ";
        getline(cin, answer);
        if (answer != "y" && answer != "Y")
        {
            cout << "Kept the existing file.\n";
            return;
        }
    }
    int count;
    if (readNumber("Number of nodes including header (example: 10): ", count))
        CreateIndexFileFile(filename, count);
}

int main(int argc, char* argv[])
{
    const string index = argc > 1 ? argv[1] : "index.bin";
    const string examplesFile = "pdf_examples.bin";
    string active = index;
    cout << "Modified B-Tree | File management, search and insertion\n";

    while (true)
    {
        cout << "\nActive file: " << active
             << "\n1. Create an empty index file (" << index << ")"
             << "\n2. Display index file content"
             << "\n3. Search for a key"
             << "\n4. Run the assignment examples (" << examplesFile << ")"
             << "\n5. Insert a new record"
             << "\n6. Run test cases"
             << "\n7. Switch back to " << index
             << "\n0. Exit\n";
        int choice;
        if (!readNumber("Choice: ", choice) || choice == 0)
            break;

        if (choice == 1)
        {
            createIndex(index);
            active = index;
        }
        else if (choice == 4)
        {
            runExamples(examplesFile, true);
            active = examplesFile;
        }
        else if (choice == 6)
            runTests();
        else if (choice == 7)
            active = index;
        else if (choice == 2 || choice == 3 || choice == 5)
        {
            if (!fileExists(active))
            {
                cout << "Cannot open " << active << ". Create it first (option 1).\n";
                continue;
            }
            if (choice == 2)
            {
                DisplayIndexFileContent(active);
                continue;
            }

            int key;
            if (!readNumber("Key: ", key))
                break;
            if (choice == 3)
            {
                int offset = SearchARecord(active, key);
                if (offset == -1)
                    cout << "Key not found (-1)\n";
                else
                    cout << "Byte offset: " << offset << '\n';
            }
            else
            {
                int offset;
                if (!readNumber("Byte offset: ", offset))
                    break;
                int node = InsertNewRecordAtIndex(active, key, offset);
                if (node == -1)
                    cout << "Insertion failed (-1)\n";
                else
                    cout << "Inserted into node " << node << '\n';
            }
        }
        else
            cout << "Choose a number from 0 to 7.\n";
    }
    return 0;
}
