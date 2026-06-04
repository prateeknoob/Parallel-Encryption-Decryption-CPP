#include <iostream>
#include <filesystem>
#include "./src/app/processes/ProcessManagement.hpp"
#include "./src/app/processes/Task.hpp"
#include "./src/app/fileHandling/IO.hpp"
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;
namespace fs = filesystem;

int main(int argc, char *argv[])
{
    string directory;
    string action;

    cout << "Enter the directory path: " << endl;
    getline(cin, directory);

    cout << "Enter the action (ENCRYPT/DECRYPT): " << endl;
    getline(cin, action);

    transform(action.begin(), action.end(), action.begin(), ::toupper);

    if (action != "ENCRYPT" && action != "DECRYPT")
    {
        cout << "Invalid action. Please enter ENCRYPT or DECRYPT.\n";
        return 1;
    }

    try
    {
        if (fs::exists(directory) && fs::is_directory(directory)) // ensure path exists and is a directory
        {
            unsigned int threads = thread::hardware_concurrency(); // no of CPU cores available
            if (threads == 0)
                threads = 4; // if fails to detect, default to 4 threads

            cout << "\nUsing " << threads << " threads\n";

            auto start = chrono::high_resolution_clock::now(); // start timer
            int fileCount = 0;

            { //{} is used for correct time benchmaking, otherwise the benchmark time will be wrong
                ProcessManagement processManagement(threads);

                for (const auto &entry : fs::recursive_directory_iterator(directory)) // checks all the files and subfolders
                {
                    if (entry.is_regular_file()) // skips folders and other non-file entries
                    {
                        fileCount++;

                        string filePath = entry.path().string(); // filepath in string
                        IO io(filePath);                         // IO is helper class which opens a file and provides access to its file stream,
                                                                 // so instead of opening file stream directly in Task, we use IO class to handle file opening and closing

                        fstream f_stream = move(io.getFileStream()); // moves the file out of io object
                        // fstream is an object that creates a connection to files on disk
                        if (f_stream.is_open())
                        {
                            Action taskAction = (action == "ENCRYPT" ? Action::ENCRYPT : Action::DECRYPT); // decide the action
                            auto task = make_unique<Task>(move(f_stream), taskAction, filePath);           // create task by using actual file, action and file path
                            // make_unique creates object on heap and return a unique pointer
                            // Ownership Flow Now-> f_stream → moved → Task
                            processManagement.submitToQueue(move(task)); // task is moves to queue and ownership is transferred to ProcessManagement
                        }
                        else
                        {
                            cout << "Unable to open the file: " << filePath << endl;
                        }
                    }
                }
            }
            auto end = chrono::high_resolution_clock::now(); // end timer
            chrono::duration<double> duration = end - start; // calculate duration

            cout << "\n===== Benchmark =====\n";
            cout << "Total files processed: " << fileCount << endl;
            cout << "Total time taken: " << duration.count() << " seconds\n";
        }
        else
        {
            cout << "Invalid directory path" << endl;
        }
    }
    catch (const fs::filesystem_error &ex)
    {
        cout << "Filesystem error: " << ex.what() << endl; // ex.what() returns human readable error message
    }

    return 0;
}