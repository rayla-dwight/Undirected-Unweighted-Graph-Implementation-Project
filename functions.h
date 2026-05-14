/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Final Project - Graphs
* Purpose: Header file for the functions module which hosts the
* functions used to test the Graph. All directives for the
* testing functions are located here.
***********************************************************/

#ifndef GRAPH_TEST_FUNCTIONS_H
#define GRAPH_TEST_FUNCTIONS_H

#include "graph.h"
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <random>

/**************
Print functions
**************/
void printTestHeader(const std::string& testName);
void printSectionHeader(const std::string& sectionName);
void printTestResult(const std::string& testName, bool passed);
void printFailureDetail(const std::string& detail);

/************************
Graph test functions
************************/

/****************
Full test runner
****************/
void runAllTests();

#endif //GRAPH_TEST_FUNCTIONS_H