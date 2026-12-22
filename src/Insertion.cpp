#include "Insertion.h"
#include "Splitting.h"
#include "IndexFileManager.h"
#include "SearchNavigation.h"
#include "Redistribution.h"
#include <iostream>
using namespace std;

// Shift whole pairs to keep each key with its offset.
static void InsertEntrySorted(Node &leaf, int count, int key, int offset)
{
    int slot = 1 + 2 * count;
    while (slot > 1 && leaf.data[slot - 2] > key)
    {
        leaf.data[slot] = leaf.data[slot - 2];
        leaf.data[slot + 1] = leaf.data[slot - 1];
        slot -= 2;
    }
    leaf.data[slot] = key;
    leaf.data[slot + 1] = offset;
}

bool UpdateParentKeys(fstream &file, const vector<int> &path, int maximum)
{
    for (size_t i = path.size() - 1; i > 0; --i)
    {
        Node parent;
        if (!IndexFileManager::ReadNode(file, path[i - 1], parent))
            return false;
        int count = SearchNavigation::CountEntries(parent);
        int child = 0;
        while (child < count && parent.data[2 + 2 * child] != path[i])
            ++child;
        if (child == count)
            return false;

        parent.data[1 + 2 * child] = maximum;
        if (!IndexFileManager::WriteNode(file, path[i - 1], parent))
            return false;
        // Only the last child can change its parent's own maximum.
        if (child != count - 1)
            break;
    }
    return true;
}

int InsertNewRecordAtIndex(string filename, int Key, int ByteOffset)
{
    if (Key == -1 || ByteOffset < 0)
    {
        cout << "Key -1 is reserved. Byte offsets must be nonnegative.\n";
        return -1;
    }
    fstream file(filename, ios::in | ios::out | ios::binary);
    Node leaf;
    if (!IndexFileManager::ReadNode(file, 1, leaf))
        return -1;

    if (leaf.data[0] == -1)
    {
        Node header;
        if (!IndexFileManager::ReadNode(file, 0, header) || header.data[1] != 1 ||
            IndexFileManager::AllocateNode(file) != 1)
            return -1;
        leaf.data[0] = 0;
        InsertEntrySorted(leaf, 0, Key, ByteOffset);
        return IndexFileManager::WriteNode(file, 1, leaf) ? 1 : -1;
    }

    vector<int> path;
    int index = SearchNavigation::FindLeaf(file, Key, path);
    if (index == -1 || !IndexFileManager::ReadNode(file, index, leaf))
        return -1;

    int count = SearchNavigation::CountEntries(leaf);
    for (int i = 0; i < count; ++i)
    {
        if (leaf.data[1 + 2 * i] == Key)
        {
            cout << "Duplicate key. Existing offset preserved.\n";
            return -1;
        }
    }
    if (count == MAX_KEYS)
    {
        // Member 4: try redistribution before splitting.
        if (path.size() > 1)
        {
            Node parent;
            if (!IndexFileManager::ReadNode(file, path[path.size() - 2], parent))
                return -1;
            int target = Redistribute(file, leaf, parent, path, Key, ByteOffset);
            if (target == -1)
                return -1;
            if (target != NO_SIBLING_SPACE)
            {
                // The parent's maximum may have changed: update the ancestors.
                path.pop_back();
                int last = SearchNavigation::CountEntries(parent) - 1;
                if (!UpdateParentKeys(file, path, parent.data[1 + 2 * last]))
                    return -1;
                return target;
            }
        }
        if (hasEnoughFreeNodes(file, path))
        {
            return SplitNode(file, path, Key, ByteOffset);
        }
        else
        {
            return -1;
        }
    }
    InsertEntrySorted(leaf, count, Key, ByteOffset);
    if (!IndexFileManager::WriteNode(file, index, leaf))
        return -1;
    if (leaf.data[1 + 2 * count] == Key && !UpdateParentKeys(file, path, Key))
        return -1;
    return index;
}