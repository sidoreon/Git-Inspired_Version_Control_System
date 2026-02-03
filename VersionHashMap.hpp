#pragma once

#include "Version.hpp"
#include <vector>
#include <string>
#include <ctime>

using namespace std;

class versionnode{
public:
    int key;
    version* value;
    versionnode* next;

    versionnode(int k, version* v);
};

class versionhashmap{
private:
    int capacity;
    vector<versionnode*> table;

    int hashfn(int key);
public:
    versionhashmap(int size = 10000);
    ~versionhashmap();
    void insert(int key, version* value);
    version* get(int key);
};