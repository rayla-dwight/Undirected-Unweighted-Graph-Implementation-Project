/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Final Project - Graphs
* Purpose: Source file for the functions module which hosts the
* functions used to test the Graph. All the testing functions
* are located here.
***********************************************************/

#include "functions.h"

/************************
Printing helper functions
************************/
void printTestHeader(const std::string& testName) {
    /*************************************************
    * Prints a formatted header for an individual test.
    *
    * @param testName : the name of the test being executed
    * @return na : na
    * @exception na : na
    * @note Provides clear visual separation between tests.
    *************************************************/
    std::cout << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << testName << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
}

void printSectionHeader(const std::string& sectionName) {
    /*************************************************
    * Prints a formatted header for a section of tests.
    *
    * @param sectionName : the name of the test section
    * @return na : na
    * @exception na : na
    * @note Used to group related tests together (e.g., LinkedList, HashTable).
    *************************************************/
    std::cout << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << sectionName << std::endl;
    std::cout << "==================================================" << std::endl;
}

void printTestResult(const std::string& testName, bool passed) {
    /*************************************************
    * Prints the result of a test as PASS or FAIL.
    *
    * @param testName : the name of the test being reported
    * @param passed : boolean indicating whether the test passed
    * @return na : na
    * @exception na : na
    * @note Keeps output concise and standardized for all tests.
    *************************************************/
    if (passed) {
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
    }
}

void printFailureDetail(const std::string& detail) {
    /*************************************************
    * Prints detailed information about a test failure.
    *
    * @param detail : a descriptive message explaining the failure
    * @return na : na
    * @exception na : na
    * @note Intended to be used immediately after a failed condition for clarity.
    *************************************************/
    std::cout << "       " << detail << std::endl;
}

void printVector(const std::vector<int>& values) {
    /*************************************************
    * Prints the contents of an integer vector.
    *
    * @param values : vector of integers to print
    * @return na : na
    * @exception na : na
    * @note Used for reporting traversal order during tests.
    *************************************************/
    std::cout << "{ ";

    for (int i = 0; i < static_cast<int>(values.size()); i++) {
        std::cout << values[i];

        if (i < static_cast<int>(values.size()) - 1) {
            std::cout << ", ";
        }
    }

    std::cout << " }";
}

/***********************
General helper functions
***********************/
bool vectorsMatch(const std::vector<int>& actual, const std::vector<int>& expected) {
    /*************************************************
    * Compares two integer vectors for exact equality.
    *
    * @param (vector<int> actual : vector produced by the Graph method
    * @param (vector<int>) expected : vector expected by the test
    * @return (bool) match : true if both vectors contain the same values in the same order
    * @exception na : na
    * @note Used primarily for BFS and DFS traversal validation.
    *************************************************/
    bool match = true;

    if (actual.size() != expected.size()) {
        match = false;
    } else {
        for (int i = 0; i < static_cast<int>(actual.size()) && match; i++) {
            if (actual[i] != expected[i]) {
                match = false;
            }
        }
    }

    return match;
}

bool vectorContains(const std::vector<int>& values, int target) {
    /*************************************************
    * Determines whether a vector contains a target integer.
    *
    * @param (vector<int> values : vector to search
    * @param (int) target : integer value to find
    * @return (bool) found : true if target exists in the vector
    * @exception na : na
    * @note Used by oracle helpers and randomized tests.
    *************************************************/
    bool found = false;

    for (int i = 0; i < static_cast<int>(values.size()) && !found; i++) {
        if (values[i] == target) {
            found = true;
        }
    }

    return found;
}