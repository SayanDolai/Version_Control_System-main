#ifndef REFS_H
#define REFS_H

#include <iostream>
#include <string>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

class Refs {

private:

    fs::path repoPath;
    fs::path headPath;
    fs::path refsPath;
    fs::path headsPath;

public:

    // Constructor
    Refs(string repositoryPath = ".groot");

    // Initialize HEAD and branch directories
    void init();

    // Get current branch name
    string getCurrentBranch();

    // Get latest commit hash
    string getHeadCommit();

    // Update current branch with new commit hash
    void updateHead(string commitHash);

    // Create a new branch
    void createBranch(string branchName);

    // Switch to another branch
    void switchBranch(string branchName);

    // Check whether a branch exists
    bool branchExists(string branchName);

    // Display all branches
    void listBranches();

};

#endif