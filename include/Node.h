#pragma once

const int NODE_SIZE = 11;
const int MAX_KEYS = 5;

struct Node
{
    int data[NODE_SIZE];
};

static_assert(sizeof(int) == 4, "This program expects 4-byte integers.");
static_assert(sizeof(Node) == 44, "Each node must occupy exactly 44 bytes.");
