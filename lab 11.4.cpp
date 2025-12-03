#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

void CreateFile(const char* fname) {
    ofstream fout(fname);
    if (!fout.is_open()) {
        cout << "Cannot open file for writing!\n";
        return;
    }

    string line;
    char ch;
    do {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a line: ";
        getline(cin, line);
        fout << line << endl;
        cout << "Add another line? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');

    fout.close();
}

void PrintFile(const char* fname) {
    ifstream fin(fname);
    if (!fin.is_open()) {
        cout << "Cannot open file for reading!\n";
        return;
    }

    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }

    fin.close();
}

// Функція обробляє рядок: вставляє номер на початок і довжину в кінець
string ProcessLine(const string& line, int lineNumber) {
    return to_string(lineNumber) + " " + line + " " + to_string(line.length());
}

// Функція переписує файл F у файл H з обробкою рядків
void CopyFileWithLineInfo(const char* fName, const char* hName) {
    ifstream fin(fName);
    ofstream fout(hName);

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Cannot open files!\n";
        return;
    }

    string line;
    int lineNumber = 1;
    while (getline(fin, line)) {
        string processedLine = ProcessLine(line, lineNumber);
        fout << processedLine << endl;
        lineNumber++;
    }

    fin.close();
    fout.close();
}

// Меню
void ShowMenu() {
    cout << "\n--- Menu ---\n";
    cout << "1. Create file F\n";
    cout << "2. View file F\n";
    cout << "3. Copy file F to H with line info\n";
    cout << "4. View file H\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main() {
    char fName[100], hName[100];
    cout << "Enter source file name (F): ";
    cin >> fName;
    cout << "Enter target file name (H): ";
    cin >> hName;

    int choice;
    do {
        ShowMenu();
        while (!(cin >> choice)) {
            cout << "Invalid input. Enter number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
        case 1:
            CreateFile(fName);
            break;
        case 2:
            PrintFile(fName);
            break;
        case 3:
            CopyFileWithLineInfo(fName, hName);
            cout << "File copied with line info.\n";
            break;
        case 4:
            PrintFile(hName);
            break;
        case 0:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
