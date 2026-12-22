#include "Redistribution.h"
#include "IndexFileManager.h"
#include "SearchNavigation.h"
#include <algorithm>
#include <utility>

using namespace std;

// One entry = (key, byte offset or child index).
typedef vector<pair<int, int>> Entries;

static Entries GetEntries(const Node& node)
{
    Entries entries;
    int count = SearchNavigation::CountEntries(node);
    for (int i = 0; i < count; ++i)
        entries.push_back({node.data[1 + 2 * i], node.data[2 + 2 * i]});
    return entries;
}

// Rebuild a node from sorted entries. Unused cells become -1.
static Node BuildNode(int type, const Entries& entries)
{
    Node node;
    fill(node.data, node.data + NODE_SIZE, -1);
    node.data[0] = type;
    for (size_t i = 0; i < entries.size(); ++i)
    {
        node.data[1 + 2 * i] = entries[i].first;
        node.data[2 + 2 * i] = entries[i].second;
    }
    return node;
}

int Redistribute(fstream& file, const Node& node, Node& parent,
                 const vector<int>& path, int key, int value)
{
    // The root has no siblings.
    if (path.size() < 2)
        return NO_SIBLING_SPACE;

    int nodeIndex = path.back();
    int parentIndex = path[path.size() - 2];

    // Find the position of the full node inside its parent.
    Entries parentEntries = GetEntries(parent);
    int childCount = static_cast<int>(parentEntries.size());
    int position = 0;
    while (position < childCount && parentEntries[position].second != nodeIndex)
        ++position;
    if (position == childCount)
        return -1;

    // Look for a sibling with a free entry: left first, then right.
    int side = 0; // -1 = left, +1 = right
    int siblingIndex = -1;
    Node sibling;
    for (int direction : {-1, 1})
    {
        int neighbour = position + direction;
        if (neighbour < 0 || neighbour >= childCount)
            continue;

        Node candidate;
        int candidateIndex = parentEntries[neighbour].second;
        if (!IndexFileManager::ReadNode(file, candidateIndex, candidate) ||
            candidate.data[0] != node.data[0])
            return -1;

        if (SearchNavigation::CountEntries(candidate) < MAX_KEYS)
        {
            side = direction;
            siblingIndex = candidateIndex;
            sibling = candidate;
            break;
        }
    }
    if (side == 0)
        return NO_SIBLING_SPACE;

    // Add the new entry to the full node's entries (6 entries, sorted).
    Entries current = GetEntries(node);
    pair<int, int> newEntry(key, value);
    current.insert(lower_bound(current.begin(), current.end(), newEntry), newEntry);

    // Move only ONE entry, as in the assignment's "Insert 6" example.
    Entries other = GetEntries(sibling);
    pair<int, int> moved;
    if (side == -1)
    {
        moved = current.front();          // smallest goes left
        current.erase(current.begin());
        other.push_back(moved);
    }
    else
    {
        moved = current.back();           // largest goes right
        current.pop_back();
        other.insert(other.begin(), moved);
    }

    // Each parent key is the largest key of its child.
    parentEntries[position].first = current.back().first;
    parentEntries[position + side].first = other.back().first;
    parent = BuildNode(parent.data[0], parentEntries);

    if (!IndexFileManager::WriteNode(file, siblingIndex,
                                     BuildNode(sibling.data[0], other)) ||
        !IndexFileManager::WriteNode(file, nodeIndex,
                                     BuildNode(node.data[0], current)) ||
        !IndexFileManager::WriteNode(file, parentIndex, parent))
        return -1;

    return moved.first == key ? siblingIndex : nodeIndex;
}
