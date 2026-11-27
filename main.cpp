#include <iostream>
#include "./include/refs.h"
#include "./include/checkout.h"
#include "./include/restore.h"

using namespace std;

int main() {

    try {

        // Create Refs object
        Refs refs;

        // Initialize references
        cout << "\n--- Initializing References ---\n";

        refs.init();


        // Check current branch
        cout << "\nCurrent Branch: "
             << refs.getCurrentBranch() << endl;


        // Create first commit reference
        cout << "\n--- Updating HEAD ---\n";

        refs.updateHead("AAA111");


        // Create another branch
        cout << "\n--- Creating Feature Branch ---\n";

        refs.createBranch("feature");


        // Display available branches
        cout << "\n--- Available Branches ---\n";

        refs.listBranches();


        // Create Checkout object
        Checkout checkout(refs);


        // Display current state
        checkout.showCurrentState();


        // Switch to feature branch
        cout << "\n--- Checkout Feature Branch ---\n";

        checkout.checkoutBranch("feature");


        // Switch back to main
        cout << "\n--- Checkout Main Branch ---\n";

        checkout.checkoutBranch("main");

    }

    catch (const exception& e) {

        cerr << "Error: " << e.what() << endl;

        return 1;
    }


    try {

        Restore restore(".");

        // Example file contents
        vector<pair<string, string>> files = {

            {"sample.txt", "This is the restored sample file."},

            {"src/example.txt", "This file is restored inside src."},

            {"docs/readme.txt", "This is a restored documentation file."}

        };

        cout << "\n--- Restoring Files ---\n";

        restore.restoreFiles(files);


        cout << "\n--- Restoring Single File ---\n";

        restore.restoreFile(
            "test.txt",
            "Hello from Groot!"
        );


        cout << "\n--- Deleting File ---\n";

        restore.deleteFile("test.txt");

    }

    catch (const exception& e) {

        cerr << "Error: " << e.what() << endl;

        return 1;

    }

    return 0;
}