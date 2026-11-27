#include "../include/commit.h"

#include <sstream>
#include <iomanip>


// Constructor
Commit::Commit(string treeHash, string parentHash, string message) {

    this->treeHash = treeHash;
    this->parentHash = parentHash;
    this->message = message;

    this->timestamp = generateTimestamp();

}


// Generate timestamp
string Commit::generateTimestamp() {

    time_t now = time(nullptr);

    tm* timeInfo = localtime(&now);

    stringstream ss;

    ss << put_time(timeInfo, "%Y-%m-%d %H:%M:%S");

    return ss.str();

}


// Serialize commit information
string Commit::serialize() {

    stringstream ss;

    ss << "tree " << treeHash << "\n";

    // Parent is empty for the first commit
    if (!parentHash.empty()) {

        ss << "parent " << parentHash << "\n";

    }

    ss << "timestamp " << timestamp << "\n";

    ss << "message " << message << "\n";

    return ss.str();

}


// Get tree hash
string Commit::getTreeHash() {

    return treeHash;

}


// Get parent hash
string Commit::getParentHash() {

    return parentHash;

}


// Get commit message
string Commit::getMessage() {

    return message;

}


// Get timestamp
string Commit::getTimestamp() {

    return timestamp;

}


// Display commit information
void Commit::display() {

    cout << "\n========== COMMIT ==========\n";

    cout << "Tree Hash   : " << treeHash << endl;

    cout << "Parent Hash : "
         << (parentHash.empty() ? "None (First Commit)" : parentHash)
         << endl;

    cout << "Message     : " << message << endl;

    cout << "Timestamp   : " << timestamp << endl;

    cout << "============================\n";

}