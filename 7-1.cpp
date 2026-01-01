#include <iostream>
using namespace std;

// Hàm cộng
int Add(int a, int b)
{
    return a + b;
}

// Hàm trừ
int Sub(int a, int b)
{
    return a - b;
}

int main()
{
    int a, b, Result;
    char key;

    // Con trỏ hàm
    int (*CalcFunctionPtr)(int, int) = nullptr;

    cout << "Enter two integer values: ";
    cin >> a >> b;

    cout << "Press + or - key: ";
    cin >> key;

    switch (key)
    {
    case '+':
        CalcFunctionPtr = Add;
        break;
    case '-':
        CalcFunctionPtr = Sub;
        break;
    default:
        cout << "Invalid operator!" << endl;
        return 0;
    }

    Result = CalcFunctionPtr(a, b);
    cout << "The result is: " << Result << endl;

    return 0;
}
