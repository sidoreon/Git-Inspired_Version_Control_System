#include "VersionHashMap.hpp"
#include "File.hpp"
#include <iostream>

versionnode::versionnode(int k, version* v){
    this->key = k;
    this->value = v;
    this->next = nullptr;
}

versionhashmap::versionhashmap(int size){
    capacity = size;
    table.resize(capacity, nullptr);
}

versionhashmap::~versionhashmap(){
    for (int i = 0; i < capacity; ++i){
        versionnode* cur = table[i];
        while (cur != nullptr){
            versionnode* prev = cur;
            cur = cur->next;
            delete prev;
        }
    }
}

int versionhashmap::hashfn(int key){
    return key % capacity;
}

void versionhashmap::insert(int key, version* value){
    int index = hashfn(key);
    versionnode* newnode = new versionnode(key, value);
    newnode->next = table[index];
    table[index] = newnode;
}

version* versionhashmap::get(int key){
    int index = hashfn(key);
    versionnode* cur = table[index];
    while (cur != nullptr){
        if (cur->key == key){
            return cur->value;
        }
        cur = cur->next;
    }
    return nullptr;
}