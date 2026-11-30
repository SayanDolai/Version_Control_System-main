#include "../include/index.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

// Constructor
Index::Index(const string& path) {

    // Store the index file location
    indexPath = path;

    // Load existing staging information
    load();
}


// Add a file to the staging area
void Index::add(const string& filePath, const string& blobHash) {

    if (filePath.empty() || blobHash.empty()) {
        throw invalid_argument("File path and blob hash cannot be empty.");
    }

    // Tabs and newlines are reserved for the index file format
    if (filePath.find_first_of("\t\r\n") != string::npos ||
        blobHash.find_first_of("\t\r\n") != string::npos) {

        throw invalid_argument("File path or blob hash contains invalid characters.");
    }

    // Check whether the file is already staged
    for (auto& entry : entries) {

        if (entry.filePath == filePath) {

            // Update the existing file's blob hash
            entry.blobHash = blobHash;

            save();

            cout << "File updated in staging area: "
                 << filePath << endl;

            return;
        }
    }

    // File does not exist in staging area
    IndexEntry newEntry;

    newEntry.filePath = filePath;
    newEntry.blobHash = blobHash;

    entries.push_back(newEntry);

    // Save changes
    save();

    cout << "File added to staging area: "
         << filePath << endl;
}


// Save staging information to disk
void Index::save() {

    fs::path path(indexPath);

    // Create parent directories if necessary
    if (path.has_parent_path()) {
        fs::create_directories(path.parent_path());
    }

    // Open index file
    ofstream file(indexPath, ios::trunc);

    if (!file.is_open()) {
        throw runtime_error("Unable to open index file for saving.");
    }

    // Store each entry in the format:
    // blobHash<TAB>filePath

    for (const auto& entry : entries) {

        file << entry.blobHash
             << '\t'
             << entry.filePath
             << '\n';
    }

    if (!file.good()) {
        throw runtime_error("Error while writing index file.");
    }

    file.close();
}


// Load staging information from disk
void Index::load() {

    // Clear previous entries
    entries.clear();

    ifstream file(indexPath);

    // If the index file does not exist,
    // start with an empty staging area
    if (!file.is_open()) {
        return;
    }

    string line;

    while (getline(file, line)) {

        // Ignore empty lines
        if (line.empty()) {
            continue;
        }

        // Support the old empty JSON index format
        if (line == "[]") {
            continue;
        }

        // Find the tab separator
        size_t separator = line.find('\t');

        if (separator == string::npos) {
            throw runtime_error(
                "Invalid index file format. "
                "Expected blobHash<TAB>filePath."
            );
        }

        IndexEntry entry;

        entry.blobHash = line.substr(0, separator);
        entry.filePath = line.substr(separator + 1);

        if (entry.blobHash.empty() || entry.filePath.empty()) {
            throw runtime_error("Invalid entry in index file.");
        }

        entries.push_back(entry);
    }

    file.close();
}


// Return all staged entries
vector<IndexEntry> Index::getEntries() const {

    return entries;
}


// Clear the staging area
void Index::clear() {

    entries.clear();

    save();

    cout << "Staging area cleared successfully!" << endl;
}



// Remove a file from the staging area
void Index::remove(const string& filePath){
    auto it = entries.begin();

    while (it != entries.end()){
        if (it->filePath == filePath){
            entries.erase(it);
            save();

            cout << "File removed from staging area: "
                 << filePath << endl;

            return;
        }

        ++it;
    }

    throw runtime_error("File is not staged");
}
