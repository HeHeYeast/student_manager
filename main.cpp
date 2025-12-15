#include <iostream>
#include <vector>
#include <cstring>
#include "manager.h"

using namespace std;

bool filterAll(Student s) {
    return true;
}

void show_current_state(StudentManager& sm, const string& step_name) {
    cout << "==================================================" << endl;
    cout << "STATE CHECK: " << step_name << endl;
    
    sm.print(filterAll);
}

bool gradeCmp(Student a, Student b) {
    return a.grade > b.grade; 
}

bool ageCmp(Student a, Student b) {
    return a.age < b.age;     
}

void test1(StudentManager& sm) {
    sm.insert_student(Student("1001", "Alice", 20, 88.5, classA));
    
    sm.insert_student(Student("1002", "Bob", 19, 92.0, classB));
    sm.insert_student(Student("1003", "Charlie", 21, 75.0, classA));
    sm.insert_student(Student("1004", "David", 20, 85.0, classC));
    sm.insert_student(Student("1005", "Eve", 19, 95.0, classB));
    show_current_state(sm, "After Inserting 5 Students");

    Student target("1003", "Charlie", 21, 75.0, classA);
    sm.delete_student(target);

    show_current_state(sm, "After Deleting ID:1003 (Charlie)");
}

void test2(StudentManager& sm_src) {
    cout << ">>> Step 2: Testing File Save & Load" << endl;
    string filename = "test_dump.dat";

    sm_src.save(filename);
    cout << "   -> Data saved to " << filename << endl;

    // 新建一个 Manager 读取
    StudentManager sm_new;
    sm_new.load(filename);
    cout << "   -> Data loaded into a NEW manager instance" << endl;

    show_current_state(sm_new, "Data Loaded from File");
}

void test3(StudentManager& sm) {
    cout << ">>> Step 3: Testing Sorting" << endl;

    sm.sort(gradeCmp);
    show_current_state(sm, "Sorted by Grade (Descending)");

    sm.sort(ageCmp);
    show_current_state(sm, "Sorted by Age (Ascending)");
}

int main() {
    StudentManager manager;
    test1(manager);
    test2(manager);
    test3(manager);
    return 0;
}
/*
==================================================
STATE CHECK: After Inserting 5 Students
Student: 1001 id: Alice age: 20 grade: 88.500000 class: 1
Student: 1002 id: Bob age: 19 grade: 92.000000 class: 2
Student: 1003 id: Charlie age: 21 grade: 75.000000 class: 1
Student: 1004 id: David age: 20 grade: 85.000000 class: 3
Student: 1005 id: Eve age: 19 grade: 95.000000 class: 2

==================================================
STATE CHECK: After Deleting ID:1003 (Charlie)
Student: 1001 id: Alice age: 20 grade: 88.500000 class: 1
Student: 1002 id: Bob age: 19 grade: 92.000000 class: 2
Student: 1004 id: David age: 20 grade: 85.000000 class: 3
Student: 1005 id: Eve age: 19 grade: 95.000000 class: 2
>>> Step 2: Testing File Save & Load
File load success.
   -> Data saved to test_dump.dat
File load success.
   -> Data loaded into a NEW manager instance

==================================================
STATE CHECK: Data Loaded from File
Student: 1001 id: Alice age: 20 grade: 88.500000 class: 1
Student: 1002 id: Bob age: 19 grade: 92.000000 class: 2
Student: 1004 id: David age: 20 grade: 85.000000 class: 3
Student: 1005 id: Eve age: 19 grade: 95.000000 class: 2
File load success.
>>> Step 3: Testing Sorting

==================================================
STATE CHECK: Sorted by Grade (Descending)
Student: 1005 id: Eve age: 19 grade: 95.000000 class: 2
Student: 1002 id: Bob age: 19 grade: 92.000000 class: 2
Student: 1001 id: Alice age: 20 grade: 88.500000 class: 1
Student: 1004 id: David age: 20 grade: 85.000000 class: 3

==================================================
STATE CHECK: Sorted by Age (Ascending)
Student: 1005 id: Eve age: 19 grade: 95.000000 class: 2
Student: 1002 id: Bob age: 19 grade: 92.000000 class: 2
Student: 1001 id: Alice age: 20 grade: 88.500000 class: 1
Student: 1004 id: David age: 20 grade: 85.000000 class: 3
File load success.
*/