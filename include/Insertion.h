#pragma once
#include <string>
#include <vector>
#include <fstream>
bool UpdateParentKeys(std::fstream& file, const std::vector<int>& path, int maximum);
int InsertNewRecordAtIndex(std::string filename, int Key, int ByteOffset);

