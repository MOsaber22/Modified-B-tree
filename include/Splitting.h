#pragma once

#include <vector>
#include <fstream>

bool hasEnoughFreeNodes(std::fstream &file, const std::vector<int> &path);
int SplitNode(std::fstream& file,const std::vector<int> &path,int key, int byetOffset);