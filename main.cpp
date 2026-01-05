#include "functions.h"

int main(int argc, char *argv[]) {
    if (argc != 3) { cout << "Usage: ./program input.txt threads\n"; return 1; }
    int numThreads = stoi(argv[2]);
    thread *threads = new thread[numThreads];

    string content = readFile(argv[1]);
    startThreads(content, numThreads, threads);
    joinThreads(threads, numThreads);
    combineFiles(numThreads, "hist.txt");

    delete[] threads;
    cout << "Done!\n";
    return 0;
}

/*
Main Thread:
  ├─ readFile()
  ├─ startThreads()
        ├─ Thread 1: writeBlock()
        ├─ Thread 2: writeBlock()
        └─ Thread 3: writeBlock()
  ├─ joinThreads()  <-- waits here until all threads finish
  └─ combineFiles()
*/