#include "SearchNavigation.h"
#include "IndexFileManager.h"

using namespace std;

int SearchNavigation::CountEntries(const Node& node)
{
    int count = 0;

    for (int i = 1; i < NODE_SIZE; i += 2)
    {
        if (node.data[i] == -1)
            break;

        count++;
    }

    return count;
}

int SearchNavigation::ChooseChildPosition(const Node& node, int key)
{
    if (node.data[0] != 1)
        return -1;

    int count = CountEntries(node);

    if (count == 0)
        return -1;

    for (int i = 0; i < count; i++)
    {
        if (key <= node.data[1 + 2 * i])
            return i;
    }

    return count - 1;
}

int SearchNavigation::FindLeaf(fstream& file, int key, vector<int>& path)
{
    path.clear();

    int current = 1;

    Node node;

    for (int depth = 0; depth < 1000; depth++)
    {

        if (!IndexFileManager::ReadNode(file, current, node))
            return -1;

        if (node.data[0] == -1)
            return -1;

        if (node.data[0] != 0 && node.data[0] != 1)
            return -1;

        path.push_back(current);

        if (node.data[0] == 0)
            return current;

        int pos = ChooseChildPosition(node, key);

        if (pos == -1)
            return -1;

        current = node.data[2 + 2 * pos];

        if (current <= 0)
            return -1;
    }

    return -1;
}

int SearchNavigation::SearchARecord(string filename, int RecordID)
{
    fstream file(filename, ios::in | ios::binary);

    if (!file)
        return -1;

    vector<int> path;

    // Find the leaf node
    int leafIndex = FindLeaf(file, RecordID, path);

    if (leafIndex == -1)
    {
        file.close();
        return -1;
    }

    Node leaf;

    // Read the leaf node
    if (!IndexFileManager::ReadNode(file, leafIndex, leaf))
    {
        file.close();
        return -1;
    }

    int count = CountEntries(leaf);

    // Search for the required RecordID
    for (int i = 0; i < count; i++)
    {
        if (leaf.data[1 + 2 * i] == RecordID)
        {
            int byteOffset = leaf.data[2 + 2 * i];

            file.close();
            return byteOffset;
        }
    }

    file.close();
    return -1;
}

int SearchARecord(string filename, int RecordID)
{
    return SearchNavigation::SearchARecord(filename, RecordID);
}
