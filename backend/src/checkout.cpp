#include <iostream>
#include <stdexcept>
#include "../include/checkout.h"

using namespace std;

// Constructor
Checkout::Checkout(Refs& refs) : refs(refs) {
}


// Switch branch
void Checkout::checkoutBranch(const string& branchName) {

    cout << "\nChecking out branch: "
         << branchName << endl;

    // Check whether branch exists
    if (!refs.branchExists(branchName)) {

        cout << "Error: Branch does not exist!"
             << endl;

        return;
    }

    // Switch HEAD to selected branch
    refs.switchBranch(branchName);

    cout << "Successfully switched to branch: "
         << branchName << endl;

    // Display updated state
    showCurrentState();
}


// Display current branch and commit
void Checkout::showCurrentState() {

    cout << "\n------ Current Repository State ------"
         << endl;

    cout << "Current Branch: "
         << refs.getCurrentBranch() << endl;

    cout << "Current Commit: "
         << refs.getHeadCommit() << endl;

    cout << "--------------------------------------"
         << endl;
}