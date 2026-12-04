// expect-fail: a switch condition cannot have type std::string
#include <string>

int main()
{
    std::string command{"print"};

    switch (command)
    {
        default:
            return 0;
    }
}
