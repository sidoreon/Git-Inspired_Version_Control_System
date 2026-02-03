#!/bin/bash

COMPILER="${CXX:-g++}"

FLAGS="-std=c++11 -Wall -Wextra"

$COMPILER $FLAGS main.cpp FileSystem.cpp File.cpp FileHashMap.cpp VersionHashMap.cpp Version.cpp -o filesys

if [ $? -eq 0 ]; then
    echo "Compilation completed successfully."
    ./filesys
else
    echo "Compilation failed."
fi