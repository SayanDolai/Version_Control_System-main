#ifndef CHECKOUT_H
#define CHECKOUT_H

#include <string>
#include "refs.h"

class Checkout {

private:
    Refs& refs;

public:
    // Constructor
    Checkout(Refs& refs);

    // Switch to another branch
    void checkoutBranch(const std::string& branchName);

    // Display current branch and commit
    void showCurrentState();
};

#endif