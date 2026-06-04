#include "Cryption.hpp"
#include "../processes/Task.hpp"
#include "../fileHandling/ReadEnv.cpp"
#include <algorithm>
#include <ctime>
#include <iomanip>
using namespace std;

int executeCryption(const string &taskData)
{
    Task task = Task::fromString(taskData); // convert string back to task object

    ReadEnv env;
    string envKey = env.getenv();
    int key = stoi(envKey);

    char ch;
    int i = 0;

    while (task.f_stream.get(ch)) // read file char by char
    {
        ch = ch ^ ((key + i) % 256);
        task.f_stream.seekp(-1, ios::cur); // move pointer back to overwrite the character
        task.f_stream.put(ch);
        i++;
    }

    task.f_stream.close();
    return 0;
}