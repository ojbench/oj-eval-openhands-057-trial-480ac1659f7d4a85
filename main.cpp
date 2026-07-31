#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Student {
    string id;
    string name;
    int score;
    int order;
};

static void print_student(const Student& student) {
    cout << student.id << ' ' << student.name << ' ' << student.score << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Student> students;
    unordered_map<string, int> id_index;
    unordered_map<string, int> name_index;

    int command;
    int order = 0;
    while (cin >> command) {
        if (command == 1) {
            Student student;
            cin >> student.id >> student.name >> student.score;
            if (id_index.count(student.id) != 0U) {
                cout << "FAILED\n";
                continue;
            }
            student.order = order++;
            id_index[student.id] = static_cast<int>(students.size());
            name_index[student.name] = static_cast<int>(students.size());
            students.push_back(student);
            cout << "SUCCESS\n";
        } else if (command == 2) {
            for (const Student& student : students) {
                print_student(student);
            }
        } else if (command == 3) {
            string id;
            cin >> id;
            print_student(students[id_index[id]]);
        } else if (command == 4) {
            string name;
            cin >> name;
            print_student(students[name_index[name]]);
        } else if (command == 5) {
            vector<const Student*> ordered;
            ordered.reserve(students.size());
            for (const Student& student : students) {
                ordered.push_back(&student);
            }
            sort(ordered.begin(), ordered.end(), [](const Student* lhs, const Student* rhs) {
                return lhs->id < rhs->id;
            });
            for (const Student* student : ordered) {
                print_student(*student);
            }
        } else if (command == 6) {
            vector<const Student*> ordered;
            ordered.reserve(students.size());
            for (const Student& student : students) {
                ordered.push_back(&student);
            }
            stable_sort(ordered.begin(), ordered.end(), [](const Student* lhs, const Student* rhs) {
                return lhs->score > rhs->score;
            });
            for (const Student* student : ordered) {
                print_student(*student);
            }
        } else if (command == 7) {
            cout << "END\n";
            break;
        }
    }

    return 0;
}
