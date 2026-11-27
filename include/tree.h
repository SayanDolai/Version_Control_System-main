#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Tree {

private:

    // Represents one file or directory inside a tree
    struct TreeEntry {

        string name;
        string hash;
        string type;

    };

    vector<TreeEntry> entries;

public:

    // Add a file or directory to the tree
    void addEntry(string name, string hash, string type);

    // Convert tree entries into a string
    string serialize();

    // Calculate hash of tree content
    string getTreeHash();

    // Display tree contents
    void display();

    // Retrieve all entries
    vector<TreeEntry> getEntries();

};

#endif