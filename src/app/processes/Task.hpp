#ifndef TASK_HPP
#define TASK_HPP

#include "../fileHandling/IO.hpp"
#include <sstream>
#include <algorithm>
using namespace std;

enum class Action
{
    ENCRYPT,
    DECRYPT
};

struct Task
{
    string filePath;
    fstream f_stream;
    Action action;

    Task(fstream &&stream, Action act, string filePath) //&& is rvalue reference, which is temporary value that can be moved rather than copied,
                                                        // used for efficient resource management->fstream cannot be copied but can be moved
        : f_stream(move(stream)), action(act), filePath(filePath)
    {
    }

    // convert task object to string
    string toString()
    {
        ostringstream oss;                                                             // like cout but instead of printing it builds a string
        oss << filePath << "," << (action == Action::ENCRYPT ? "ENCRYPT" : "DECRYPT"); // filePath + "," + action
        return oss.str();                                                              // converts stream → string
    }
    //take string and convert it back to task object
    static Task fromString(const string &taskData) //"C:/test/file.txt,ENCRYPT"
    {
        istringstream iss(taskData); // istringstream is for reading from a string
        string filePath;
        string actionStr;

        if (getline(iss, filePath, ',') && getline(iss, actionStr)) // split string by comma, first part is filePath, second part is actionStr
        {
            transform(actionStr.begin(), actionStr.end(), actionStr.begin(), ::toupper);

            Action action;
            if (actionStr == "ENCRYPT")
                action = Action::ENCRYPT;
            else if (actionStr == "DECRYPT")
                action = Action::DECRYPT;
            else
                throw runtime_error("Invalid action in task data");

            //////// A file stream is an object that lets your program read from or write to a file

            IO io(filePath);    //IO opens the file
            fstream f_stream = move(io.getFileStream());    //move() transfer ownership to f_stream

            if (f_stream.is_open())
            {
                return Task(move(f_stream), action, filePath);
            }
            else
            {
                throw runtime_error("Failed to open file: " + filePath);
            }
        }
        else
        {
            throw runtime_error("Invalid task data format");
        }
    }
};

#endif