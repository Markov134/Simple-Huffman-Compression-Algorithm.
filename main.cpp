#include <iostream>
#include <string>
#include <unordered_map>

#include "src/factorial.hpp"
#include "src/huffmanAlgorithm.h"
#include "src/Priority_Queue.h"


int main() {
    MinHeapPriorityQueue<Node*, Compare> pq;
    std::string s = "Hello World";
    std::vector<int> freq = {5, 9, 12, 13, 16, 45, 3, 4};
    std::unordered_map<char, std::string> map = Compress(s, freq, pq);
    std::string encrypted_scary_message;
    for (char c : s) {
        encrypted_scary_message += map[c];
    }

    std::cout << "Here is a encrypted message: \n" << encrypted_scary_message << std::endl;

    std::cout << "\nThe Encrypted Message Says: \n" << decode_file(encrypted_scary_message, pq.top());
}
