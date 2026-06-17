#include "spisok.h"
#include <fstream>
#include <limits>

namespace {
    void ClearInputBuffer() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    string Trim(const string& s) {
        size_t start = 0;
        while (start < s.size() &&
            (s[start] == ' ' || s[start] == '\t' || s[start] == '\n' || s[start] == '\r')) {
            ++start;
        }

        size_t end = s.size();
        while (end > start &&
            (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\n' || s[end - 1] == '\r')) {
            --end;
        }

        return s.substr(start, end - start);
    }

    int ReadNonNegativeInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt << flush;
            if (cin >> value && value >= 0) {
                ClearInputBuffer();
                return value;
            }
            cout << "Ошибка! Введите неотрицательное целое число.\n";
            cin.clear();
            ClearInputBuffer();
        }
    }

    int ReadMark(const string& prompt) {
        int value;
        while (true) {
            cout << prompt << flush;
            if (cin >> value && value >= 2 && value <= 5) {
                ClearInputBuffer();
                return value;
            }
            cout << "Ошибка! Оценка должна быть от 2 до 5.\n";
            cin.clear();
            ClearInputBuffer();
        }
    }

    string ReadNonEmptyLine(const string& prompt) {
        string value;
        while (true) {
            cout << prompt << flush;
            getline(cin, value);
            value = Trim(value);

            if (!value.empty()) {
                return value;
            }
            cout << "Поле не может быть пустым! Повторите ввод.\n";
        }
    }

    Student InputStudent() {
        Student s;
        int gradeCount;

        cout << "\n ВВОД ДАННЫХ СТУДЕНТА \n";
        s.number = ReadNonEmptyLine("Номер зачетной книжки: ");
        s.last_name = ReadNonEmptyLine("Фамилия студента: ");
        s.birth_date = ReadNonEmptyLine("Дата рождения (дд.мм.гггг): ");
        s.group = ReadNonEmptyLine("Номер группы: ");

        gradeCount = ReadNonNegativeInt("Количество оценок: ");

        s.results.clear();
        for (int i = 0; i < gradeCount; ++i) {
            Grade g;
            cout << "  Оценка #" << i + 1 << ":\n";
            g.subject = ReadNonEmptyLine("    Дисциплина: ");
            g.date = ReadNonEmptyLine("    Дата получения: ");
            g.mark = ReadMark("    Оценка (2-5): ");
            s.results.push_back(g);
        }

        return s;
    }

    void PrintStudent(ostream& out, const Student& s) {
        out << "Номер зачетной книжки: " << s.number << '\n';
        out << "Фамилия: " << s.last_name << '\n';
        out << "Дата рождения: " << s.birth_date << '\n';
        out << "Группа: " << s.group << '\n';
        out << "Оценки:\n";

        if (s.results.empty()) {
            out << "  Нет оценок\n";
        }
        else {
            for (size_t i = 0; i < s.results.size(); ++i) {
                out << "  Оценка #" << i + 1 << ":\n";
                out << "    Дисциплина: " << s.results[i].subject << '\n';
                out << "    Дата: " << s.results[i].date << '\n';
                out << "    Оценка: " << s.results[i].mark << '\n';
            }
        }
        out << "-------------------------\n";
    }
}

spisok::spisok() : first(nullptr), last(nullptr) {}

spisok::spisok(const spisok& src) : first(nullptr), last(nullptr) {
    CopyFrom(src);
}

spisok::~spisok() {
    Clear();
}

spisok& spisok::operator=(const spisok& src) {
    if (this != &src) {
        Clear();
        CopyFrom(src);
    }
    return *this;
}

Node* spisok::CreateNode(const Student& data) {
    Node* newNode = new Node;
    newNode->item = data;
    newNode->next = nullptr;
    return newNode;
}

void spisok::CopyFrom(const spisok& other) {
    Node* cur = other.first;
    while (cur) {
        AddToEnd(cur->item);
        cur = cur->next;
    }
}

void spisok::Clear() {
    while (first) {
        DeleteFirst();
    }
}

void spisok::AddToEnd(const Student& data) {
    Node* newNode = CreateNode(data);
    if (!first) {
        first = last = newNode;
    }
    else {
        last->next = newNode;
        last = newNode;
    }
}

void spisok::AddNToEnd() {
    int n = ReadNonNegativeInt("Сколько студентов добавить в конец списка? ");
    for (int i = 0; i < n; ++i) {
        cout << "\n СТУДЕНТ #" << i + 1 << " \n";
        Student s = InputStudent();
        AddToEnd(s);
    }
}

bool spisok::DeleteFirst() {
    if (!first) return false;

    Node* temp = first;
    first = first->next;
    if (!first) {
        last = nullptr;
    }
    delete temp;
    return true;
}

spisok spisok::FindByDate(const string& date) const {
    spisok result;
    Node* cur = first;

    string searchDate = Trim(date);

    while (cur) {
        for (const auto& g : cur->item.results) {
            if (Trim(g.date) == searchDate) {
                result.AddToEnd(cur->item);
                break;
            }
        }
        cur = cur->next;
    }

    return result;
}

int spisok::CountSatisfactoryByGroup(const string& group) const {
    int count = 0;
    Node* cur = first;

    string searchGroup = Trim(group);

    while (cur) {
        if (Trim(cur->item.group) == searchGroup) {
            for (const auto& g : cur->item.results) {
                if (g.mark == 3) {
                    ++count;
                    break;
                }
            }
        }
        cur = cur->next;
    }

    return count;
}

bool spisok::LoadFromFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        return false;
    }

    Clear();

    int studentCount;
    fin >> studentCount;
    fin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < studentCount; ++i) {
        Student s;
        int gradeCount;

        getline(fin, s.number);
        getline(fin, s.last_name);
        getline(fin, s.birth_date);
        getline(fin, s.group);

        s.number = Trim(s.number);
        s.last_name = Trim(s.last_name);
        s.birth_date = Trim(s.birth_date);
        s.group = Trim(s.group);

        fin >> gradeCount;
        fin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int j = 0; j < gradeCount; ++j) {
            Grade g;
            getline(fin, g.subject);
            getline(fin, g.date);
            fin >> g.mark;
            fin.ignore(numeric_limits<streamsize>::max(), '\n');

            g.subject = Trim(g.subject);
            g.date = Trim(g.date);

            s.results.push_back(g);
        }

        AddToEnd(s);
    }

    return true;
}

bool spisok::SaveToFile(const string& filename) const {
    ofstream fout(filename);
    if (!fout.is_open()) {
        return false;
    }

    Node* cur = first;
    while (cur) {
        PrintStudent(fout, cur->item);
        cur = cur->next;
    }
    return true;
}

ostream& operator<<(ostream& out, const spisok& list) {
    if (!list.first) {
        out << "Список пуст.\n";
        return out;
    }

    Node* cur = list.first;
    int idx = 1;
    while (cur) {
        out << " Студент " << idx++ << " \n";
        PrintStudent(out, cur->item);
        cur = cur->next;
    }
    return out;
}