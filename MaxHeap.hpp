#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

template <typename T>
class maxheap{
private:
    vector<T> heap;
    int parent(int i){
        return (i - 1) / 2; 
    }
    int leftchild(int i){
        return 2 * i + 1;
    }
    int rightchild(int i){
        return 2 * i + 2;
    }
    void heapifyup(int idx){
        while (idx > 0 && heap[parent(idx)] < heap[idx]){
            swap(heap[parent(idx)], heap[idx]);
            idx = parent(idx);
        }
    }
    void heapifydown(int idx){
        int maxi = idx;
        int left = leftchild(idx);
        int right = rightchild(idx);

        if (left < (int)heap.size() && heap[maxi] < heap[left]){
            maxi = left;
        }
        if (right < (int)heap.size() && heap[maxi] < heap[right]){
            maxi = right;
        }
        if (maxi != idx){
            swap(heap[idx], heap[maxi]);
            heapifydown(maxi);
        }
    }
public:
    maxheap(){}

    ~maxheap(){}

    void insert(T key){
        heap.push_back(key);
        heapifyup(heap.size() - 1);
    }

    void deleteroot(){
        if (heap.size() == 0){
            cout << "Heap is empty." << endl;
            return;
        }
        heap[0] = heap.back();
        heap.pop_back();
        heapifydown(0);
    }

    bool getmax(T& ans){
        if (heap.size() == 0){
            cout << "Heap is empty." << endl;
            return false;
        }
        ans = heap[0];
        return true;
    }

    bool isempty(){
        return heap.size() == 0;
    }

    int size(){
        return heap.size();
    }
};