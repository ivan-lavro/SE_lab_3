#include <iostream>
#include <limits>
#include <conio.h>
using namespace std;

// enter screen

int main() {
    cout << "==============================\n";
    cout << "     Function Calculator   \n";
    cout << "==============================\n";
    cout << "Press any key to start...\n";
    _getch();

    int choice; 

    // menu

    do {
        cout << " \n";
        cout << " \n";
        cout << "==============================\n";
        cout << "     Function Calculator   \n";
        cout << "==============================\n";
        cout << "1. Calculate function\n";
        cout << "2. Help\n";
        cout << "3. Exit\n";
        cout << "Select option: ";

        cin >> choice;
        if (cin.fail() || cin.peek() != '\n') {
            cout << " \n";
            cout << "===[Error] Invalid option.===\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // if input was not a number
        if (cin.fail()) {
            cout << "[Error] Invalid option.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // menu functions
        switch (choice) {
        case 1: {
            double a, b, step;
            int n;

            // --- inputs and checking ---
            cout << "==========================\n";
            cout << "Enter start of range (a): ";
            while (!(cin >> a)) {
                cout << "Error! Enter a number: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            cout << "Enter end of range (b > a): ";
            while (!(cin >> b) || b <= a) {
                cout << "Error! b must be greater than a: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            cout << "Enter step (must be greater than 0): ";
            while (!(cin >> step) || step <= 0) {
                cout << "Error! step must be greater than 0: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            cout << "Enter n (>4): ";
            while (!(cin >> n) || n <= 4) {
                cout << "Error! n must be greater than 4: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            // --- main function ---
            cout << "\n  x\t   y\n";
            cout << "-----------------\n";

            for (double x = a; x <= b; x += step) {
                double y;

                if (x < -1) {
                    double sum = 0;
                    for (int i = 0; i <= n - 4; i++) {
                        sum += (i + x * x);
                    }
                    y = sum - 3 * x * x * x;
                }
                else {
                    double product = 1;
                    for (int j = 1; j <= n; j++) {
                        double innerSum = 0;
                        for (int i = 1; i <= n - 4; i++) {
                            innerSum += (2 * i + (i - 4.0) / (8.0 + j * j));
                        }
                        product *= innerSum;
                    }
                    y = 6 - product;
                }

                cout << x << "\t" << y << "\n";
            }
            break;
        }

        case 2:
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
            break;

        case 3:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "[Error] Invalid option.\n";
            break;
        }

    } while (choice != 3);

    return 0;
}
//test 0.1
//test 0.2
//test 0.3