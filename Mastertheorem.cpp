#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
using namespace std;

class MasterTheorem {
private:
    int a, b;
    double k;
    string fnType;

public:
    void input() {
        cout << "\nEnter value of a (subproblems): ";
        cin >> a;

        cout << "Enter value of b (division factor): ";
        cin >> b;

        cout << "\nSelect f(n) type:\n";
        cout << "1. n^k\n";
        cout << "2. n^k * log n\n";
        cout << "3. constant (1)\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                fnType = "n^k";
                cout << "Enter value of k: ";
                cin >> k;
                break;
            case 2:
                fnType = "n^k log n";
                cout << "Enter value of k: ";
                cin >> k;
                break;
            case 3:
                fnType = "1";
                k = 0;
                break;
            default:
                cout << "Invalid choice! Default n^1 selected.\n";
                fnType = "n^k";
                k = 1;
        }
    }

    void solve() {
        if (a <= 0 || b <= 1) {
            cout << "\nInvalid input!\n";
            return;
        }

        double logba = log(a) / log(b);

        cout << "\n===== SOLUTION =====\n";
        cout << "T(n) = " << a << "T(n/" << b << ") + f(n)\n";

        cout << "\nlog_" << b << "(" << a << ") = " << logba << endl;

        if (fnType == "1") {
            cout << "\nf(n) = O(1)\n";
        } else {
            cout << "f(n) = O(n^" << k << ")\n";
        }

        cout << "\n--- Comparing ---\n";

        if (k < logba) {
            cout << "Case 1: f(n) is smaller\n";
            cout << "T(n) = T(n^" << logba << ")\n";
        }
        else if (fabs(k - logba) < 0.0001) {
            cout << "Case 2: f(n) is equal\n";
            if (fnType == "n^k log n") {
                cout << "T(n) = T(n^" << k << " log^2 n)\n";
            } else {
                cout << "T(n) = T(n^" << k << " log n)\n";
            }
        }
        else {
            cout << "Case 3: f(n) is larger\n";
            cout << "T(n) = T(n^" << k << ")\n";
        }
    }

    void saveToFile() {
        ofstream file("results.txt", ios::app);

        double logba = log(a) / log(b);

        file << "\nT(n) = " << a << "T(n/" << b << ") + f(n)\n";
        file << "log_" << b << "(" << a << ") = " << logba << endl;

        if (k < logba) {
            file << "Result: Theta(n^" << logba << ")\n";
        }
        else if (fabs(k - logba) < 0.0001) {
            file << "Result: Theta(n^" << k << " log n)\n";
        }
        else {
            file << "Result: Theta(n^" << k << ")\n";
        }

        file.close();
        cout << "\nSaved to results.txt\n";
    }
};

// Menu system
void menu() {
    cout << "\n====== MASTER THEOREM PROJECT ======\n";
    cout << "1. Solve Recurrence\n";
    cout << "2. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    int choice;

    do {
        menu();
        cin >> choice;

        switch (choice) {
            case 1: {
                MasterTheorem mt;
                mt.input();
                mt.solve();
                mt.saveToFile();
                break;
            }
            case 2:
                cout << "\nExiting...\n";
                break;
            default:
                cout << "\nInvalid choice!\n";
        }

    } while (choice != 2);

    return 0;
}
