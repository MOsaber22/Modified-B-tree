#pragma once

#include "Node.h"
#include <fstream>
#include <vector>

// Returned when both siblings are full or missing: the node must be split.
const int NO_SIBLING_SPACE = 0;

// Inserts (key, value) into a FULL node by moving one entry to a sibling.
// path   : node indices from the root down to the full node (path.back()).
// parent : the parent of that node; it is updated in memory and on disk.
// value  : byte offset for a leaf, child node index for a non-leaf node.
// Returns the index of the node that received the new key,
// NO_SIBLING_SPACE if redistribution is impossible (nothing is written),
// or -1 on a file or structure error.
// The caller updates the ancestors above the parent.
int Redistribute(std::fstream& file, const Node& node, Node& parent,
                 const std::vector<int>& path, int key, int value);
