#include "IO.hpp"
#include <sstream>

class ReadEnv
{

public:
    string getenv() // returns the content of .env file as string
    {
        string env_path = ".env";

        IO io(env_path);
        fstream f_stream = io.getFileStream();

        stringstream buffer;
        buffer << f_stream.rdbuf(); // rdbuf reads the entire file and stores it in the buffer

        string content = buffer.str(); // convert to string
        return content;
    }
};