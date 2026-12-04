// expect-fail: a file-private static function is never used
// passes-without: -Werror
static int calculateCode()
{
    return 17;
}

int main()
{
    return 0;
}
