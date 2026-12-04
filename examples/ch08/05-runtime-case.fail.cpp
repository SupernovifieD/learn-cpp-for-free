// expect-fail: a case label needs a constant expression
int main()
{
    int chosenDock{2};

    switch (2)
    {
        case chosenDock:
            return 0;
        default:
            return 1;
    }
}
