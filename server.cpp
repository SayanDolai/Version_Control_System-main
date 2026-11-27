
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <ctime>
#include <sstream>

#include "./include/httplib.h"
#if __has_include("./include/nlohmann/json.hpp")
#include "./include/nlohmann/json.hpp"
#else
#include <nlohmann/json.hpp>
#endif

using namespace std;
using namespace httplib;
using json = nlohmann::json;
namespace fs = std::filesystem;

// Repository location
const string REPO_PATH = ".groot";

// --------------------------------------------------
// UTILITY FUNCTIONS
// --------------------------------------------------

bool repositoryExists() {
    return fs::exists(REPO_PATH);
}

void initializeRepository() {

    fs::create_directories(REPO_PATH + "/objects");
    fs::create_directories(REPO_PATH + "/refs/heads");

    ofstream head(REPO_PATH + "/HEAD");
    head << "ref: refs/heads/main";
    head.close();

    ofstream mainBranch(REPO_PATH + "/refs/heads/main");
    mainBranch.close();

    ofstream index(REPO_PATH + "/index");
    index.close();
}

json response(string message, bool success = true) {

    json result;

    result["success"] = success;
    result["message"] = message;

    return result;
}

// --------------------------------------------------
// API 1: SERVER STATUS
// --------------------------------------------------

void statusAPI(Server& server) {

    server.Get("/", [](const Request& req, Response& res) {

        json result;

        result["message"] = "VCS Server Running";
        result["status"] = "OK";

        res.set_content(result.dump(), "application/json");

    });
}

// --------------------------------------------------
// API 2: INITIALIZE REPOSITORY
// --------------------------------------------------

void initAPI(Server& server) {

    server.Post("/api/init", [](const Request& req, Response& res) {

        if (repositoryExists()) {

            res.set_content(
                response("Repository already initialized", false).dump(),
                "application/json"
            );

            return;
        }

        initializeRepository();

        res.set_content(
            response("Repository initialized successfully").dump(),
            "application/json"
        );

    });
}

// --------------------------------------------------
// API 3: CHECK REPOSITORY STATUS
// --------------------------------------------------

void repositoryStatusAPI(Server& server) {

    server.Get("/api/status", [](const Request& req, Response& res) {

        if (!repositoryExists()) {

            res.status = 400;

            res.set_content(
                response("Repository not initialized", false).dump(),
                "application/json"
            );

            return;
        }

        json result;

        result["success"] = true;
        result["repository"] = "initialized";

        vector<string> files;

        for (const auto& entry : fs::directory_iterator(".")) {

            if (entry.is_regular_file()) {
                files.push_back(entry.path().filename().string());
            }

        }

        result["files"] = files;

        res.set_content(result.dump(4), "application/json");

    });
}

// --------------------------------------------------
// API 4: ADD FILE
// --------------------------------------------------

void addAPI(Server& server) {

    server.Post("/api/add", [](const Request& req, Response& res) {

        if (!repositoryExists()) {

            res.status = 400;

            res.set_content(
                response("Repository not initialized", false).dump(),
                "application/json"
            );

            return;
        }

        json request;

        try {
            request = json::parse(req.body);
        }
        catch (...) {

            res.status = 400;

            res.set_content(
                response("Invalid JSON", false).dump(),
                "application/json"
            );

            return;
        }

        if (!request.contains("filename") ||
            !request["filename"].is_string()) {

            res.status = 400;

            res.set_content(
                response("Filename is required", false).dump(),
                "application/json"
            );

            return;
        }

        string filename = request["filename"];

        fs::path filePath(filename);

        if (filePath.is_absolute()) {
            res.status = 400;
            res.set_content(
                response("Absolute paths are not allowed", false).dump(),
                "application/json"
            );
            return;
        }

        for (const auto& part : filePath) {
            if (part == "..") {
                res.status = 400;
                res.set_content(
                    response("Invalid file path", false).dump(),
                    "application/json"
                );
                return;
            }
        }

        if (!fs::exists(filePath) || !fs::is_regular_file(filePath)) {

            res.status = 404;

            res.set_content(
                response("File not found", false).dump(),
                "application/json"
            );

            return;
        }

        ofstream index(REPO_PATH + "/index", ios::app);

        index << filename << "\n";

        index.close();

        res.set_content(
            response("File staged successfully").dump(),
            "application/json"
        );

    });
}

