#pragma once

#include <vector>
#include <string>

using namespace std;

class file; 

class filenode{
public:
    string key;
    file* value;
    filenode* next;

    filenode(string k, file* v);
};

class filehashmap{
private:
    int capacity;
    vector<filenode*> table;

    int hashstr(string key);
public:
    filehashmap(int size = 10000);
    ~filehashmap();
    void insert(string key, file* value);
    file* get(string key);
};