#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// [ДОДАНО В ЛР4] Структура для збереження статистичних підсумків на інтервалі
struct IntervalStats {
    int count = 0;
    double minY = 0.0;
    double maxY = 0.0;
    double avgY = 0.0;
};

// [ЗБЕРЕЖЕНО З ЛР3] Перевірка коректності введення
void checkValidInput() {
    if (cin.fail()) {
        throw "Incorrect input";
    }
}

// [ЗБЕРЕЖЕНО З ЛР3] Перевірка параметра n (n >= 2)
void checkValidParams(int n) {
    if (n < 2) {
        throw "Input correct data: n must be >= 2";
    }
}

// [ЗБЕРЕЖЕНО З ЛР3] Перевірка коректності інтервалу [a, b] та кроку h
void checkValidInterval(double a, double b, double h) {
    if (h <= 0.0 || a > b) {
        throw "Invalid interval or step";
    }
}

// [ЗБЕРЕЖЕНО З ЛР3] Обчислення функції y(n, x) для варіанта 13
double calculate(int n, double x) {
    if (x <= 0.0) {
        double p = 1.0;
        for (int i = 0; i <= n - 1; ++i) {
            p *= (static_cast<double>(i) * i * i + i);
        }
        return (p == 0.0) ? 0.0 : p;
    } else {
        double sum = 0.0;
        for (int i = 0; i <= n - 1; ++i) {
            for (int j = 0; j <= n - 1; ++j) {
                if (i + j == 0) {
                    continue;
                }
                sum += x / (i + j);
            }
        }
        return sum;
    }
}

// [ДОДАНО В ЛР4] Форматування одного рядка результату у вигляді string
string formatResultRow(int index, double x, double y) {
    ostringstream oss;
    oss << "| " << setw(3) << index
        << " | " << fixed << setprecision(4) << setw(10) << x
        << " | " << fixed << setprecision(4) << setw(14) << y
        << " |";
    return oss.str();
}

// [ДОДАНО В ЛР4] Табулювання функції на інтервалі з накопиченням статистики
void tabulateFunction(int n, double a, double b, double h,
                      vector<string>& rows, IntervalStats& stats) {
    rows.clear();
    stats = IntervalStats{};

    double sumY = 0.0;
    double minVal = numeric_limits<double>::infinity();
    double maxVal = -numeric_limits<double>::infinity();

    int k = 0;
    for (double x = a; x <= b + 1e-9; x = a + (++k) * h) {
        if (fabs(x) < 1e-12) {
            x = 0.0;
        }
        double y = calculate(n, x);
        rows.push_back(formatResultRow(stats.count + 1, x, y));
        if (y < minVal) minVal = y;
        if (y > maxVal) maxVal = y;
        sumY += y;
        ++stats.count;
    }

    if (stats.count > 0) {
        stats.minY = minVal;
        stats.maxY = maxVal;
        stats.avgY = sumY / stats.count;
    }
}

// [ДОДАНО В ЛР4] Зчитування вхідних параметрів (n a b h) з текстового файлу
void readParamsFromFile(const string& filename, int& n, double& a, double& b, double& h) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        throw "Error: cannot open input file";
    }
    if (!(fin >> n >> a >> b >> h)) {
        throw "Error: invalid file format (expected: n a b h)";
    }
    checkValidParams(n);
    checkValidInterval(a, b, h);
}

// [ДОДАНО В ЛР4] Збереження повного звіту (рядки таблиці + статистика) у файл
void saveReportToFile(const string& filename, int n, double a, double b, double h,
                      const vector<string>& rows, const IntervalStats& stats) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        throw "Error: cannot open report file for writing";
    }
    fout << "=== Legacy Function Solver Report (Variant 13) ===" << endl;
    fout << "Parameters: n = " << n
         << ", interval = [" << a << "; " << b << "]"
         << ", step h = " << h << endl;
    fout << "+-----+------------+----------------+" << endl;
    fout << "|  #  |     x      |       y        |" << endl;
    fout << "+-----+------------+----------------+" << endl;
    for (const string& row : rows) {
        fout << row << endl;
    }
    fout << "+-----+------------+----------------+" << endl;
    fout << fixed << setprecision(4);
    fout << "Statistics: count = " << stats.count
         << ", min = " << stats.minY
         << ", max = " << stats.maxY
         << ", avg = " << stats.avgY << endl;
}

// [ЗМІНЕНО В ЛР4] Розширена функція main: вибір джерела вхідних даних,
// пакетне табулювання, статистика та опціональне збереження звіту у файл
int main() {
    int n = 0;
    double a = 0.0, b = 0.0, h = 0.0;

    try {
        cout << "=== Lab 5 (v2.0): Legacy Function Solver (Variant 13) ===" << endl;
        cout << "Select input source (1 - keyboard, 2 - file): ";
        int mode = 0;
        cin >> mode;
        checkValidInput();

        if (mode == 1) {
            cout << "Input n >= 2, n = ";
            cin >> n;
            checkValidInput();
            checkValidParams(n);

            cout << "Input interval start a = ";
            cin >> a;
            checkValidInput();

            cout << "Input interval end b = ";
            cin >> b;
            checkValidInput();

            cout << "Input step h > 0, h = ";
            cin >> h;
            checkValidInput();
            checkValidInterval(a, b, h);
        } else if (mode == 2) {
            string inputFile;
            cout << "Input filename: ";
            cin >> inputFile;
            checkValidInput();
            readParamsFromFile(inputFile, n, a, b, h);
            cout << "Loaded from '" << inputFile << "': n=" << n
                 << ", a=" << a << ", b=" << b << ", h=" << h << endl;
        } else {
            throw "Invalid input source mode";
        }

        vector<string> rows;
        IntervalStats stats;
        tabulateFunction(n, a, b, h, rows, stats);

        cout << endl;
        cout << "+-----+------------+----------------+" << endl;
        cout << "|  #  |     x      |       y        |" << endl;
        cout << "+-----+------------+----------------+" << endl;
        for (const string& row : rows) {
            cout << row << endl;
        }
        cout << "+-----+------------+----------------+" << endl;
        cout << fixed << setprecision(4);
        cout << "Statistics: count = " << stats.count
             << ", min = " << stats.minY
             << ", max = " << stats.maxY
             << ", avg = " << stats.avgY << endl;

        int saveChoice = 0;
        cout << "Save report to file? (1 - yes, 0 - no): ";
        cin >> saveChoice;
        checkValidInput();

        if (saveChoice == 1) {
            string outFile = "report.txt";
            cout << "Output report filename: ";
            cin >> outFile;
            checkValidInput();
            saveReportToFile(outFile, n, a, b, h, rows, stats);
            cout << "Report saved to file: " << outFile << endl;
        }
    } catch (const char* ex) {
        cout << ex << endl;
        return -1;
    } catch (...) {
        cout << "Unknown error" << endl;
        return -2;
    }

    return 0;
}
