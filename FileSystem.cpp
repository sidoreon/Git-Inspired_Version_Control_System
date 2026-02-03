#include "FileSystem.hpp"
#include <iostream>
#include <algorithm> 

filemodtime::filemodtime(time_t time, string name, int val){
    lasttime = time;
    filename = name;
    id = val;
}

bool filemodtime::operator<(filemodtime& other){
    if (lasttime == other.lasttime){
        return id < other.id; 
    }
    return lasttime < other.lasttime;
}

filevercnt::filevercnt(int count, string name){
    vrncount = count;
    filename = name;
}

bool filevercnt::operator<(filevercnt& other){
    if (vrncount == other.vrncount){
        return filename > other.filename;
    }
    return vrncount < other.vrncount;
}

filesystem::filesystem(){
    filemap = filehashmap();
}

filesystem::~filesystem(){}

void filesystem::createfile(string filename){
    if (filemap.get(filename) != nullptr){
        cout << "File already exists." << endl;
        return;
    }
    file* newfile = new file("root");
    filemap.insert(filename, newfile);
    editctr++;
    filemodtime newtime (newfile->modifiedtimestamp, filename, editctr);
    newfile->finaleditctr = editctr;
    recent.insert(newtime);
    filevercnt newver (newfile->versioncount, filename);
    vercount.insert(newver);
    cout << "File " << filename << " created successfully." << endl;
}

void filesystem::readfile(string filename){
    file* file = filemap.get(filename);
    if (file == nullptr){
        cout << "File not found." << endl;
        return;
    }
    cout << file->readversion() << endl;
}

void filesystem::insert(string filename, string content){
    file* file = filemap.get(filename);
    if (file == nullptr){
        cout << "File not found." << endl;
        return;
    }
    int oldcnt = file->versioncount;
    file->insertcontent(content);
    editctr++;
    filemodtime newtime (file->modifiedtimestamp, filename, editctr);
    file->finaleditctr = editctr;
    recent.insert(newtime);
    int newcnt = file->versioncount;
    if (newcnt > oldcnt){
        filevercnt newver (newcnt, filename);
        vercount.insert(newver);
    }
}

void filesystem::update(string filename, string content){
    file* file = filemap.get(filename);
    if (file == nullptr){
        cout << "File not found." << endl;
        return;
    }
    int oldcnt = file->versioncount;
    file->updatecontent(content);
    editctr++;
    filemodtime newtime (file->modifiedtimestamp, filename, editctr);
    file->finaleditctr = editctr;
    recent.insert(newtime);
    int newcnt = file->versioncount;
    if (newcnt > oldcnt){
        filevercnt newver (newcnt, filename);
        vercount.insert(newver);
    }
}

void filesystem::snapshot(string filename, string message){
    file* file = filemap.get(filename);
    if (file == nullptr){
        cout << "File not found." << endl;
        return;
    }
    file->snapshot(message);
}

void filesystem::rollback(string filename, int versionid){
    file* file = filemap.get(filename);
    if (file == nullptr){
        cout << "File not found." << endl;
        return;
    }
    file->rollback(versionid);
}

void filesystem::history(string filename){
    file* file = filemap.get(filename);
    if (file == nullptr){
        cout << "File not found." << endl;
        return;
    }
    file->history();
}

void filesystem::recentfiles(int num){
    if (recent.isempty()){
        cout << "No recent files." << endl;
        return;
    }
    maxheap<filemodtime> temp = recent;
    int count = min(num, (int)temp.size());
    int prntcnt = 0;
    while(prntcnt < count && !temp.isempty()){
        filemodtime top (0, "", 0);
        if (temp.getmax(top)){
            file* file = filemap.get(top.filename);
            if (file != nullptr && file->modifiedtimestamp == top.lasttime && file->finaleditctr == top.id){
                struct tm* rtime = localtime(&top.lasttime);
                char buffer[80];
                strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", rtime);
                cout << top.filename << " [Last Modified Timestamp: " << (string)buffer << "]" << endl;
                prntcnt++;
            }
            temp.deleteroot();
        }
    }
}

void filesystem::biggesttrees(int num){
    if (vercount.isempty()){
        cout << "No files in the system." << endl;
        return;
    }
    maxheap<filevercnt> temp = vercount;
    int count = min(num, (int)temp.size());
    int prntcnt = 0;
    while(prntcnt < count && !temp.isempty()){
        filevercnt top (0, "");
        if (temp.getmax(top)){
            file* file = filemap.get(top.filename);
            if (file != nullptr && file->versioncount == top.vrncount){
                cout << top.filename << " [Total Version Count: " << top.vrncount << "]" << endl;
                prntcnt++;
            }
            temp.deleteroot();
        }
    }
}