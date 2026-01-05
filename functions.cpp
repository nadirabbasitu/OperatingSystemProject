#include "functions.h"

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void writeBlock(const string &data, int id) {
    string filename = "hist" + to_string(id) + ".txt";

    // Step 1: Count frequency of each ASCII character
    int freq[256] = {0};
    for (size_t i = 0; i < data.size(); i++) {
        unsigned char ch = data[i];
        freq[ch]++;
    }

    // Step 2: Find printable characters and sort them by frequency
    // We'll store chars and their counts in two arrays
    char chars[256];
    int counts[256];
    int n = 0;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0 && isprint(i)) { // only printable
            chars[n] = char(i);
            counts[n] = freq[i];
            n++;
        }
    }

    // Simple bubble sort in descending order of counts
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (counts[j] < counts[j+1]) {
                // swap counts
                int tempCount = counts[j];
                counts[j] = counts[j+1];
                counts[j+1] = tempCount;

                // swap chars correspondingly
                char tempChar = chars[j];
                chars[j] = chars[j+1];
                chars[j+1] = tempChar;
            }
        }
    }

    // Step 3: Write to file in format char,count;char,count;...
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Thread " << id << " cannot open file " << filename << endl;
        return;
    }

    for (int i = 0; i < n; i++) {
        if (i > 0) out << ";";
        out << chars[i] << "," << counts[i];
    }

    out.close();

    cout << "Thread " << id << " wrote " << filename 
         << " with " << data.size() << " characters." << endl;
}


string readFile(const string &filename) {
    ifstream in(filename);
    if (!in) { cout << "Cannot open file\n"; return ""; }
    string content((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();
    return content;
}

void startThreads(const string &content, int numThreads, thread threads[]) {
    int totalSize = content.size();
    int blockSize = totalSize / numThreads;

    for (int i = 0; i < numThreads; i++) {
        int start = i * blockSize;
        int end = (i == numThreads - 1) ? totalSize : start + blockSize;
        string block = content.substr(start, end - start);
        cout<<block<<endl;
        threads[i] = thread(writeBlock, block, i+1);
    }
}

void joinThreads(thread threads[], int numThreads) {
    for (int i = 0; i < numThreads; i++) threads[i].join();
}

void combineFiles(int numThreads, const string &finalFile) {
    ofstream out(finalFile);
    for (int i = 0; i < numThreads; i++) {
        ifstream in("hist" + to_string(i+1) + ".txt");
        out << in.rdbuf();
        in.close();
    }
    out.close();
}