# COL106 Long Assignment 1 : Time-Travelling File System
Submitted by Sidharth Valsan [2024MT10433] on 11 September 2025.

## Introduction

This project is a simplified, in-memory version control system inspired by Git. It allows you to manage files, track their history, and even "time-travel" to previous versions. All the core data structures needed to make this program, namely Trees, HashMaps, and Heaps, have been implemented from scratch using only vectors, pointers and strings.

---

## System Architecture

The file system can manage a collection of files, each with its own version history represented as a tree. The following data structures have been implemented manually to achieve this:

* **Tree**: The version history of each file is represented as a tree, where each node is a unique version. This allows for branching and a clear, hierarchical view of a file's evolution. This is implemented using a custom tree structure where each version node points to its children and parent.
* **HashMap**: To ensure fast access to any version of a file, a HashMap is used to store and retrieve versions by their ID in O(1) average time. We have two HashMaps used in this program, one for Versions based on versionid and one for Files based on filename. Collision handling has been implemented using separate chaining with linked lists.
* **Heaps**: To efficiently track system-wide metrics, the project uses MaxHeaps. This allows for quick retrieval of information like the most recently modified files or the files with the most versions. 

All of these have been created from scratch without using any STL data structures other than `vector` and `string`, as mentioned in the instructions.

---

## Instructions to Run

To get started, you'll need to compile the project using the provided `build.sh` script.
```bash
bash build.sh
```
This will generate an executable named `filesys`, which will run automatically if the compilation is successful.

## Command Reference

The program provides a command-line interface for interacting with the file system. 
The available commands and their usage are as follows:

### Core File Operations

* **CREATE `<filename>`**
    * Creates a file with a root version (ID 0), empty content, and an initial snapshot message.
    * The root is snapshotted by default.
    * **Success Message**: "File `<filename>` created successfully."
    * **Error Messages**: 
        * "File already exists."
        * "Invalid input."

* **READ `<filename>`**
    * Displays the content of the file’s currently active version.
    * **Error Messages**: 
        * "File not found."
        * "Invalid input."

* **INSERT `<filename>` `<content>`**
    * Appends content to the file.
    * This creates a new version if the active version is already a snapshot; otherwise, it modifies the active version in place.
    * **Success Messages**:
        * "Content inserted in new version `<versionId>` successfully." [If current version is snapshotted]
        * "Content inserted in current version `<versionId>` successfully." [If current version is not snapshotted]
    * **Error Messages**:
        * "File not found."
        * "No active version."
        * "Invalid input."

* **UPDATE `<filename>` `<content>`**
    * Replaces the file’s content.
    * This creates a new version if the active version is already a snapshot; otherwise, it modifies the active version in place.
    * **Success Messages**:
        * "Content updated in new version `<versionId>` successfully." [If current version is snapshotted]
        * "Content updated in current version `<versionId>` successfully." [If current version is not snapshotted]
    * **Error Messages**:
        * "File not found."
        * "No active version."
        * "Invalid input."

* **SNAPSHOT `<filename>` `<message>`**
    * Marks the active version as a snapshot, making its content immutable.
    * It stores the provided message and the current time.
    * **Success Message**: "Snapshot created for version `<versionId>` successfully."
    * **Error Messages**:
        * "Current version is already snapshotted."
        * "File not found."
        * "No active version."
        * "Invalid input."

* **ROLLBACK `<filename>` `[versionID]`**
    * Sets the active version pointer to the specified versionID.
    * If no ID is provided, it rolls back to the parent of the current active version.
    * **Success Messages**:
        * "Rolled back to parent version `<versionId>` successfully." [If no `versionID` is provided]
        * "Rolled back to version `<versionId>` successfully." [If `versionID` is provided]
    * **Error Messages**:
        * "File not found."
        * "No active version."
        * "No parent version to rollback to."
        * "Invalid version ID."
        * "Version not found."
        * "Invalid input."

* **HISTORY `<filename>`**
    * Lists all snapshotted versions of the file chronologically, which lie on the path from active node to the root in the file tree, showing their ID, timestamp, and message.
    * **Error Messages**:
        * "File not found."
        * "No snapshotted versions available."
        * "Invalid input."

### System-Wide Analytics

* **RECENT_FILES `[num]`**
    * Lists files in descending order of their last modification time restricted UPTO the first `num` entries.
    * **Error Messages**: 
        *  "No recent files."
        *  "Invalid input."

* **BIGGEST_TREES `[num]`**
    * Lists files in descending order of their total version count restricted UPTO the first `num` entries.
    * **Error Messages**: 
        *  "No files in the system."
        *  "Invalid input."

### Program Control

* **EXIT**
    * Exits the program.
    * **Message**: "Shutting down."
  
---
  
## Key Semantics and Assumptions

* **Immutability**: Only snapshotted versions are immutable. Non-snapshotted versions can be edited in place.
* **Versioning**: Version IDs are unique per file and assigned sequentially, starting from 0.
* **Error Handling**: The program provides specific error messages for various scenarios, such as when a file is not found, a version ID is invalid, or there is no active version to perform an operation on.
* **Input Parsing**: The `main.cpp` file uses a `stringstream` to parse user commands and their arguments. This ensures that commands are processed correctly, even if they contain spaces or special characters.
* **Complete Accessibility**: An assumption has been made that the user can access all files in the system at any time. There are no permissions or user roles implemented. Additionally, it has been assumed that rollbacking to a version does not delete any versions, it just changes the active version pointer.
* **Fixed HashMap Size**: Both FileHashMap and VersionHashMap are initialized with a size of 10000. This assumes the total number of files and versions per file will not drastically exceed this number, which would otherwise lead to increased hash collisions and degraded O(1) average lookup time.
* **Tiebreakers**: In the event of ties in modification times to the second, files are ordered by the actual time of modification. For ties in version counts, files are ordered lexicographically by filename.

---

## File Structure

The project is organized into the following files:

* `MaxHeap.hpp`: A generic MaxHeap implementation for tracking file metrics. This has been done with the help of a template class and a comparator struct.
* `Version.hpp` and `Version.cpp`: Defines the `Version` class, which represents a single version of a file.
* `VersionHashMap.hpp` and `VersionHashMap.cpp`: A HashMap for storing and retrieving file versions.
* `File.hpp` and `File.cpp`: Defines the `File` class, which represents a single file and its versions.
* `FileHashMap.hpp` and `FileHashMap.cpp`: A HashMap for managing the files in the file system.
* `FileSystem.hpp` and `FileSystem.cpp`: Implements the `FileSystem` class, which manages all the files in the system.
* `main.cpp`: The interface for user interaction, handling command parsing and execution.
* `build.sh`: A shell script to compile the project.

