#include "../include/groot.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;

namespace fs = std::filesystem;

Groot::Groot(const string& path)
{
    repoPath = (fs::path(path) / ".groot").string();

    objectPath = (fs::path(repoPath) / "objects").string();

    refsPath = (fs::path(repoPath) / "refs" / "heads").string();

    headPath = (fs::path(repoPath) / "HEAD").string();

    indexPath = (fs::path(repoPath) / "index").string();
}

void Groot::init()
{
    if (fs::exists(repoPath))
    {
        cout << "Groot repository already initialized.\n";
        return;
    }

    fs::create_directories(objectPath);

    fs::create_directories(refsPath);

    ofstream headFile(headPath);

    if (!headFile)
    {
        throw runtime_error("Unable to create HEAD file.");
    }

    headFile << "ref: refs/heads/main\n";
    headFile.close();

    ofstream indexFile(indexPath);

    if (!indexFile)
    {
        throw runtime_error("Unable to create index file.");
    }

    indexFile.close();

    ofstream mainBranch(fs::path(refsPath) / "main");

    if (!mainBranch)
    {
        throw runtime_error("Unable to create main branch.");
    }

    mainBranch.close();

    cout << "Initialized empty Groot repository.\n";
}