#include <iostream>
#include <string>

using namespace std;

int main() {
    int N;

    // Vvedennya kilkosti studentiv
    while (true) {
        cout << "Enter number of students (1-30): ";

        if (!(cin >> N)) {
            if (cin.eof()) {
                cout << "Pomulka: incomplete input!" << endl;
                return 1;
            }

            cout << "Pomulka, Vvedit chislo vid 1 do 30!!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (N >= 1 && N <= 30) {
            break;
        }

        cout << "Pomulka, Vvedit chislo vid 1 do 30!!" << endl;
    }

    // Zminni dlya statistiki
    int sum = 0;
    int min, max;
    int minNumber = 0;
    int maxNumber = 0;
    int count = 0;
    int firstMatch = 0;

    for (int i = 1; i <= N; i++) {
        int assignment, exam, total;
        string status;

        cout << "\nStudent #" << i << endl;

        // Vvedennya assignment
        while (true) {
            cout << "Enter assignment (0-40): ";

            if (!(cin >> assignment)) {
                if (cin.eof()) {
                    cout << "Pomulka: incomplete input!" << endl;
                    return 1;
                }

                cout << "Pomulka, Vvedit chislo vid 0 do 40!!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            if (assignment >= 0 && assignment <= 40) {
                break;
            }

            cout << "Pomulka, Vvedit chislo vid 0 do 40!!" << endl;
        }

        // Vvedennya exam
        while (true) {
            cout << "Enter exam (0-60): ";

            if (!(cin >> exam)) {
                if (cin.eof()) {
                    cout << "Pomulka: incomplete input!" << endl;
                    return 1;
                }

                cout << "Pomulka, Vvedit chislo vid 0 do 60!!" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            if (exam >= 0 && exam <= 60) {
                break;
            }

            cout << "Pomulka, Vvedit chislo vid 0 do 60!!" << endl;
        }

        // Rozrakhunok zagalnoyi sumy
        total = assignment + exam;

        // Vyznachennya statusu
        if (assignment < 20 || exam < 30) {
            status = "potribne povtorne opracyuvannya komponenta";
        }
        else if (total >= 60) {
            status = "pidsumkovu umovu vykonano";
        }
        else {
            status = "zagalnoyi sumy nedostatno";
        }

        // Umova poshuku
        if (assignment >= 20 && exam >= 30 && total >= 60) {
            count++;

            if (firstMatch == 0) {
                firstMatch = i;
            }
        }

        // Onovlennya sumy
        sum += total;

        // Initsializatsiya min i max pershym zapisom
        if (i == 1) {
            min = total;
            max = total;
            minNumber = i;
            maxNumber = i;
        }
        else {
            if (total < min) {
                min = total;
                minNumber = i;
            }

            if (total > max) {
                max = total;
                maxNumber = i;
            }
        }

        // Vyvedennya rezultatu studenta
        cout << "Assignment: " << assignment << endl;
        cout << "Exam: " << exam << endl;
        cout << "Total: " << total << " baliv" << endl;
        cout << "Status: " << status << endl;
    }

    // Obchyslennya serednogo balu
    double average = static_cast<double>(sum) / N;

    // Pidsumkova statystyka
    cout << "\n===== RESULTS =====" << endl;
    cout << "Number of students: " << N << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << average << endl;
    cout << "Minimum: " << min
        << " (record #" << minNumber << ")" << endl;
    cout << "Maximum: " << max
        << " (record #" << maxNumber << ")" << endl;
    cout << "Count: " << count << endl;
    cout << "First match: " << firstMatch << endl;

    return 0;
}