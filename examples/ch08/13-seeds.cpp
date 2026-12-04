#include <iostream>

int nextState(int state)
{
    return (state * 3 + 1) % 7;
}

void printStart(int run, int seed)
{
    int state{nextState(seed)};
    std::cout << run << ' ' << state;

    state = nextState(state);
    std::cout << ' ' << state << '\n';
}

int main()
{
    printStart(1, 1);
    printStart(2, 1);
    printStart(3, 2);
}
