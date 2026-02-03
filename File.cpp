#include "File.hpp"
#include <iostream>

file::file(string message){
    version* newversion = new version(0, "", nullptr);
    newversion->message = message;
    newversion->snapshottimestamp = time(0);
    modifiedtimestamp = time(0);
    root = newversion;
    activeversion = newversion;
    versionmap.insert(versioncount, newversion);
    versioncount++;
}

file::~file(){
    deletetree(root);
}

void file::deletetree(version* node){
    if (node == nullptr){
        return;
    }
    for (version* child : node->children){
        deletetree(child);
    }
    delete node;
}

string file::readversion(){
    if (activeversion == nullptr){
        return "No versions available.";
    }
    return activeversion->content;
}

void file::insertcontent(string addcontent){
    if (activeversion == nullptr){
        cout << "No active version." << endl;
        return;
    }
    if (activeversion->snapshottimestamp != -1){
        version* parentversion = activeversion;
        int newversionId = versioncount;
        string newcontent = parentversion->content + addcontent;

        version* newversion = new version(newversionId, newcontent, parentversion);
        parentversion->children.push_back(newversion);
        activeversion = newversion;
        cout << "Content inserted in new version "<< newversionId <<" successfully." << endl;
        versioncount++;
        versionmap.insert(newversionId, newversion);
    } else{
        activeversion->content += addcontent;
        cout << "Content inserted in current version "<< activeversion->versionid <<" successfully." << endl;
    }
    modifiedtimestamp = time(0);
}

void file::updatecontent(string newcontent){
    if (activeversion == nullptr){
        cout << "No active version." << endl;
        return;
    }

    if (activeversion->snapshottimestamp != -1){
        version* parentversion = activeversion;
        int newversionId = versioncount;

        version* newversion = new version(newversionId, newcontent, parentversion);
        parentversion->children.push_back(newversion);
        activeversion = newversion;
        cout << "Content updated in new version "<< newversionId <<" successfully." << endl;
        versioncount++;
        versionmap.insert(newversionId, newversion);

    } else{
        activeversion->content = newcontent;
        cout << "Content updated in current version "<< activeversion->versionid <<" successfully." << endl;
    }
    modifiedtimestamp = time(0);
}

void file::snapshot(string message){
    if (activeversion == nullptr){
        cout << "No active version." << endl;
        return;
    }
    if (activeversion->snapshottimestamp != -1){
        cout << "Current version is already snapshotted." << endl;
        return;
    }
    activeversion->message = message;
    activeversion->snapshottimestamp = time(0);
    cout << "Snapshot created for version "<< activeversion->versionid <<" successfully." << endl;
}

void file::rollback(int versionid){
    if (versionid == -1){
        if (activeversion != nullptr && activeversion->parent != nullptr){
            activeversion = activeversion->parent;
            cout << "Rolled back to parent version "<< activeversion->versionid <<" successfully." << endl;
        } else if (activeversion == nullptr){
            cout << "No active version." << endl;
        } else{
            cout << "No parent version to rollback to." << endl;
        }
        return;
    }

    if (versionid >= versioncount || versionid < 0){
        cout << "Invalid version ID." << endl;
        return;
    }
    version* backversion = versionmap.get(versionid);
    if (backversion == nullptr){
        cout << "Version not found." << endl;
        return;
    }
    activeversion = backversion;
    cout << "Rolled back to version "<< versionid <<" successfully." << endl;
}

void file::history(){
    version* curr = activeversion;
    bool first = true;
    while (curr != nullptr){
        if (curr->snapshottimestamp != -1){
            if (!first){
                cout << "------------------------" << endl;
            }
            first = false;
            cout << "version ID: " << curr->versionid << endl;
            struct tm* rtime = localtime(&curr->snapshottimestamp);
            char buffer[80];
            strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", rtime);
            cout << "Snapshotted Timestamp: " << (string)buffer << endl;
            cout << "Message: " << curr->message << endl;
        }
        curr = curr->parent;
    }
    if (first){
        cout << "No snapshotted versions available." << endl;
    }
}