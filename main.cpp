#include <iostream>
#include <string>
#include <sstream>
#include "FileSystem.hpp"

using namespace std;

int main(){
    filesystem fs;
    string line;
    cout << "Enter a cmd (or EXIT to quit)." << endl;

    while (true){
        getline(cin, line);
        stringstream ss(line);
        string cmd;
        ss >> cmd;

        if (cmd == "CREATE"){
            string filename;
            ss >> filename;
            if (filename.empty()){
                cout << "Invalid Input" << endl;
            }
            else{
                fs.createfile(filename);
            }

        } 
        else if (cmd == "READ"){
            string filename;
            ss >> filename;
            if (filename.empty()){
                cout << "Invalid Input" << endl;
            }
            else{
                fs.readfile(filename);
            }
        }
        else if (cmd == "INSERT"){
            string filename, content;
            ss >> filename;
            getline(ss, content);
            if (!content.empty() && content[0] == ' '){
                content.erase(0, 1); 
                fs.insert(filename, content);
            }
            else{
                cout << "Invalid Input" << endl;
            }
        }
        else if (cmd == "UPDATE"){
            string filename, content;
            ss >> filename;
            getline(ss, content);
            if (!content.empty() && content[0] == ' '){
                content.erase(0, 1); 
                fs.update(filename, content);
            }
            else{
                cout << "Invalid Input" << endl;
            }
        }
        else if (cmd == "SNAPSHOT"){
            string filename, message;
            ss >> filename;
            getline(ss, message);
            if (!message.empty() && message[0] == ' '){
                message.erase(0, 1); 
                fs.snapshot(filename, message);
            }
            else{
                cout << "Invalid Input" << endl;
            }
        }
        else if (cmd == "HISTORY"){
            string filename;
            ss >> filename;
            if (filename.empty()){
                cout << "Invalid Input" << endl;
            }
            else{
                fs.history(filename);
            }
        }
        else if (cmd == "ROLLBACK"){
            string filename;
            int versionid;
            ss >> filename;
            if (filename.empty()){
                cout << "Invalid Input" << endl;
            }
            else{
                if (ss >> versionid){
                    fs.rollback(filename, versionid);
                } else{
                    fs.rollback(filename, -1);
                }
            }
        }
        else if (cmd == "RECENT_FILES"){
            int num;
            if (ss >> num){
                fs.recentfiles(num);
            }
            else{
                cout << "Invalid Input" << endl;
            }
        }
        else if (cmd == "BIGGEST_TREES"){
            int num;
            if (ss >> num){
                fs.biggesttrees(num);
            }
            else{
                cout << "Invalid Input" << endl;
            }
        }
        else if (cmd == "EXIT"){
            cout << "Shutting down." << endl;
            break;
        }
        else if (!cmd.empty()){
            cout << "Unknown command."<< endl;
        }
    }

    return 0;
}