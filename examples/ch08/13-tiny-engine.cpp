#include <iostream>

int nextState(int state)
{
    return (state * 3 + 1) % 7;
}

int main()
{
    int state{1};

    for (int step{1}; step <= 10; ++step)
    {
        state = nextState(state);
        std::cout << step << ' ' << state << '\n';
    }
}
