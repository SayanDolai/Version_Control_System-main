#include "../include/refs.h"

#include <fstream>
#include <stdexcept>


// Constructor
Refs::Refs(string repositoryPath) {

    repoPath = repositoryPath;

    headPath = repoPath / "HEAD";

    refsPath = repoPath / "refs";

    headsPath = refsPath / "heads";

}


// Initialize repository references
void Refs::init() {

    // Create branch directory
    fs::create_directories(headsPath);

    // Create HEAD file
    if (!fs::exists(headPath)) {

        ofstream headFile(headPath);

        headFile << "ref: refs/heads/main";

        headFile.close();

    }

    // Create main branch reference
    fs::path mainBranch = headsPath / "main";

    if (!fs::exists(mainBranch)) {

        ofstream branchFile(mainBranch);

        branchFile.close();

    }

    cout << "Refs initialized successfully!" << endl;

}


// Get current branch name
string Refs::getCurrentBranch() {

    ifstream headFile(headPath);

    if (!headFile.is_open()) {

        throw runtime_error("Cannot open HEAD file");

    }

    string headContent;

    getline(headFile, headContent);

    headFile.close();

    string prefix = "ref: refs/heads/";

    if (headContent.find(prefix) != 0) {

        return "HEAD is detached";

    }

    return headContent.substr(prefix.length());

}


// Get latest commit hash
string Refs::getHeadCommit() {

    string branchName = getCurrentBranch();

    if (branchName == "HEAD is detached") {

        return "";

    }

    fs::path branchPath = headsPath / branchName;

    ifstream branchFile(branchPath);

    if (!branchFile.is_open()) {

        return "";

    }

    string commitHash;

    getline(branchFile, commitHash);

    branchFile.close();

    return commitHash;

}


// Update current branch with new commit
void Refs::updateHead(string commitHash) {

    string branchName = getCurrentBranch();

    if (branchName == "HEAD is detached") {

        throw runtime_error(
            "Cannot update branch in detached HEAD state"
        );

    }

    fs::path branchPath = headsPath / branchName;

    ofstream branchFile(branchPath);

    if (!branchFile.is_open()) {

        throw runtime_error("Cannot update branch reference");

    }

    branchFile << commitHash;

    branchFile.close();

    cout << "HEAD updated successfully!" << endl;

}


// Check whether branch exists
bool Refs::branchExists(string branchName) {

    fs::path branchPath = headsPath / branchName;

    return fs::exists(branchPath);

}


// Create a new branch
void Refs::createBranch(string branchName) {

    if (branchName.empty() ||
        branchName.find('/') != string::npos ||
        branchName.find('\\') != string::npos ||
        branchName == "." ||
        branchName == "..") {

        throw runtime_error("Invalid branch name");

    }

    if (branchExists(branchName)) {

        cout << "Branch already exists!" << endl;

        return;

    }

    string currentCommit = getHeadCommit();

    fs::path branchPath = headsPath / branchName;

    ofstream branchFile(branchPath);

    if (!branchFile.is_open()) {

        throw runtime_error("Cannot create branch");

    }

    branchFile << currentCommit;

    branchFile.close();

    cout << "Branch created: " << branchName << endl;

}


// Switch to another branch
void Refs::switchBranch(string branchName) {

    if (!branchExists(branchName)) {

        cout << "Branch does not exist!" << endl;

        return;

    }

    ofstream headFile(headPath);

    if (!headFile.is_open()) {

        throw runtime_error("Cannot update HEAD");

    }

    headFile << "ref: refs/heads/" << branchName;

    headFile.close();

    cout << "Switched to branch: " << branchName << endl;

}


// Display all branches
void Refs::listBranches() {

    string currentBranch = getCurrentBranch();

    cout << "\nAvailable branches:\n";

    for (const auto& entry : fs::directory_iterator(headsPath)) {

        if (entry.is_regular_file()) {

            string branchName = entry.path().filename().string();

            if (branchName == currentBranch) {

                cout << "* " << branchName << " (current)" << endl;

            }
            else {

                cout << "  " << branchName << endl;

            }

        }

    }

}