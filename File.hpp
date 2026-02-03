#pragma once

#include "Version.hpp"
#include "VersionHashMap.hpp"
#include <vector>
#include <string>
#include <ctime>

using namespace std;

class file{
private:
    version* root;
    version* activeversion;

    void deletetree(version* node);

public:
    versionhashmap versionmap;
    int versioncount;
    time_t modifiedtimestamp;
    int finaleditctr = 0;

    file(string message);
    ~file();

    string readversion();
    void insertcontent(string addcontent);
    void updatecontent(string newcontent);
    void snapshot(string message);
    void rollback(int versionid = -1);
    void history();
};