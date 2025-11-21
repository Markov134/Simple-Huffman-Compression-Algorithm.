//
// Created by Steph on 11/20/2025.
//

#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H
#include <vector>
#include <algorithm>
#include "huffmanAlgorithm.h"

template <typename Entry, typename Compare>
class MinHeapPriorityQueue {
protected:
    std::vector<Entry> data;
    Compare cmp;

    int parent(int j) { return (j - 1) / 2; }
    int left(int j) { return (j * 2) + 1; }
    int right(int j) { return (j * 2) + 2; }
    bool hasLeftChild(int j) { return left(j) < data.size(); }
    bool hasRightChild(int j) { return right(j) < data.size(); }

    void upHeap(int j) {
        while (j > 0) {
            int p{parent(j)};

            if (cmp(data[j], data[p])) {
                std::swap(data[p], data[j]);
                j = p;
            } else {
                break;
            }
        }
    }

    void downheap(int j) {
        while (hasLeftChild(j)) {
            int small_child{left(j)};
            if (hasRightChild(j)) {
                if (cmp(data[right(j)], data[left(j)]))
                    small_child = right(j);
            }

            if (cmp(data[small_child], data[j])) {
                std::swap(data[j], data[small_child]);
                j = small_child;
            } else {
                break;
            }
        }
    }

public:
    MinHeapPriorityQueue() {}

    int size() const { return data.size(); }
    bool empty() const { return data.empty(); }
    const Entry& top() const { return data[0]; }
     Entry& top() { return data[0]; }

    void insert(const Entry& e) {
        data.push_back(e);
        upHeap(data.size() - 1);
    }

    void pop() {
        std::swap(data[0], data[data.size() - 1]);
        data.pop_back();
        downheap(0);
    }
};


#endif //PRIORITY_QUEUE_H
