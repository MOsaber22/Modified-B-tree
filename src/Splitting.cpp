#include <iostream>
#include "Splitting.h"
#include "Insertion.h"
#include "IndexFileManager.h"
#include "SearchNavigation.h"
using namespace std;

bool hasEnoughFreeNodes(fstream &file, const std::vector<int> &path)
{
    int cnt = 0;
    for (int i = path.size() - 1; i >= 0; i--)
    {
        Node n;
        IndexFileManager::ReadNode(file, path[i], n);
        if (n.data[10] != -1)
        {
            cnt++;
            if (i == 0)
                cnt++;
        }else{
            break;
        }
    }
    Node no;
    IndexFileManager::ReadNode(file,0,no);
    int firstemp = no.data[1];
    while(firstemp != -1 && cnt > 0){
        cnt--;
        IndexFileManager::ReadNode(file,firstemp,no);
        firstemp = no.data[1];
    }
    return cnt == 0;
}

vector<pair<int, int>> listEnteries(const Node &n, int key, int byteOffset, int &addIdx)
{
    vector<pair<int, int>> enteries(6);
    int i = 0;
    int vIdx = 0;
    while (i < 5 && n.data[i * 2 + 1] != -1)
    {
        if (key < n.data[1 + i * 2] && addIdx == -1)
        {
            addIdx = vIdx;
            enteries[vIdx] = {key, byteOffset};
            vIdx++;
        }
        enteries[vIdx] = {n.data[1 + 2 * i], n.data[2 + 2 * i]};
        i++;
        vIdx++;
    }
    if (addIdx == -1)
    {
        enteries[5] = {key, byteOffset};
        addIdx = 5;
    }
    return enteries;
}

Node EmptyNode()
{
    Node n;
    n.data[0] = -1;
    for (int i = 0; i < 5; i++)
    {
        n.data[1 + 2 * i] = -1;
        n.data[2 + 2 * i] = -1;
    }
    return n;
}

int SplitRoot(fstream &file, int key, int byetOffset)
{
    Node root;
    IndexFileManager::ReadNode(file, 1, root);
    int addIdx = -1;
    vector<pair<int, int>> enteries = listEnteries(root, key, byetOffset, addIdx);
    int leftIdx = IndexFileManager::AllocateNode(file);
    if (leftIdx == -1)
        return -1;
    Node leftNode = EmptyNode();
    leftNode.data[0] = root.data[0];
    leftNode.data[1] = enteries[0].first;
    leftNode.data[2] = enteries[0].second;
    leftNode.data[3] = enteries[1].first;
    leftNode.data[4] = enteries[1].second;
    leftNode.data[5] = enteries[2].first;
    leftNode.data[6] = enteries[2].second;
    int rightIdx = IndexFileManager::AllocateNode(file);
    if (rightIdx == -1)
        return -1;
    Node rightNode;
    IndexFileManager::ReadNode(file, rightIdx, rightNode);
    rightNode.data[0] = root.data[0];
    rightNode.data[1] = enteries[3].first;
    rightNode.data[2] = enteries[3].second;
    rightNode.data[3] = enteries[4].first;
    rightNode.data[4] = enteries[4].second;
    rightNode.data[5] = enteries[5].first;
    rightNode.data[6] = enteries[5].second;
    IndexFileManager::WriteNode(file, leftIdx, leftNode);
    IndexFileManager::WriteNode(file, rightIdx, rightNode);
    root = EmptyNode();
    root.data[0] = 1;
    root.data[1] = leftNode.data[5];
    root.data[2] = leftIdx;
    root.data[3] = rightNode.data[5];
    root.data[4] = rightIdx;
    IndexFileManager::WriteNode(file, 1, root);
    return (addIdx < 3) ? leftIdx : rightIdx;
}

int SplitNode(fstream &file, const std::vector<int> &path, int key, int byetOffset)
{
    if (path.size() < 2)
    {
        return SplitRoot(file, key, byetOffset);
    }
    Node n;
    IndexFileManager::ReadNode(file, path.back(), n);
    int addIdx = -1;
    vector<pair<int, int>> enteries = listEnteries(n, key, byetOffset, addIdx);
    int leftIdx = path.back();
    Node leftNode = EmptyNode();
    leftNode.data[0] = n.data[0];
    leftNode.data[1] = enteries[0].first;
    leftNode.data[2] = enteries[0].second;
    leftNode.data[3] = enteries[1].first;
    leftNode.data[4] = enteries[1].second;
    leftNode.data[5] = enteries[2].first;
    leftNode.data[6] = enteries[2].second;
    int rightIdx = IndexFileManager::AllocateNode(file);
    if (rightIdx == -1)
        return -1;
    Node rightNode;
    IndexFileManager::ReadNode(file, rightIdx, rightNode);
    rightNode.data[0] = n.data[0];
    rightNode.data[1] = enteries[3].first;
    rightNode.data[2] = enteries[3].second;
    rightNode.data[3] = enteries[4].first;
    rightNode.data[4] = enteries[4].second;
    rightNode.data[5] = enteries[5].first;
    rightNode.data[6] = enteries[5].second;
    IndexFileManager::WriteNode(file, leftIdx, leftNode);
    IndexFileManager::WriteNode(file, rightIdx, rightNode);
    int parentIdx = path[path.size() - 2];
    Node parentNode;
    IndexFileManager::ReadNode(file, parentIdx, parentNode);
    for (int i = 0; i < 5 && parentNode.data[1 + i * 2] != -1; i++)
    {
        if (parentNode.data[2 + i * 2] == path.back())
        {
            parentNode.data[1 + i * 2] = enteries[2].first;
            pair<int, int> nextEntry;
            nextEntry.first = enteries[5].first;
            nextEntry.second = rightIdx;
            i++;
            while (i < 5 && nextEntry.first != -1)
            {
                pair<int, int> currEntry;
                currEntry.first = parentNode.data[1 + i * 2];
                currEntry.second = parentNode.data[2 + i * 2];
                parentNode.data[1 + i * 2] = nextEntry.first;
                parentNode.data[2 + i * 2] = nextEntry.second;
                nextEntry.first = currEntry.first;
                nextEntry.second = currEntry.second;
                i++;
            }
            IndexFileManager::WriteNode(file, parentIdx, parentNode);
            if (nextEntry.first != -1)
            {
                SplitNode(file, vector<int>(path.begin(), path.end() - 1), nextEntry.first, nextEntry.second);
            }
            else
            {
                int last = SearchNavigation::CountEntries(parentNode) - 1;
                if (!UpdateParentKeys(file, vector<int>(path.begin(), path.end() - 1), parentNode.data[1 + 2 * last]))
                    return -1;
            }
        }
    }
    return (addIdx < 3) ? leftIdx : rightIdx;
}