// --------------------------------------------------
// API 5: LIST BRANCHES
// --------------------------------------------------

void branchesAPI(Server& server) {

    server.Get("/api/branches", [](const Request& req, Response& res) {

        if (!repositoryExists()) {

            res.status = 400;

            res.set_content(
                response("Repository not initialized", false).dump(),
                "application/json"
            );

            return;
        }

        json result;

        result["success"] = true;

        vector<string> branches;

        string branchPath = REPO_PATH + "/refs/heads";

        for (const auto& entry : fs::directory_iterator(branchPath)) {

            if (entry.is_regular_file()) {
                branches.push_back(entry.path().filename().string());
            }

        }

        result["branches"] = branches;

        res.set_content(result.dump(4), "application/json");

    });
}

// --------------------------------------------------
// API 6: CREATE BRANCH
// --------------------------------------------------

void createBranchAPI(Server& server) {

    server.Post("/api/branch", [](const Request& req, Response& res) {

        if (!repositoryExists()) {

            res.status = 400;

            res.set_content(
                response("Repository not initialized", false).dump(),
                "application/json"
            );

            return;
        }

        json request;

        try {
            request = json::parse(req.body);
        }
        catch (...) {

            res.status = 400;

            res.set_content(
                response("Invalid JSON", false).dump(),
                "application/json"
            );

            return;
        }

        if (!request.contains("name") || !request["name"].is_string()) {

            res.status = 400;

            res.set_content(
                response("Branch name is required", false).dump(),
                "application/json"
            );

            return;
        }

        string name = request["name"];

        if (name.empty() || name == "." || name == ".." ||
            name.find('/') != string::npos ||
            name.find('\\') != string::npos ||
            name.find("..") != string::npos) {

            res.status = 400;

            res.set_content(
                response("Invalid branch name", false).dump(),
                "application/json"
            );

            return;
        }

        fs::path branchPath =
            fs::path(REPO_PATH) / "refs" / "heads" / name;

        if (fs::exists(branchPath)) {

            res.status = 409;

            res.set_content(
                response("Branch already exists", false).dump(),
                "application/json"
            );

            return;
        }

        ofstream branch(branchPath);

        branch.close();

        res.set_content(
            response("Branch created successfully").dump(),
            "application/json"
        );

    });
}

// --------------------------------------------------
// API 7: GET CURRENT BRANCH
// --------------------------------------------------

void currentBranchAPI(Server& server) {

    server.Get("/api/current-branch", [](const Request& req, Response& res) {

        if (!repositoryExists()) {

            res.status = 400;

            res.set_content(
                response("Repository not initialized", false).dump(),
                "application/json"
            );

            return;
        }

        ifstream head(REPO_PATH + "/HEAD");

        string line;

        getline(head, line);

        string prefix = "ref: refs/heads/";

        if (line.rfind(prefix, 0) != 0) {

            res.status = 500;

            res.set_content(
                response("Invalid HEAD reference", false).dump(),
                "application/json"
            );

            return;
        }

        string branch = line.substr(prefix.size());

        json result;

        result["success"] = true;
        result["current_branch"] = branch;

        res.set_content(result.dump(4), "application/json");

    });
}

// --------------------------------------------------
// MAIN SERVER
// --------------------------------------------------

int main() {

    Server server;

    statusAPI(server);
    initAPI(server);
    repositoryStatusAPI(server);
    addAPI(server);
    branchesAPI(server);
    createBranchAPI(server);
    currentBranchAPI(server);

    cout << "====================================\n";
    cout << "       VCS HTTP SERVER\n";
    cout << "====================================\n";

    cout << "Server running at:\n";
    cout << "http://localhost:8080\n";

    cout << "====================================\n";

    if (!server.listen("127.0.0.1", 8080)) {

        cerr << "Failed to start server!\n";

        return 1;
    }

    return 0;
}