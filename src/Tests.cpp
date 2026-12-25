#include "Tests.h"
#include "IndexFileManager.h"
#include "SearchNavigation.h"
#include "Insertion.h"
#include <cstdio>
#include <iostream>
#include <vector>

using namespace std;

// ---------------------------------------------------------------
// Assignment examples 
// ---------------------------------------------------------------

struct Record
{
    int key;
    int offset;
};

struct Example
{
    string title;
    vector<Record> records;
    vector<Node> expected;
};

const int EXAMPLE_NODES = 10;

static vector<Example> getExamples()
{
    return {
        {"Page 1 - fill the root leaf",
         {{3, 12}, {7, 24}, {10, 48}, {24, 60}, {14, 72}},
         {{{-1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{0, 3, 12, 7, 24, 10, 48, 14, 72, 24, 60}}}},

        {"Page 2 - root splitting",
         {{19, 84}},
         {{{-1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 10, 2, 24, 3, -1, -1, -1, -1, -1, -1}},
          {{0, 3, 12, 7, 24, 10, 48, -1, -1, -1, -1}},
          {{0, 14, 72, 19, 84, 24, 60, -1, -1, -1, -1}}}},

        {"Pages 2-3 - normal insertion and new maximum",
         {{30, 196}, {15, 108}, {1, 120}, {5, 132}},
         {{{-1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 10, 2, 30, 3, -1, -1, -1, -1, -1, -1}},
          {{0, 1, 120, 3, 12, 5, 132, 7, 24, 10, 48}},
          {{0, 14, 72, 15, 108, 19, 84, 24, 60, 30, 196}}}},

        {"Page 3 - leaf splitting",
         {{2, 144}},
         {{{-1, 5, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 3, 2, 10, 4, 30, 3, -1, -1, -1, -1}},
          {{0, 1, 120, 2, 144, 3, 12, -1, -1, -1, -1}},
          {{0, 14, 72, 15, 108, 19, 84, 24, 60, 30, 196}},
          {{0, 5, 132, 7, 24, 10, 48, -1, -1, -1, -1}}}},

        {"Page 4 - normal insertion",
         {{8, 156}, {9, 168}},
         {{{-1, 5, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 3, 2, 10, 4, 30, 3, -1, -1, -1, -1}},
          {{0, 1, 120, 2, 144, 3, 12, -1, -1, -1, -1}},
          {{0, 14, 72, 15, 108, 19, 84, 24, 60, 30, 196}},
          {{0, 5, 132, 7, 24, 8, 156, 9, 168, 10, 48}}}},

        {"Pages 4-5 - redistribution to the left",
         {{6, 180}},
         {{{-1, 5, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 5, 2, 10, 4, 30, 3, -1, -1, -1, -1}},
          {{0, 1, 120, 2, 144, 3, 12, 5, 132, -1, -1}},
          {{0, 14, 72, 15, 108, 19, 84, 24, 60, 30, 196}},
          {{0, 6, 180, 7, 24, 8, 156, 9, 168, 10, 48}}}},

        {"Page 5 - normal insertion",
         {{4, 192}},
         {{{-1, 5, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 5, 2, 10, 4, 30, 3, -1, -1, -1, -1}},
          {{0, 1, 120, 2, 144, 3, 12, 4, 192, 5, 132}},
          {{0, 14, 72, 15, 108, 19, 84, 24, 60, 30, 196}},
          {{0, 6, 180, 7, 24, 8, 156, 9, 168, 10, 48}}}},

        {"Page 6 - leaf splitting",
         {{11, 204}},
         {{{-1, 6, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 5, 2, 10, 4, 15, 3, 30, 5, -1, -1}},
          {{0, 1, 120, 2, 144, 3, 12, 4, 192, 5, 132}},
          {{0, 11, 204, 14, 72, 15, 108, -1, -1, -1, -1}},
          {{0, 6, 180, 7, 24, 8, 156, 9, 168, 10, 48}},
          {{0, 19, 84, 24, 60, 30, 196, -1, -1, -1, -1}}}},

        {"Page 7 - normal insertion",
         {{12, 216}, {13, 228}, {17, 240}, {18, 252}},
         {{{-1, 6, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 5, 2, 10, 4, 15, 3, 30, 5, -1, -1}},
          {{0, 1, 120, 2, 144, 3, 12, 4, 192, 5, 132}},
          {{0, 11, 204, 12, 216, 13, 228, 14, 72, 15, 108}},
          {{0, 6, 180, 7, 24, 8, 156, 9, 168, 10, 48}},
          {{0, 17, 240, 18, 252, 19, 84, 24, 60, 30, 196}}}},

        {"Page 8 - leaf splitting, the root becomes full",
         {{16, 264}},
         {{{-1, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 5, 2, 10, 4, 15, 3, 18, 5, 30, 6}},
          {{0, 1, 120, 2, 144, 3, 12, 4, 192, 5, 132}},
          {{0, 11, 204, 12, 216, 13, 228, 14, 72, 15, 108}},
          {{0, 6, 180, 7, 24, 8, 156, 9, 168, 10, 48}},
          {{0, 16, 264, 17, 240, 18, 252, -1, -1, -1, -1}},
          {{0, 19, 84, 24, 60, 30, 196, -1, -1, -1, -1}}}},

        {"Page 9 - cascading split up to the root, file is full",
         {{0, 276}},
         {{{-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
          {{1, 10, 8, 30, 9, -1, -1, -1, -1, -1, -1}},
          {{0, 0, 276, 1, 120, 2, 144, -1, -1, -1, -1}},
          {{0, 11, 204, 12, 216, 13, 228, 14, 72, 15, 108}},
          {{0, 6, 180, 7, 24, 8, 156, 9, 168, 10, 48}},
          {{0, 16, 264, 17, 240, 18, 252, -1, -1, -1, -1}},
          {{0, 19, 84, 24, 60, 30, 196, -1, -1, -1, -1}},
          {{0, 3, 12, 4, 192, 5, 132, -1, -1, -1, -1}},
          {{1, 2, 2, 5, 7, 10, 4, -1, -1, -1, -1}},
          {{1, 15, 3, 18, 5, 30, 6, -1, -1, -1, -1}}}}
    };
}


// Read every node of the file into memory.
static vector<Node> readAllNodes(const string& filename)
{
    vector<Node> nodes;
    fstream file(filename, ios::binary | ios::in);
    Node node;
    while (IndexFileManager::ReadNode(file, static_cast<int>(nodes.size()), node))
        nodes.push_back(node);
    return nodes;
}

static bool sameNodes(const vector<Node>& a, const vector<Node>& b)
{
    if (a.size() != b.size())
        return false;
    for (size_t i = 0; i < a.size(); ++i)
        for (int j = 0; j < NODE_SIZE; ++j)
            if (a[i].data[j] != b[i].data[j])
                return false;
    return true;
}

static Node freeNode(int next)
{
    Node node = {{-1, next, -1, -1, -1, -1, -1, -1, -1, -1, -1}};
    return node;
}

static bool matchesTable(const string& filename, const vector<Node>& expected)
{
    vector<Node> actual = readAllNodes(filename);
    if (actual.size() != static_cast<size_t>(EXAMPLE_NODES))
    {
        cout << "MISMATCH: the file does not have " << EXAMPLE_NODES << " nodes.\n";
        return false;
    }

    bool match = true;
    for (int i = 0; i < EXAMPLE_NODES; ++i)
    {
        Node wanted;
        if (i < static_cast<int>(expected.size()))
            wanted = expected[i];
        else
            wanted = freeNode(i + 1 < EXAMPLE_NODES ? i + 1 : -1);

        for (int j = 0; j < NODE_SIZE; ++j)
        {
            int got = actual[i].data[j];
            if (got == wanted.data[j])
                continue;

            cout << "MISMATCH: node " << i << ", integer " << j << ": PDF "
                 << wanted.data[j] << ", file " << got << '\n';
            match = false;
        }
    }

    if (match)
        cout << "MATCH with the PDF table\n";
    return match;
}

static bool leafHasKey(const string& filename, int index, int key)
{
    vector<Node> nodes = readAllNodes(filename);
    if (index < 1 || index >= static_cast<int>(nodes.size()) || nodes[index].data[0] != 0)
        return false;
    for (int i = 0; i < SearchNavigation::CountEntries(nodes[index]); ++i)
        if (nodes[index].data[1 + 2 * i] == key)
            return true;
    return false;
}

bool runExamples(const string& filename, bool showTables)
{
    CreateIndexFileFile(filename, EXAMPLE_NODES);
    vector<Example> examples = getExamples();
    int matched = 0;

    for (const Example& example : examples)
    {
        bool returnedCorrectly = true;
        cout << "\n=== " << example.title << " ===\n";
        for (const Record& record : example.records)
        {
            int node = InsertNewRecordAtIndex(filename, record.key, record.offset);
            cout << "Insert " << record.key << ", " << record.offset
                 << " -> node " << node << '\n';
            if (!leafHasKey(filename, node, record.key))
            {
                cout << "MISMATCH: key " << record.key << " is not in node " << node << '\n';
                returnedCorrectly = false;
            }
        }
        if (showTables)
            DisplayIndexFileContent(filename);
        if (matchesTable(filename, example.expected) && returnedCorrectly)
            ++matched;
    }

    cout << "\nPDF examples: " << matched << " of " << examples.size() << " matched.\n";
    return matched == static_cast<int>(examples.size());
}

// ---------------------------------------------------------------
// Test cases
// ---------------------------------------------------------------

static void check(const string& name, bool ok, int& passed, int& total)
{
    ++total;
    if (ok)
        ++passed;
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

void runTests()
{
    const string file = "btree_test.bin";
    int passed = 0;
    int total = 0;

    cout << "\n--- Creating an index ---\n";
    CreateIndexFileFile(file, 10);
    vector<Node> nodes = readAllNodes(file);
    vector<Node> empty;
    empty.push_back(freeNode(1));
    for (int i = 1; i < 10; ++i)
        empty.push_back(freeNode(i < 9 ? i + 1 : -1));
    check("File has 10 nodes", nodes.size() == 10, passed, total);
    check("Node 0 points to node 1", !nodes.empty() && nodes[0].data[1] == 1, passed, total);
    check("Free List and initial values are correct", sameNodes(nodes, empty), passed, total);

    cout << "\n--- Empty tree ---\n";
    check("Search in an empty tree returns -1", SearchARecord(file, 3) == -1, passed, total);

    cout << "\n--- PDF examples ---\n";
    check("All PDF tables and returned nodes match", runExamples(file, false), passed, total);

    cout << "\n--- Searching after splitting and redistribution ---\n";
    check("Search 3 returns 12", SearchARecord(file, 3) == 12, passed, total);
    check("Search 7 returns 24", SearchARecord(file, 7) == 24, passed, total);
    check("Search 19 returns 84", SearchARecord(file, 19) == 84, passed, total);
    check("Search 24 returns 60", SearchARecord(file, 24) == 60, passed, total);
    check("Search 20 (missing) returns -1", SearchARecord(file, 20) == -1, passed, total);
    check("Search 99 (above all keys) returns -1", SearchARecord(file, 99) == -1, passed, total);
    bool allFound = true;
    for (const Example& example : getExamples())
        for (const Record& record : example.records)
            if (SearchARecord(file, record.key) != record.offset)
                allFound = false;
    check("Every inserted key still has its offset", allFound, passed, total);

    cout << "\n--- Duplicate key ---\n";
    nodes = readAllNodes(file);
    check("Inserting key 7 again returns -1",
          InsertNewRecordAtIndex(file, 7, 999) == -1, passed, total);
    check("The file did not change", sameNodes(nodes, readAllNodes(file)), passed, total);

    cout << "\n--- Insertion after a split ---\n";
    check("Key 21 goes to node 6", InsertNewRecordAtIndex(file, 21, 300) == 6, passed, total);
    check("Search 21 returns 300", SearchARecord(file, 21) == 300, passed, total);

    cout << "\n--- Redistribution to the right ---\n";
    CreateIndexFileFile(file, 10);
    for (int key : {10, 20, 30, 40, 50, 60, 5, 6})
        InsertNewRecordAtIndex(file, key, key * 10);
    check("Key 7 goes to node 2", InsertNewRecordAtIndex(file, 7, 70) == 2, passed, total);
    nodes = readAllNodes(file);
    check("Key 30 moved to node 3", nodes[3].data[1] == 30, passed, total);
    check("Parent key of node 2 became 20", nodes[1].data[1] == 20, passed, total);
    check("No new node was used", nodes[0].data[1] == 4, passed, total);
    check("Search 30 returns 300", SearchARecord(file, 30) == 300, passed, total);

    cout << "\n--- Not enough free nodes ---\n";
    CreateIndexFileFile(file, 3);
    for (int key : {1, 2, 3, 4, 5})
        InsertNewRecordAtIndex(file, key, key * 10);
    nodes = readAllNodes(file);
    check("Sixth key returns -1", InsertNewRecordAtIndex(file, 6, 60) == -1, passed, total);
    check("The file did not change", sameNodes(nodes, readAllNodes(file)), passed, total);

    remove(file.c_str());
    cout << "\nResult: " << passed << " of " << total << " tests passed.\n";
}