#include "FileHashMap.hpp"
#include "File.hpp"
#include <iostream>

filenode::filenode(string k, file* v){
    this->key = k;
    this->value = v;
    this->next = nullptr;
}

int filehashmap::hashstr(string key){
    int hashCode = 0;
    int P = 53;
    for (char c : key){
        hashCode = (hashCode * P + c) % capacity;
    }
    return hashCode;
}

filehashmap::filehashmap(int size){
    capacity = size;
    table.resize(capacity, nullptr);
}

filehashmap::~filehashmap(){
    for (int i = 0; i < capacity; ++i){
        filenode* cur = table[i];
        while (cur != nullptr){
            filenode* prev = cur;
            cur = cur->next;
            delete prev->value;
            delete prev;
        }
    }
}

void filehashmap::insert(string key, file* value){
    int index = hashstr(key);
    filenode* newnode = new filenode(key, value);
    newnode->next = table[index];
    table[index] = newnode;
}

file* filehashmap::get(string key){
    int index = hashstr(key);
    filenode* cur = table[index];
    while (cur != nullptr){
        if (cur->key == key){
            return cur->value;
        }
        cur = cur->next;
    }
    return nullptr;
}
