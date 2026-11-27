#ifndef COMMIT_H
#define COMMIT_H

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

class Commit {

private:

    string treeHash;
    string parentHash;
    string message;
    string timestamp;

public:

    // Constructor
    Commit(string treeHash, string parentHash, string message);

    // Generate timestamp
    string generateTimestamp();

    // Serialize commit information
    string serialize();

    // Getters
    string getTreeHash();
    string getParentHash();
    string getMessage();
    string getTimestamp();

    // Display commit information
    void display();

};

#endif