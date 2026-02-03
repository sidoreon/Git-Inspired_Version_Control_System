#include "Version.hpp"
#include <iostream>

version::version(int id, string c, version* p){
    versionid = id;
    content = c;
    parent = p;
    createdtimestamp = time(0); 
}