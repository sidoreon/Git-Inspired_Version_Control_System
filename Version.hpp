#pragma once

#include <vector>
#include <string>
#include <ctime>

using namespace std;

struct version{
    int versionid;
    string content;
    string message = "";
    time_t createdtimestamp;
    time_t snapshottimestamp = -1;
    version* parent;
    vector <version*> children;

    version(int id, string c, version* p);
};