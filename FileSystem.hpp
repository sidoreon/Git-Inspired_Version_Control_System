#pragma once

#include "FileHashMap.hpp"
#include "MaxHeap.hpp"
#include "File.hpp"

using namespace std;

struct filemodtime{
    time_t lasttime;
    string filename;
    int id;
    
    filemodtime(time_t time, string name, int val);
    bool operator<(filemodtime& other);
};

struct filevercnt{
    int vrncount;
    string filename;
    int id;

    filevercnt(int time, string name);
    bool operator<(filevercnt& other);
};


class filesystem{
private:
    filehashmap filemap;
    maxheap<filemodtime> recent;
    maxheap<filevercnt> vercount;
    int editctr = 0;

public:
    filesystem();
    ~filesystem();

    void createfile(string filename);
    void readfile(string filename);
    void insert(string filename, string content);
    void update(string filename, string content);
    void snapshot(string filename, string message);
    void rollback(string filename, int versionid = -1);
    void history(string filename);
    void recentfiles(int num);
    void biggesttrees(int num);
};