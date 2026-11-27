#ifndef STATUS_H
#define STATUS_H

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <functional>

using namespace std;
namespace fs = std::filesystem;


// Represents a file and its hash
struct StatusEntry {

    string path;
    string hash;

};


class Status {

private:

    fs::path repoPath;

    // Files present in staging area
    vector<StatusEntry> stagedFiles;

    // Files present in latest commit
    vector<StatusEntry> committedFiles;

    // Function used to calculate file hash
    function<string(string)> hashFile;

    // Store untracked files
    vector<string> untrackedFiles;

    // Store modified files
    vector<string> modifiedFiles;

    // Store deleted files
    vector<string> deletedFiles;

    // Store staged files
    vector<string> stagedChanges;


public:

    // Constructor
    Status(
        string repositoryPath,
        vector<StatusEntry> staged,
        vector<StatusEntry> committed,
        function<string(string)> hashFunction
    );


    // Main status function
    void showStatus();


    // Find untracked files
    void findUntrackedFiles();


    // Find modified files
    void findModifiedFiles();


    // Find deleted files
    void findDeletedFiles();


    // Find staged files
    void findStagedFiles();


    // Display results
    void displayStatus();

};

#endif