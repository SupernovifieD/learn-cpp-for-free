// expect-fail: outside a template, the discarded branch must be well-formed
int main()
{
    if constexpr (true)
    {
        return 0;
    }
    else
    {
        int parcelCount{"not a number"};
        return parcelCount;
    }
}
