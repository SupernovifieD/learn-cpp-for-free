// expect-fail: two source files define the same externally linked variable
extern int g_status;

int main()
{
    return g_status;
}
