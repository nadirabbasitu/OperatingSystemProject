#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <iostream>
using namespace std;
#include <fstream>
#include <thread>
#include <string>

void writeBlock(const string &data, int id);
string readFile(const string &filename);
void startThreads(const string &content, int numThreads, thread threads[]);
void joinThreads(thread threads[], int numThreads);
void combineFiles(int numThreads, const string &finalFile);

#endif