#include <iostream>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <functional>
#include <cctype>
#include <algorithm>
#include <json.hpp>

#include "./include/httplib.h"

#include "./include/index.h"
#include "./include/groot.h"
#include "./include/refs.h"
#include "./include/index.h"
#include "./include/blob.h"
#include "./include/commit.h"
#include "./include/tree.h"

using namespace std;
namespace fs = std::filesystem;

string jsonEscape(const string& input){
    string output;
    for (char c : input){
        switch (c){
            case '"':
                output += "\\\"";
                break;

            case '\\':
                output += "\\\\";
                break;

            case '\n':
                output += "\\n";
                break;

            case '\r':
                output += "\\r";
                break;

            case '\t':
                output += "\\t";
                break;

            default:
                output += c;
        }
    }

    return output;
}

int main(){
    httplib::Server server;

    // Enable CORS for React frontend
    server.set_default_headers({
        {"Access-Control-Allow-Origin", "http://localhost:5173"},
        {"Access-Control-Allow-Methods", "GET, POST, DELETE, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    server.Options(R"(.*)",
        [](const httplib::Request&, httplib::Response& res)
        {
            res.status = 204;
        }
    );

    // Health check
    server.Get("/api/health",
        [](const httplib::Request&, httplib::Response& res)
        {
            res.set_content(
                R"({"success":true,"message":"Groot backend is running"})",
                "application/json"
            );
        }
    );

    // Initialize repository
    server.Post("/api/init",
        [](const httplib::Request&, httplib::Response& res)
        {
            try
            {
                Groot groot(".");
                groot.init();

                Refs refs(".groot");
                refs.init();

                res.set_content(
                    R"({"success":true,"message":"Repository initialized"})",
                    "application/json"
                );
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    e.what() + "\"}",
                    "application/json"
                );
            }
        }
    );

    // List branches
    server.Get("/api/branches",
        [](const httplib::Request&, httplib::Response& res)
        {
            try
            {
                fs::path headsPath = ".groot/refs/heads";

                if (!fs::exists(headsPath))
                {
                    res.status = 404;

                    res.set_content(
                        R"({"success":false,"message":"Repository not initialized"})",
                        "application/json"
                    );

                    return;
                }

                Refs refs(".groot");

                string currentBranch = refs.getCurrentBranch();

                string response = R"({"success":true,"branches":[)";

                bool first = true;

                for (const auto& entry : fs::directory_iterator(headsPath))
                {
                    if (!entry.is_regular_file())
                        continue;

                    if (!first)
                        response += ",";

                    string name = entry.path().filename().string();

                    response +=
                        string("{\"name\":\"") + name +
                        "\",\"current\":" +
                        (name == currentBranch ? "true" : "false") +
                        "}";

                    first = false;
                }

                response += "]}";

                res.set_content(response, "application/json");
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    e.what() + "\"}",
                    "application/json"
                );
            }
        }
    );

    // Checkout branch
    server.Post("/api/checkout",
        [](const httplib::Request& req, httplib::Response& res)
        {
            try
            {
                // For now, request body contains the branch name.
                string branchName = req.body;

                if (branchName.empty())
                {
                    res.status = 400;

                    res.set_content(
                        R"({"success":false,"message":"Branch name required"})",
                        "application/json"
                    );

                    return;
                }

                Refs refs(".groot");

                if (!refs.branchExists(branchName))
                {
                    res.status = 404;

                    res.set_content(
                        R"({"success":false,"message":"Branch does not exist"})",
                        "application/json"
                    );

                    return;
                }

                refs.switchBranch(branchName);

                res.set_content(
                    R"({"success":true,"message":"Branch switched successfully"})",
                    "application/json"
                );
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    e.what() + "\"}",
                    "application/json"
                );
            }
        }
    );


    // create a new branch 

    server.Post("/api/branches",
        [](const httplib::Request& req, httplib::Response& res){
            try{
                string branchName = req.body;
                if (branchName.empty()){
                    res.status = 400;

                    res.set_content(
                        R"({"success":false,"message":"Branch name required"})",
                        "application/json"
                    );

                    return;
                }

                Refs refs(".groot");
                if (refs.branchExists(branchName)){
                    res.status = 409;
                    res.set_content(
                        R"({"success":false,"message":"Branch already exists"})",
                        "application/json"
                    );

                    return;
                }

                refs.createBranch(branchName);

                res.set_content(
                    R"({"success":true,"message":"Branch created successfully"})",
                    "application/json"
                );
            }
            catch (const exception& e){
                res.status = 400;
                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    e.what() + "\"}",
                    "application/json"
                );
            }
        }
    );


    // delete a branch
    
    server.Delete("/api/branches",
        [](const httplib::Request& req, httplib::Response& res)
        {
            try
            {
                string branchName = req.body;

                if (branchName.empty())
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Branch name required"})",
                        "application/json"
                    );
                    return;
                }

                // Prevent invalid paths
                if (branchName == "." ||
                    branchName == ".." ||
                    branchName.find('/') != string::npos ||
                    branchName.find('\\') != string::npos)
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Invalid branch name"})",
                        "application/json"
                    );
                    return;
                }

                Refs refs(".groot");

                // Prevent deleting main
                if (branchName == "main")
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Cannot delete main branch"})",
                        "application/json"
                    );
                    return;
                }

                // Prevent deleting current branch
                if (refs.getCurrentBranch() == branchName)
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Cannot delete current branch"})",
                        "application/json"
                    );
                    return;
                }

                if (!refs.branchExists(branchName))
                {
                    res.status = 404;
                    res.set_content(
                        R"({"success":false,"message":"Branch does not exist"})",
                        "application/json"
                    );
                    return;
                }

                fs::path branchPath =
                    fs::path(".groot") / "refs" / "heads" / branchName;

                if (!fs::remove(branchPath))
                {
                    throw runtime_error("Failed to delete branch");
                }

                res.set_content(
                    R"({"success":true,"message":"Branch deleted successfully"})",
                    "application/json"
                );
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    e.what() + "\"}",
                    "application/json"
                );
            }
        }
    );


    // List repository files
    server.Get("/api/files",
        [](const httplib::Request& req, httplib::Response& res){
            try{
                fs::path root = fs::current_path();

                string response = R"({"success":true,"files":[)";

                bool first = true;

                fs::recursive_directory_iterator it(
    root,
            fs::directory_options::skip_permission_denied
        );

            fs::recursive_directory_iterator end;

            for (; it != end; ++it)
            {
                const auto& entry = *it;

                fs::path relativePath =
                    fs::relative(entry.path(), root);

                string path = relativePath.generic_string();

                // Ignore Groot's internal repository data
                if (path == ".groot" || path.find(".groot/") == 0)
                {
                    if (entry.is_directory())
                        it.disable_recursion_pending();

                    continue;
                }

                // Ignore generated server executable
                if (path == "server.exe")
                    continue;

                if (!first)
                    response += ",";

            response +=
                string("{\"name\":\"") +
                jsonEscape(entry.path().filename().string()) +
                "\",\"path\":\"" +
                jsonEscape(path) +
                "\",\"directory\":" +
                (entry.is_directory() ? "true" : "false") +
                "}";

            first = false;
        }

                response += "]}";

                res.set_content(response, "application/json");
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    jsonEscape(e.what()) + "\"}",
                    "application/json"
                );
            }
        }
    );


    // Read an individual file
    server.Get("/api/file",
        [](const httplib::Request& req, httplib::Response& res)
        {
            try
            {
                if (!req.has_param("path"))
                {
                    res.status = 400;

                    res.set_content(
                        R"({"success":false,"message":"File path required"})",
                        "application/json"
                    );

                    return;
                }

                string requestedPath = req.get_param_value("path");

                fs::path relativePath(requestedPath);

                // Prevent directory traversal
                if (relativePath.is_absolute())
                {
                    res.status = 400;

                    res.set_content(
                        R"({"success":false,"message":"Invalid file path"})",
                        "application/json"
                    );

                    return;
                }

                for (const auto& part : relativePath)
                {
                    if (part == ".." || part == ".groot")
                    {
                        res.status = 403;

                        res.set_content(
                            R"({"success":false,"message":"Access denied"})",
                            "application/json"
                        );

                        return;
                    }
                }

                fs::path root = fs::canonical(fs::current_path());

                fs::path filePath =
                    fs::canonical(root / relativePath);

                fs::path checkedPath =
                    filePath.lexically_relative(root);

                if (checkedPath.empty() || *checkedPath.begin() == "..")
                {
                    res.status = 403;

                    res.set_content(
                        R"({"success":false,"message":"Access denied"})",
                        "application/json"
                    );

                    return;
                }

                if (!fs::is_regular_file(filePath))
                {
                    res.status = 404;

                    res.set_content(
                        R"({"success":false,"message":"File not found"})",
                        "application/json"
                    );

                    return;
                }

                // Prevent loading excessively large files
                if (fs::file_size(filePath) > 1024 * 1024)
                {
                    res.status = 413;

                    res.set_content(
                        R"({"success":false,"message":"File is too large to preview"})",
                        "application/json"
                    );

                    return;
                }

                ifstream file(filePath, ios::binary);

                if (!file)
                {
                    throw runtime_error("Unable to open file");
                }

                string content(
                    (istreambuf_iterator<char>(file)),
                    istreambuf_iterator<char>()
                );

                string response =
                    string("{\"success\":true,\"content\":\"") +
                    jsonEscape(content) + "\"}";

                res.set_content(response, "application/json");
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    jsonEscape(e.what()) + "\"}",
                    "application/json"
                );
            }
        }
    );



    // Get repository status
        server.Get("/api/status",
            [](const httplib::Request&, httplib::Response& res)
            {
                try
                {
                    fs::path root = fs::current_path();

                    fs::path indexPath = root / ".groot" / "index";

                    if (!fs::exists(root / ".groot"))
                    {
                        res.status = 404;
                        res.set_content(
                            R"({"success":false,"message":"Repository not initialized"})",
                            "application/json"
                        );
                        return;
                    }

                    // Load staging information
                    Index index(indexPath.string());

                    auto entries = index.getEntries();

                    std::unordered_set<std::string> stagedPaths;

                    std::string staged = "[";
                    std::string modified = "[";
                    std::string deleted = "[";
                    std::string untracked = "[";

                    bool firstStaged = true;
                    bool firstModified = true;
                    bool firstDeleted = true;
                    bool firstUntracked = true;

                    // Check staged files
                    for (const auto& entry : entries)
                    {
                        stagedPaths.insert(entry.filePath);

                        fs::path fullPath = root / entry.filePath;

                        if (!fs::exists(fullPath))
                        {
                            if (!firstDeleted)
                                deleted += ",";

                            deleted +=
                                "{\"path\":\"" +
                                jsonEscape(entry.filePath) + "\"}";

                            firstDeleted = false;
                            continue;
                        }

                        if (!fs::is_regular_file(fullPath))
                            continue;

                        std::ifstream file(fullPath, std::ios::binary);

                        std::string content(
                            (std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>()
                        );

                        std::string currentHash =
                            std::to_string(std::hash<std::string>{}(content));

                        if (currentHash != entry.blobHash)
                        {
                            if (!firstModified)
                                modified += ",";

                            modified +=
                                "{\"path\":\"" +
                                jsonEscape(entry.filePath) + "\"}";

                            firstModified = false;
                        }
                        else
                        {
                            if (!firstStaged)
                                staged += ",";

                            staged +=
                                "{\"path\":\"" +
                                jsonEscape(entry.filePath) + "\"}";

                            firstStaged = false;
                        }
                    }

                    // Find files not present in staging area
                    for (
                        const auto& entry :
                        fs::recursive_directory_iterator(
                            root,
                            fs::directory_options::skip_permission_denied
                        )
                    )
                    {
                        if (!entry.is_regular_file())
                            continue;

                        std::string path =
                            fs::relative(entry.path(), root).generic_string();

                        if (path == ".groot" ||
                            path.rfind(".groot/", 0) == 0)
                            continue;

                        if (path == "server.exe")
                            continue;

                        if (stagedPaths.find(path) == stagedPaths.end())
                        {
                            if (!firstUntracked)
                                untracked += ",";

                            untracked +=
                                "{\"path\":\"" +
                                jsonEscape(path) + "\"}";

                            firstUntracked = false;
                        }
                    }

                    staged += "]";
                    modified += "]";
                    deleted += "]";
                    untracked += "]";

                    std::string response =
                        "{\"success\":true,"
                        "\"staged\":" + staged + ","
                        "\"modified\":" + modified + ","
                        "\"deleted\":" + deleted + ","
                        "\"untracked\":" + untracked +
                        "}";

                    res.set_content(response, "application/json");
                }
                catch (const std::exception& e)
                {
                    res.status = 500;

                    res.set_content(
                        std::string("{\"success\":false,\"message\":\"") +
                        jsonEscape(e.what()) + "\"}",
                        "application/json"
                    );
                }
            }
        );



        // Stage a file
    server.Post("/api/add",
        [](const httplib::Request& req, httplib::Response& res)
        {
            try
            {
                string requestedPath = req.body;

                if (requestedPath.empty())
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"File path required"})",
                        "application/json"
                    );
                    return;
                }

                fs::path relativePath(requestedPath);

                if (relativePath.is_absolute())
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Invalid file path"})",
                        "application/json"
                    );
                    return;
                }

                for (const auto& part : relativePath)
                {
                    if (part == ".." || part == ".groot")
                    {
                        res.status = 403;
                        res.set_content(
                            R"({"success":false,"message":"Access denied"})",
                            "application/json"
                        );
                        return;
                    }
                }

                fs::path root = fs::canonical(fs::current_path());

                fs::path fullPath = fs::canonical(root / relativePath);

                fs::path checkedPath = fullPath.lexically_relative(root);

                if (checkedPath.empty() ||
                    *checkedPath.begin() == "..")
                {
                    res.status = 403;
                    res.set_content(
                        R"({"success":false,"message":"Access denied"})",
                        "application/json"
                    );
                    return;
                }

                if (!fs::is_regular_file(fullPath))
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Not a regular file"})",
                        "application/json"
                    );
                    return;
                }

                // Create blob and save it in object database
                Objects objects(".groot");

                Blob blob(objects);

                string hash = blob.createBlob(fullPath.string());

                // Add blob information to index
                Index index(".groot/index");

                index.add(
                    checkedPath.generic_string(),
                    hash
                );

                res.set_content(
                    R"({"success":true,"message":"File staged successfully"})",
                    "application/json"
                );
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    jsonEscape(e.what()) + "\"}",
                    "application/json"
                );
            }
        }
    );



    // Unstage a file
    server.Post("/api/unstage",
        [](const httplib::Request& req, httplib::Response& res)
        {
            try
            {
                string filePath = req.body;

                if (filePath.empty())
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"File path required"})",
                        "application/json"
                    );
                    return;
                }

                fs::path relativePath(filePath);

                if (relativePath.is_absolute())
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Invalid file path"})",
                        "application/json"
                    );
                    return;
                }

                for (const auto& part : relativePath)
                {
                    if (part == ".." || part == ".groot")
                    {
                        res.status = 403;
                        res.set_content(
                            R"({"success":false,"message":"Access denied"})",
                            "application/json"
                        );
                        return;
                    }
                }

                Index index(".groot/index");

                index.remove(relativePath.generic_string());

                res.set_content(
                    R"({"success":true,"message":"File unstaged successfully"})",
                    "application/json"
                );
            }
            catch (const exception& e)
            {
                res.status = 400;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    jsonEscape(e.what()) + "\"}",
                    "application/json"
                );
            }
        }
    );


    // CREATE A NEW COMMIT
    server.Post("/api/commit",
        [](const httplib::Request& req, httplib::Response& res)
        {
            try
            {
                // Get commit message from frontend
                string message = req.body;

                // Validate commit message
                if (message.find_first_not_of(" \t\r\n") == string::npos)
                {
                    res.status = 400;

                    res.set_content(
                        R"({"success":false,"message":"Commit message cannot be empty"})",
                        "application/json"
                    );

                    return;
                }

                // Check repository
                if (!fs::exists(".groot"))
                {
                    res.status = 404;

                    res.set_content(
                        R"({"success":false,"message":"Repository not initialized"})",
                        "application/json"
                    );

                    return;
                }

                // STEP 1: Read staging area
                Index index(".groot/index");

                vector<IndexEntry> entries = index.getEntries();

                // Check whether files are staged
                if (entries.empty())
                {
                    res.status = 400;

                    res.set_content(
                        R"({"success":false,"message":"Nothing to commit. Stage files first."})",
                        "application/json"
                    );

                    return;
                }

                // STEP 2: Create Tree object
                Tree tree;

                for (const auto& entry : entries)
                {
                    tree.addEntry(
                        entry.filePath,
                        entry.blobHash,
                        "blob"
                    );
                }

                // STEP 3: Generate Tree hash
                string treeContent = tree.serialize();

                string treeHash = tree.getTreeHash();

                // STEP 4: Store Tree object
                Objects objects(".groot");

                objects.writeObject(
                    treeHash,
                    "tree",
                    treeContent
                );

                // STEP 5: Get previous commit hash
                Refs refs(".groot");

                string parentHash = refs.getHeadCommit();

                // STEP 6: Create Commit object
                Commit commit(
                    treeHash,
                    parentHash,
                    message
                );

                // Serialize commit information
                string commitContent = commit.serialize();

                // Generate commit hash
                string commitHash =
                    to_string(hash<string>{}(commitContent));

                // STEP 7: Store Commit object
                objects.writeObject(
                    commitHash,
                    "commit",
                    commitContent
                );

                // STEP 8: Update HEAD
                refs.updateHead(commitHash);

                // STEP 9: Clear staging area
                index.clear();

                // Send response to frontend
                string response =
                    string("{\"success\":true,") +
                    "\"message\":\"Commit created successfully\","
                    "\"commitHash\":\"" + jsonEscape(commitHash) + "\","
                    "\"treeHash\":\"" + jsonEscape(treeHash) + "\","
                    "\"parentHash\":\"" + jsonEscape(parentHash) + "\"}";

                res.set_content(
                    response,
                    "application/json"
                );
            }

            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    jsonEscape(e.what()) + "\"}",
                    "application/json"
                );
            }
        }
    );



    // Get commit history
    server.Get("/api/commits",
        [](const httplib::Request&, httplib::Response& res)
        {
            try
            {
                // Check whether repository exists
                if (!fs::exists(".groot/refs/heads"))
                {
                    res.status = 404;

                    res.set_content(
                        R"({"success":false,"message":"Repository not initialized"})",
                        "application/json"
                    );

                    return;
                }

                // Initialize Refs and Objects
                Refs refs(".groot");
                Objects objects(".groot");

                // Get latest commit
                string currentHash = refs.getHeadCommit();

                string response = R"({"success":true,"commits":[)";
                bool first = true;

                unordered_set<string> visited;

                // Traverse commit history
                while (!currentHash.empty())
                {
                    // Prevent infinite loops
                    if (visited.find(currentHash) != visited.end())
                        break;

                    visited.insert(currentHash);

                    // Read commit object
                    string content = objects.readObject(currentHash);

                    stringstream ss(content);

                    string line;
                    string treeHash;
                    string parentHash;
                    string timestamp;
                    string message;

                    // Extract commit information
                    while (getline(ss, line))
                    {
                        if (line.rfind("commit ", 0) == 0)
                        {
                            continue;
                        }
                        else if (line.rfind("tree ", 0) == 0)
                        {
                            treeHash = line.substr(5);
                        }
                        else if (line.rfind("parent ", 0) == 0)
                        {
                            parentHash = line.substr(7);
                        }
                        else if (line.rfind("timestamp ", 0) == 0)
                        {
                            timestamp = line.substr(10);
                        }
                        else if (line.rfind("message ", 0) == 0)
                        {
                            message = line.substr(8);
                        }
                    }

                    // Add commit to JSON response
                    if (!first)
                        response += ",";

                    response +=
                        "{"
                        "\"hash\":\"" + jsonEscape(currentHash) + "\","
                        "\"treeHash\":\"" + jsonEscape(treeHash) + "\","
                        "\"parentHash\":\"" + jsonEscape(parentHash) + "\","
                        "\"message\":\"" + jsonEscape(message) + "\","
                        "\"timestamp\":\"" + jsonEscape(timestamp) + "\""
                        "}";

                    first = false;

                    // Move to parent commit
                    currentHash = parentHash;
                }

                response += "]}";

                res.set_content(response, "application/json");
            }
            catch (const exception& e)
            {
                res.status = 500;

                res.set_content(
                    string("{\"success\":false,\"message\":\"") +
                    jsonEscape(e.what()) + "\"}",
                    "application/json"
                );
            }
        }
    );
     


    // Get individual commit details
    server.Get("/api/commit/:hash",
        [](const httplib::Request& req, httplib::Response& res)
        {
            try
            {
                string commitHash = req.path_params.at("hash");

                // Validate commit hash
                if (commitHash.empty() ||
                    !all_of(commitHash.begin(), commitHash.end(),
                        [](unsigned char c) { return isdigit(c); }))
                {
                    res.status = 400;
                    res.set_content(
                        R"({"success":false,"message":"Invalid commit hash"})",
                        "application/json"
                    );
                    return;
                }

                Objects objects(".groot");

                // Read commit object
                string commitContent = objects.readObject(commitHash);

                stringstream commitStream(commitContent);

                string line;
                string treeHash;
                string parentHash;
                string timestamp;
                string message;

                while (getline(commitStream, line))
                {
                    if (line == "commit")
                        continue;

                    if (line.rfind("tree ", 0) == 0)
                        treeHash = line.substr(5);

                    else if (line.rfind("parent ", 0) == 0)
                        parentHash = line.substr(7);

                    else if (line.rfind("timestamp ", 0) == 0)
                        timestamp = line.substr(10);

                    else if (line.rfind("message ", 0) == 0)
                        message = line.substr(8);
                }

                if (treeHash.empty())
                    throw runtime_error("Invalid commit object");

                // Read tree object
                string treeContent = objects.readObject(treeHash);

                stringstream treeStream(treeContent);

                string filesJson = "[";
                bool first = true;

                while (getline(treeStream, line))
                {
                    if (line == "tree" || line.empty())
                        continue;

                    // Extract type, filename and hash.
                    size_t firstSpace = line.find(' ');
                    size_t lastSpace = line.rfind(' ');

                    if (firstSpace == string::npos ||
                        lastSpace == firstSpace)
                        continue;

                    string type = line.substr(0, firstSpace);

                    string filePath = line.substr(
                        firstSpace + 1,
                        lastSpace - firstSpace - 1
                    );

                    string blobHash = line.substr(lastSpace + 1);

                    if (!first)
                        filesJson += ",";

                    filesJson +=
                        "{"
                        "\"type\":\"" + jsonEscape(type) + "\","
                        "\"path\":\"" + jsonEscape(filePath) + "\","
                        "\"hash\":\"" + jsonEscape(blobHash) + "\""
                        "}";

                    first = false;
                }

                filesJson += "]";

                // Construct response
                string response =
                    "{"
                    "\"success\":true,"
                    "\"commit\":{"
                    "\"hash\":\"" + jsonEscape(commitHash) + "\","
                    "\"treeHash\":\"" + jsonEscape(treeHash) + "\","
                    "\"parentHash\":\"" + jsonEscape(parentHash) + "\","
                    "\"message\":\"" + jsonEscape(message) + "\","
                    "\"timestamp\":\"" + jsonEscape(timestamp) + "\","
                    "\"files\":" + filesJson +
                    "}"
                    "}";

                res.set_content(response, "application/json");
            }
            catch (const exception& e)
            {
                res.status = 404;

                string response =
                    "{\"success\":false,\"message\":\"" +
                    jsonEscape(e.what()) + "\"}";

                res.set_content(response, "application/json");
            }
        }
    );


    std::cout << "\n================================\n";
    std::cout << "       GROOT BACKEND\n";
    std::cout << "================================\n";
    std::cout << "Server: http://localhost:18080\n";
    std::cout << "================================\n";

    server.listen("localhost", 18080);

    return 0;
}