#include <iostream>
#include <limits>
#include <stdexcept>
#include <conio.h>
using namespace std;


double inputDouble(const char* text)
{
    double value;

    cout << text;

    while (!(cin >> value))
    {
        cout << "[Error] Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << text;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

int inputInt(const char* text)
{
    int value;

    cout << text;

    while (!(cin >> value))
    {
        cout << "[Error] Enter an integer: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << text;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}


void checkN(int n)
{
    if (n <= 4)
        throw invalid_argument("n must be > 4");
}


void checkRange(double a, double b, double step)
{
    if (b <= a) throw invalid_argument("b must be > a");
    if (step <= 0) throw invalid_argument("step must be > 0");
}


double calculateExpression(double x, int n)
{
    checkN(n);

    if (x < -1)
    {
        double sum = 0;
        for (int i = 0; i <= n - 4; i++)
            sum += (i + x * x);

        return sum - 3 * x * x * x;
    }
    else
    {
        double product = 1;
        for (int j = 1; j <= n; j++)
        {
            double innerSum = 0;
            for (int i = 1; i <= n - 4; i++)
                innerSum += (2 * i + (i - 4.0) / (8.0 + j * j));

            product *= innerSum;
        }
        return 6 - product;
    }
}


void calculateRange(double a, double b, double step, int n)
{
    checkRange(a, b, step);
    checkN(n);

    cout << "\n  x\t   y\n";
    cout << "---------------------\n";

    for (double x = a; x <= b; x += step)
    {
        double y = calculateExpression(x, n);
        cout << x << "\t" << y << "\n";
    }
}

int main()
{
    cout << "==============================\n";
    cout << "     Function Calculator      \n";
    cout << "==============================\n";
    cout << "Press any key to start...\n";
    _getch();

    int choice;

    do
    {
        cout << "\n==============================\n";
        cout << "1. Calculate function\n";
        cout << "2. Help\n";
        cout << "3. Exit\n";
        cout << "Select option: ";

        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[Error] Invalid option.\n";
            continue;
        }

        if (choice == 1)
        {
            try
            {
                double a = inputDouble("Enter start of range (a): ");

                double b;
                do {
                    b = inputDouble("Enter end of range (b > a): ");
                    if (b <= a) cout << "[Error] b must be greater than a.\n";
                } while (b <= a);

                double step;
                do {
                    step = inputDouble("Enter step (>0): ");
                    if (step <= 0) cout << "[Error] step must be greater than 0.\n";
                } while (step <= 0);

                int n;
                do {
                    n = inputInt("Enter n (>4): ");
                    if (n <= 4) cout << "[Error] n must be > 4.\n";
                } while (n <= 4);

                calculateRange(a, b, step, n);
            }
            catch (exception& e)
            {
                cout << "[Exception] " << e.what() << "\n";
            }
        }
        else if (choice == 2)
        {
            cout << "\n===================== Help ===============================\n";
            cout << "This program calculates a piecewise function y(x, n):\n\n";
            cout << "If x < -1:\n";
            cout << "   y = SUM(i = 0 to n-4) of (i + x^2) - 3 * x^3\n\n";
            cout << "If x >= -1:\n";
            cout << "   y = 6 - PRODUCT(j = 1 to n) of [ SUM(i = 1 to n-4) of (2*i + (i - 4)/(8 + j^2)) ]\n\n";
            cout << "Where:\n";
            cout << "   - a, b : range of x values\n";
            cout << "   - step : increment for x (>0)\n";
            cout << "   - n : must be greater than 4\n";
            cout << "============================================================\n\n";
        }
        else if (choice == 3)
        {
            cout << "Exiting...\n";
        }
        else
        {
            cout << "[Error] Invalid option.\n";
        }

    } while (choice != 3);

    return 0;
}
//test