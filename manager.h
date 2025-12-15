#ifndef MANAGER_H
#define MANAGER_H

#include <string>
#include <cstring>
#include <vector>
#include <cstdio>
#include <fstream>
#include <ctime>
#include <iostream>
#include <algorithm>
using std::string;
using std::vector;

// data structure
enum Class {empty_class = 0, classA, classB, classC, classD};
struct Student {
    char id[20];
    char name[20];
    int age;
    double grade;
    Class classId;

    Student(): age(0), grade(0), classId(empty_class) {
        id[0] = '\0';
        name[0] = '\0';
    }

    Student(const char *a, const char *b, int c, double d, Class e) {
        strncpy(id, a, 19); 
        strncpy(name, b, 19); 
        age = c;
        grade = d;
        classId = e;
    }

    void print();

    bool operator==(const Student &x) { // 不比较grade
        if (strcmp(id, x.id) != 0) {
            return false;
        }
        if (strcmp(name, x.name) != 0) {
            return false;
        }
        if (age != 0 && age != x.age) {
            return false;
        }
        if (classId != empty_class && classId != x.classId) {
            return false;
        }
        return true;
    }

    string to_string_fmt() const {
        char buf[100];
        sprintf(buf, "Student: %s id: %s age: %d grade: %.2lf class: %d", 
                name, id, age, grade, (int)classId);
        return string(buf);
    }
};

class StudentManager {
public:
    StudentManager(): arr(nullptr), size(0), num(0) {}
    ~StudentManager() {
        save();
        delete[] arr;
    }

    void load(string path = "student.dat");

    void save(string path = "student.dat");

    vector<Student> query(string id, string nam, int age, Class cid) ;

    void sort(bool (*cmp)(Student, Student)) {
        std::sort(arr, arr + num, cmp);
    } 

    void input();

    void insert_student(Student x);
    void delete_student(Student x);
    void resize(int size);

    bool check(Student tmp);

    double get_average_grade();
    double get_max_grade();
    double get_min_grade();
    void print(bool (*filter)(Student));
    void add_log(string message);


private:
    Student* arr;
    int size;
    int num;
};

inline int min(int x, int y) {
    return x < y? x: y;
}

#endif