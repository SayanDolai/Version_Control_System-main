#ifndef RESTORE_H
#define RESTORE_H

#include <string>
#include <vector>
#include <filesystem>

using namespace std;

class Restore {

private:
    filesystem::path repositoryPath;

public:
    // Constructor
    Restore(const string& repoPath = ".");

    // Restore one file
    void restoreFile(
        const string& filePath,
        const string& content
    );

    // Restore multiple files
    void restoreFiles(
        const vector<pair<string, string>>& files
    );

    // Delete a file
    void deleteFile(const string& filePath);
};

#endif