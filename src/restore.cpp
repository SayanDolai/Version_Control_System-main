#include "../include/restore.h"

#include <iostream>
#include <fstream>
#include <stdexcept>

using namespace std;
namespace fs = filesystem;


// Constructor
Restore::Restore(const string& repoPath) {

    repositoryPath = fs::absolute(repoPath);

}


// Restore one file
void Restore::restoreFile(
    const string& filePath,
    const string& content
) {

    fs::path targetPath = repositoryPath / filePath;

    // Prevent restoring outside repository
    fs::path normalizedPath = targetPath.lexically_normal();

    auto relative = normalizedPath.lexically_relative(repositoryPath);

    if (relative.empty() || relative.is_absolute() ||
        *relative.begin() == "..") {

        throw runtime_error("Invalid file path: " + filePath);
    }

    // Create parent directories
    if (targetPath.has_parent_path()) {
        fs::create_directories(targetPath.parent_path());
    }

    // Write file content
    ofstream file(targetPath, ios::binary);

    if (!file.is_open()) {
        throw runtime_error("Unable to restore file: " + filePath);
    }

    file.write(content.data(), content.size());

    if (!file.good()) {
        throw runtime_error("Failed while writing file: " + filePath);
    }

    file.close();

    cout << "Restored: " << filePath << endl;
}


// Restore multiple files
void Restore::restoreFiles(
    const vector<pair<string, string>>& files
) {

    for (const auto& file : files) {

        restoreFile(file.first, file.second);

    }

    cout << "\nAll files restored successfully!" << endl;
}


// Delete a file
void Restore::deleteFile(const string& filePath) {

    fs::path targetPath = repositoryPath / filePath;

    if (fs::exists(targetPath) && fs::is_regular_file(targetPath)) {

        fs::remove(targetPath);

        cout << "Deleted: " << filePath << endl;

    }
    else {

        cout << "File does not exist: "
             << filePath << endl;

    }

}