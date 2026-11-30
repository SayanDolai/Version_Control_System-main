#ifndef INDEX_H
#define INDEX_H

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

// Represents one staged file
struct IndexEntry {
    string filePath;
    string blobHash;
};

class Index {
private:
    // Location of the index file
    string indexPath;

    // Stores all staged files
    vector<IndexEntry> entries;

public:
    // Constructor
    explicit Index(const string& path);

    // Add a file to the staging area
    void add(const string& filePath, const string& blobHash);

    // Save staging information to disk
    void save();

    // Load staging information from disk
    void load();

    // Return all staged entries
    vector<IndexEntry> getEntries() const;

    // Remove all staged entries
    void clear();

    // Remove a file from the staging area
    void remove(const string& filePath);
};

#endif