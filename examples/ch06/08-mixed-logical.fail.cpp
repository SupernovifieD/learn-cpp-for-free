// expect-fail: mixed AND and OR need parentheses to show the intended grouping
// passes-without: -Werror
int main()
{
    bool hasPass{true};
    bool isStaff{false};
    bool isOwner{true};
    bool mayEnter{hasPass && isStaff || isOwner};
    return mayEnter ? 0 : 1;
}
