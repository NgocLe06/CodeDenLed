#include <iostream>
#include <conio.h>

using namespace std;

int Add(int a, int b)
{
    return a + b;
}

int Sub(int a, int b)
{
    return a - b;
}

int Mult(int a, int b)
{
    return a * b;
}

int main()
{
    int a, b, Result;
    char key;

    // Khai báo con trỏ hàm
    int (*CalcFunctionPtr)(int, int) = NULL;

    cout << "Enter two integer values: ";
    cin >> a >> b;

    cout << "Press '+', '-' or '*' key: ";
    key = getch();   // đọc phím không cần Enter
    cout << key << endl;

    switch (key)
    {
    case '+':
        CalcFunctionPtr = Add;
        break;
    case '-':
        CalcFunctionPtr = Sub;
        break;
    case '*':
        CalcFunctionPtr = Mult;
        break;
    default:
        cout << "Invalid operator!" << endl;
        return 0;
    }

    Result = CalcFunctionPtr(a, b);
    cout << "The result is: " << Result << endl;

    return 0;
}
