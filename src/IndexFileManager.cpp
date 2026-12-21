#include "IndexFileManager.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

using namespace std;

bool IndexFileManager::CreateFile(const string& filename, int numberOfRecords)
{
    if (numberOfRecords < 2)
    {
        cerr << "Error: at least 2 nodes are required "
             << "(Node 0 header and Node 1 root).\n";
        return false;
    }

    ofstream outFile(filename, ios::binary | ios::out | ios::trunc);

    if (!outFile)
    {
        cerr << "Error: could not create " << filename << '\n';
        return false;
    }

    Node node{};

    for (int i = 0; i < numberOfRecords; ++i)
    {
        fill(node.data, node.data + NODE_SIZE, -1);

        // Node 0 points to the first free node: Node 1.
        // Each free node points to the next free node.
        if (i == 0)
            node.data[1] = 1;
        else if (i < numberOfRecords - 1)
            node.data[1] = i + 1;
        else
            node.data[1] = -1;

        outFile.write(
            reinterpret_cast<const char*>(&node),
            sizeof(Node)
        );

        if (!outFile)
        {
            cerr << "Error while writing node " << i << ".\n";
            outFile.close();
            return false;
        }
    }

    outFile.close();
    return !outFile.fail();
}

bool IndexFileManager::ReadNode(fstream& file, int index, Node& node)
{
    if (!file || index < 0)
        return false;

    int totalNodes = GetNodeCount(file);
    if (totalNodes < 0 || index >= totalNodes)
        return false;

    streamoff position =
        static_cast<streamoff>(index) * sizeof(Node);

    file.clear();
    file.seekg(position, ios::beg);
    if (!file)
        return false;

    file.read(
        reinterpret_cast<char*>(&node),
        sizeof(Node)
    );

    return file.gcount() == static_cast<streamsize>(sizeof(Node));
}

bool IndexFileManager::WriteNode(fstream& file, int index, const Node& node)
{
    if (!file || index < 0)
        return false;

    int totalNodes = GetNodeCount(file);
    if (totalNodes < 0 || index >= totalNodes)
        return false;

    streamoff position =
        static_cast<streamoff>(index) * sizeof(Node);

    file.clear();
    file.seekp(position, ios::beg);
    if (!file)
        return false;

    file.write(
        reinterpret_cast<const char*>(&node),
        sizeof(Node)
    );

    file.flush();
    return file.good();
}

int IndexFileManager::AllocateNode(fstream& file)
{
    Node header;

    // Node 0 stores the first free node index in data[1].
    if (!ReadNode(file, 0, header))
        return -1;

    int freeIndex = header.data[1];
    if (freeIndex == -1)
        return -1;

    int totalNodes = GetNodeCount(file);
    if (freeIndex <= 0 || freeIndex >= totalNodes)
        return -1;

    Node freeNode;
    if (!ReadNode(file, freeIndex, freeNode))
        return -1;

    // A free node has -1 in data[0].
    if (freeNode.data[0] != -1)
        return -1;

    int nextFree = freeNode.data[1];
    if (nextFree != -1 &&
        (nextFree <= 0 || nextFree >= totalNodes))
        return -1;

    // Remove this node from the Free List.
    header.data[1] = nextFree;
    if (!WriteNode(file, 0, header))
        return -1;

    // Clear the allocated node. Insertion/Split will fill it later.
    fill(freeNode.data, freeNode.data + NODE_SIZE, -1);
    if (!WriteNode(file, freeIndex, freeNode))
        return -1;

    return freeIndex;
}

bool IndexFileManager::DisplayIndexFileContent(fstream& file)
{
    int totalNodes = GetNodeCount(file);
    if (totalNodes < 0)
        return false;

    cout << "\nIndex File Content\n";
    cout << "------------------\n";

    for (int i = 0; i < totalNodes; ++i)
    {
        Node node;
        if (!ReadNode(file, i, node))
        {
            cerr << "Could not read node " << i << ".\n";
            return false;
        }

        cout << "Node " << setw(2) << i << ": ";
        for (int j = 0; j < NODE_SIZE; ++j)
            cout << setw(5) << node.data[j] << ' ';
        cout << '\n';
    }

    return true;
}

int IndexFileManager::GetNodeCount(fstream& file)
{
    if (!file)
        return -1;

    file.clear();
    file.seekg(0, ios::end);
    if (!file)
        return -1;

    streamoff fileSize = file.tellg();

    if (fileSize < 0 || fileSize % sizeof(Node) != 0)
        return -1;

    return static_cast<int>(fileSize / sizeof(Node));
}

void CreateIndexFileFile(string filename, int numberOfRecords)
{
    if (IndexFileManager::CreateFile(filename, numberOfRecords))
        cout << "Index file created successfully.\n";
    else
        cout << "Index file creation failed.\n";
}

void DisplayIndexFileContent(string filename)
{
    fstream file(filename, ios::binary | ios::in);
    if (!file || !IndexFileManager::DisplayIndexFileContent(file))
        cerr << "Cannot display " << filename << '\n';
}
