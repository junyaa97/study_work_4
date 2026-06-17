#include "spisok.h"
#include <iostream>
#include <string>
#include <vector>
#include <clocale>
#include <cstdlib>

using namespace std;

void PrintFoundStudents(const spisok& students) {
    cout << "\n FOUND STUDENTS \n";
    cout << students;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, ".UTF-8");
    system("chcp 65001 > nul");

    if (argc < 2) {
        cout << "Error: input file name is not specified.\n";
        cout << "Example: program.exe data.txt\n";
        return 1;
    }

    string inputFileName = argv[1];
    spisok studentsList;

    if (!studentsList.LoadFromFile(inputFileName)) {
        cout << "File open error: " << inputFileName << '\n';
        return 1;
    }

    cout << " INITIAL LIST \n";
    cout << studentsList << endl;

    string dateForSearch;
    cout << "\n SEARCH BY DATE \n";
    cout << "Enter date (DD.MM.YYYY): ";
    cin >> dateForSearch;

    spisok foundStudents = studentsList.FindByDate(dateForSearch);
    PrintFoundStudents(foundStudents);

    string groupForCalc;
    cout << "\n COUNT STUDENTS WITH MARK 3 \n";
    cout << "Enter group: ";
    cin >> groupForCalc;

    int count = studentsList.CountSatisfactoryByGroup(groupForCalc);

    cout << "\n RESULT \n";
    cout << "Students in group " << groupForCalc
        << " with at least one mark 3: "
        << count << '\n';

    cout << "\n ADD STUDENTS \n";
    studentsList.AddNToEnd();

    cout << "\n LIST AFTER ADD \n";
    cout << studentsList << endl;

    cout << " DELETE FIRST \n";
    if (studentsList.DeleteFirst()) {
        cout << "First node deleted.\n";
    }
    else {
        cout << "List is empty.\n";
    }

    cout << "\n LIST AFTER DELETE \n";
    cout << studentsList << endl;

    spisok copyList(studentsList);
    cout << "\n COPY CONSTRUCTOR \n";
    cout << copyList << endl;

    spisok assignedList;
    assignedList = studentsList;
    cout << "\n OPERATOR = \n";
    cout << assignedList << endl;

    string outputFileName = "result.txt";
    if (studentsList.SaveToFile(outputFileName)) {
        cout << "\nSaved to file: " << outputFileName << '\n';
    }
    else {
        cout << "\nSave error.\n";
    }

    cout << "\nDone.\n";
    return 0;
}