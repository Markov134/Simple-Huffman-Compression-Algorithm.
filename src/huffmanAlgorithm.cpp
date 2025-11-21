//
// Created by Steph on 11/18/2025.
//

#include "huffmanAlgorithm.h"
#include <iostream>
#include <unordered_map>

void preOrder(Node* root, std::unordered_map<char, std::string>& map, std::string curr) {
    if (root == nullptr) return;

    // Leaf node represents a character.
    if (root->left == nullptr && root->right==nullptr) {
        map[root->ch] = curr;
        return;
    }

    preOrder(root->left, map, curr + '0');
    preOrder(root->right, map, curr + '1');
}

std::unordered_map<char, std::string> Compress(std::string s, std::vector<int> freq, MinHeapPriorityQueue<Node*, Compare>& pq) {

    std::unordered_map<char, std::string> map;

    int n = s.size();
    // Min heap for node class.
    for (int i = 0; i < n; i++) {
        Node* tmp = new Node(s[i], freq[i]);
        pq.insert(tmp);
    }

    // Construct huffman tree.
    while (pq.size() >= 2) {

        // Left node
        Node* l = pq.top();
        pq.pop();

        // Right node
        Node* r = pq.top();
        pq.pop();

        Node* newNode = new Node(l->freq + r->freq);
        newNode->left = l;
        newNode->right = r;

        pq.insert(newNode);
    }

    Node* root = pq.top();
    preOrder(root, map, "");
    return map;
}

std::string decode_file(std::string s, Node* root)
{
    std::string ans;
    Node* curr = root;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '0')
            curr = curr->left;
        else
            curr = curr->right;

        // reached leaf node
        if (curr->left == nullptr && curr->right == nullptr) {
            ans += curr->ch;
            curr = root;
        }
    }

    return ans;
}