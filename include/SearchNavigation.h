#pragma once

#include "Node.h"
#include <fstream>
#include <string>
#include <vector>

class SearchNavigation
{
public:

    static int CountEntries(const Node& node);

    static int ChooseChildPosition(const Node& node, int key);

    static int FindLeaf(std::fstream& file, int key, std::vector<int>& path);

    static int SearchARecord(std::string filename, int RecordID);
};

int SearchARecord(std::string filename, int RecordID);
