// expect-fail: logical NOT is applied before the equality comparison
// passes-without: -Werror
int main()
{
    int left{1};
    int right{0};
    bool different{!left == right};
    return different ? 0 : 1;
}
