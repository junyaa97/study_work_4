#ifndef SPISOK_H
#define SPISOK_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Grade {
    string subject;
    string date;
    int mark;
};

struct Student {
    string number;
    string last_name;
    string birth_date;
    string group;
    vector<Grade> results;
};

struct Node {
    Student item;
    Node* next;
};

class spisok {
private:
    Node* first;
    Node* last;

    Node* CreateNode(const Student& data);
    void CopyFrom(const spisok& other);

public:
    spisok();
    spisok(const spisok& src);
    ~spisok();

    spisok& operator=(const spisok& src);

    void Clear();

    void AddToEnd(const Student& data);
    void AddNToEnd();

    bool DeleteFirst();

    spisok FindByDate(const string& date) const;

    int CountSatisfactoryByGroup(const string& group) const;

    bool LoadFromFile(const string& filename);
    bool SaveToFile(const string& filename) const;

    friend ostream& operator<<(ostream& out, const spisok& list);
};

#endif