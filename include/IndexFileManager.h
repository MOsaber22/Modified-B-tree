#pragma once

#include "Node.h"
#include <fstream>
#include <string>

class IndexFileManager
{
public:
    static bool CreateFile(const std::string& filename, int numberOfRecords);

    static bool ReadNode(std::fstream& file, int index, Node& node);

    static bool WriteNode(std::fstream& file, int index, const Node& node);

    static int AllocateNode(std::fstream& file);

    static bool DisplayIndexFileContent(std::fstream& file);

private:
    static int GetNodeCount(std::fstream& file);
};

void CreateIndexFileFile(std::string filename, int numberOfRecords);
void DisplayIndexFileContent(std::string filename);
