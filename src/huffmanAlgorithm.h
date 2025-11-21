//
// Created by Steph on 11/18/2025.
//

#ifndef HUFFMANALGORITHM_H
#define HUFFMANALGORITHM_H
#include <vector>
#include <string>
#include <unordered_map>
#include "Priority_Queue.h"

class Node {
public:
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}

    Node(int f) : ch('\0'), freq(f), left(nullptr), right(nullptr) {}
};

class Compare {
public:
    bool operator() (Node* a, Node* b) {
        return a->freq < b->freq;
    }
};

void preOrder(Node* root, std::unordered_map<char, int>& map, std::string curr);

std::unordered_map<char, std::string> Compress(std::string s,std::vector<int> freq, MinHeapPriorityQueue<Node*, Compare>& pq);

std::string decode_file(std::string s, Node* root);



#endif //COMPRESSION_H
