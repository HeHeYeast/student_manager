#include "manager.h"

void StudentManager::load(string path) { 
    FILE *file = fopen(path.c_str(), "rb");
    if (file == nullptr) {
        printf("File open error.\n");
        return;
    }

    fread(&size, sizeof(int), 1, file);
    fread(&num, sizeof(int), 1, file);
    if (arr != nullptr) {
        delete[] arr;
    }
    arr = new Student[size];
    fread(arr, sizeof(Student), num, file);
    fclose(file);
    printf("File load success.\n");
}

void StudentManager::save(string path) { 
    FILE *file = fopen(path.c_str(), "wb");
    if (file == nullptr) {
        printf("File open error.\n");
        return;
    }

    fwrite(&size, sizeof(int), 1, file);
    fwrite(&num, sizeof(int), 1, file);
    fwrite(arr, sizeof(Student), num, file);
    fclose(file);
    printf("File load success.\n");
}

vector<Student> StudentManager::query(string id = "", string nam = "", int age = 0, Class cid = empty_class) { 
    vector<Student> ret;
    Student tmp(id.c_str(), nam.c_str(), age, 0.0, cid);
    for (int i = 0; i < num; i ++) {
        if (tmp == arr[i]) {
            ret.push_back(arr[i]);
        }
    }
    add_log("Query find " + std::to_string(ret.size()) + "students.");
    return ret;
}

void StudentManager::input() {
    printf("Enter operation type: insert(1), delete(2)");
    int op = 0;
    scanf("%d", &op);
    char id[20];
    char name[20];
    int age;
    double grade;
    int classId;

    if (op != 1 && op != 2) {
        printf("Entering wrong operation type.\n");
        return;
    }
    
    printf("Enter student id: ");
    scanf("%s", id);
    printf("Enter student name: ");
    scanf("%s", name);
    printf("Enter student age: ");
    scanf("%d", &age);
    printf("Enter student grade: ");
    scanf("%lf", &grade);
    printf("Enter student classId: ");
    scanf("%d", &classId);

    Student tmp(id, name, age, grade, (Class)classId);
    if (op == 1) {
        insert_student(tmp);
    } else if (op == 2) {
        delete_student(tmp);
    } 
}

void StudentManager::insert_student(Student x) {
    if (num == size) {
        int new_size = (size == 0) ? 10 : size * 2;
        resize(new_size);
    }
    arr[num ++] = x;
    add_log("Insert Success: " + x.to_string_fmt());
}

void StudentManager::delete_student(Student x) {
    int cnt = 0;
    for (int i = 0; i < num; i ++) {
        if (arr[i] == x) { // ?
            cnt ++;
            continue;
        }
        arr[i - cnt] = arr[i];
    }
    num -= cnt;
    add_log("Delete " + std::to_string(cnt) + " students.");
}

void StudentManager::resize(int siz) {
    size = siz;
    Student *tmp = new Student[size];
    for (int i = 0; i < min(num, size); i ++) {
        tmp[i] = arr[i];
    }
    delete[] arr;
    arr = tmp;
}

bool StudentManager::check(Student tmp) { //检查年龄和学号不重复
    if (tmp.age <= 0 || tmp.age >= 30) {
        return false;
    }

    for (int i = 0; i < num; i ++) {
        if (tmp.id == arr[i].id) {
            return false;
        }
    }
    return true;
}

double StudentManager::get_average_grade() {
    double sum = 0.0;
    for (int i = 0; i < num; i ++) {
        sum += arr[i].grade;
    }
    return sum / num;
}

double StudentManager::get_max_grade() {
    double max_grade = 0.0;
    for (int i = 0; i < num; i ++) {
        if (arr[i].grade > max_grade) {
            max_grade = arr[i].grade;
        }
    }
    return max_grade;
}

double StudentManager::get_min_grade() {
    double min_grade = 0.0;
    for (int i = 0; i < num; i ++) {
        if (arr[i].grade < min_grade) {
            min_grade = arr[i].grade;
        }
    }
    return min_grade;
}

void Student::print() {
    printf("Student: %s id: %s age: %d grade: %lf class: %d\n", id, name, age, grade, classId);
}

void StudentManager::print(bool (*filter)(Student)) {
    for (int i = 0; i < num; i ++) {
        if (filter(arr[i])) {
            arr[i].print();
        }
    }
}

void StudentManager::add_log(string message) {
    std::ofstream logFile("system.log", std::ios::app);
    
    if (!logFile.is_open()) {
        printf("Failed to write log.\n");
        return;
    }

    time_t now = time(0);
    tm *ltm = localtime(&now);
    char time_buf[64];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", ltm);

    logFile << "[" << time_buf << "] " << message << std::endl;
}
