#include "../include/tree.h"
#include <sstream>
#include <functional>


// Add a new entry to the tree
void Tree::addEntry(string name, string hash, string type) {

    TreeEntry entry;

    entry.name = name;
    entry.hash = hash;
    entry.type = type;

    entries.push_back(entry);

}


// Convert tree entries into a serialized string
string Tree::serialize() {

    stringstream ss;

    for (const auto& entry : entries) {

        ss << entry.type << " "
           << entry.name << " "
           << entry.hash << "\n";

    }

    return ss.str();

}


// Generate hash of tree content
string Tree::getTreeHash() {

    string content = serialize();

    size_t hashValue = hash<string>{}(content);

    stringstream ss;

    ss << hex << hashValue;

    return ss.str();

}


// Display tree contents
void Tree::display() {

    cout << "\nTree Structure:\n";

    for (const auto& entry : entries) {

        cout << entry.type << " "
             << entry.name << " "
             << entry.hash << endl;

    }

}


// Return all tree entries
vector<Tree::TreeEntry> Tree::getEntries() {

    return entries;

}