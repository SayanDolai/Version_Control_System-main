#include "../include/status.h"

#include <algorithm>
#include <unordered_map>


// Constructor
Status::Status(
    string repositoryPath,
    vector<StatusEntry> staged,
    vector<StatusEntry> committed,
    function<string(string)> hashFunction
) {

    repoPath = repositoryPath;

    stagedFiles = staged;

    committedFiles = committed;

    hashFile = hashFunction;

}


// Main status function
void Status::showStatus() {

    // Clear previous results
    untrackedFiles.clear();

    modifiedFiles.clear();

    deletedFiles.clear();

    stagedChanges.clear();


    // Perform all checks
    findUntrackedFiles();

    findModifiedFiles();

    findDeletedFiles();

    findStagedFiles();


    // Display results
    displayStatus();

}


// Find untracked files
void Status::findUntrackedFiles() {

    unordered_map<string, bool> knownFiles;


    // Add staged files
    for (const auto& file : stagedFiles) {

        knownFiles[file.path] = true;

    }


    // Add committed files
    for (const auto& file : committedFiles) {

        knownFiles[file.path] = true;

    }


    // Traverse working directory
    for (
        const auto& entry :
        fs::recursive_directory_iterator(repoPath)
    ) {

        if (!entry.is_regular_file()) {

            continue;

        }


        fs::path relativePath =
            fs::relative(entry.path(), repoPath);


        string filePath =
            relativePath.generic_string();


        // Ignore repository metadata
        if (
            filePath == ".groot" ||
            filePath.rfind(".groot/", 0) == 0
        ) {

            continue;

        }


        // Ignore files already tracked or staged
        if (knownFiles.find(filePath) == knownFiles.end()) {

            untrackedFiles.push_back(filePath);

        }

    }

}


// Find modified files
void Status::findModifiedFiles() {

    unordered_map<string, string> stagedMap;


    // Create path -> hash mapping
    for (const auto& file : stagedFiles) {

        stagedMap[file.path] = file.hash;

    }


    // Check staged files against working directory
    for (const auto& file : stagedFiles) {

        fs::path fullPath = repoPath / file.path;


        if (!fs::exists(fullPath)) {

            continue;

        }


        // Calculate current file hash
        string currentHash =
            hashFile(fullPath.string());


        // Compare hashes
        if (currentHash != file.hash) {

            modifiedFiles.push_back(file.path);

        }

    }

}


// Find deleted files
void Status::findDeletedFiles() {

    for (const auto& file : committedFiles) {

        fs::path fullPath = repoPath / file.path;


        if (!fs::exists(fullPath)) {

            deletedFiles.push_back(file.path);

        }

    }

}


// Find staged files
void Status::findStagedFiles() {

    unordered_map<string, string> committedMap;


    // Store committed files
    for (const auto& file : committedFiles) {

        committedMap[file.path] = file.hash;

    }


    // Compare staged files with committed files
    for (const auto& file : stagedFiles) {

        auto it = committedMap.find(file.path);


        // New file added to staging area
        if (it == committedMap.end()) {

            stagedChanges.push_back(file.path);

        }


        // Existing file has changed
        else if (it->second != file.hash) {

            stagedChanges.push_back(file.path);

        }

    }

}


// Display status
void Status::displayStatus() {

    cout << "\n========== GROOT STATUS ==========\n";


    // Staged files
    if (!stagedChanges.empty()) {

        cout << "\nChanges to be committed:\n";

        for (const auto& file : stagedChanges) {

            cout << "    modified: " << file << endl;

        }

    }


    // Modified files
    if (!modifiedFiles.empty()) {

        cout << "\nChanges not staged for commit:\n";

        for (const auto& file : modifiedFiles) {

            cout << "    modified: " << file << endl;

        }

    }


    // Deleted files
    if (!deletedFiles.empty()) {

        cout << "\nDeleted files:\n";

        for (const auto& file : deletedFiles) {

            cout << "    deleted: " << file << endl;

        }

    }


    // Untracked files
    if (!untrackedFiles.empty()) {

        cout << "\nUntracked files:\n";

        for (const auto& file : untrackedFiles) {

            cout << "    " << file << endl;

        }

    }


    // No changes
    if (
        stagedChanges.empty() &&
        modifiedFiles.empty() &&
        deletedFiles.empty() &&
        untrackedFiles.empty()
    ) {

        cout << "\nWorking tree clean.\n";

    }


    cout << "\n==================================\n";

}