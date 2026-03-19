#include <iostream>
#include <clocale>
#include <string>
#include <fstream>
#include <vector>
using namespace std;


struct Lesson {
    string date;     
    string time;      
    string teacher;   
};
bool CheckFileOpen(ifstream& file, const string& filename) {
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        return false;
    }
    return true;
}

size_t FindFirstSpace(const string& str, size_t start_pos = 0) {
    return str.find(' ', start_pos);
}

string ExtractSubstring(const string& str, size_t end_pos) {
    return str.substr(0, end_pos);
}

string ExtractSubstringBetween(const string& str, size_t start, size_t end) {
    return str.substr(start + 1, end - start - 1);
}

string ExtractSubstringAfter(const string& str, size_t start_pos) {
    return str.substr(start_pos + 1);
}

string RemoveQuotes(const string& str) {
    if (str.length() >= 2 && str.front() == '"' && str.back() == '"') {
        return str.substr(1, str.length() - 2);
    }
    return str;
}

Lesson ParseLessonFromLine(const string& line) {
    Lesson obj;

    size_t first_space = FindFirstSpace(line);
    if (first_space == string::npos) return obj;

    obj.date = ExtractSubstring(line, first_space);

    size_t second_space = FindFirstSpace(line, first_space + 1);
    if (second_space == string::npos) return obj;

    obj.time = ExtractSubstringBetween(line, first_space, second_space);

    string teacher_part = ExtractSubstringAfter(line, second_space);
    obj.teacher = RemoveQuotes(teacher_part);

    return obj;
}

vector<Lesson> ReadLessonsFromFile(const string& filename) {
    vector<Lesson> lessons;
    ifstream ist(filename);
    string line;

    if (!CheckFileOpen(ist, filename)) {
        return lessons;
    }

    while (getline(ist, line)) {
        if (line.empty()) continue;

        Lesson obj = ParseLessonFromLine(line);

        if (!obj.date.empty() && !obj.time.empty() && !obj.teacher.empty()) {
            lessons.push_back(obj);
        }
    }

    ist.close();
    return lessons;
}
void PrintLesson(const Lesson& lesson, int index) {
    cout << "Занятие " << index << ":" << endl;
    cout << "  Дата: " << lesson.date << endl;
    cout << "  Время: " << lesson.time << endl;
    cout << "  Преподаватель: " << lesson.teacher << "  ";
}

void PrintAllLessons(const vector<Lesson>& lessons) {
    for (int i = 0; i < lessons.size(); i++) {
        PrintLesson(lessons[i], i + 1);

        if (i < lessons.size() - 1) {
            cout << endl;
        }
    }
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    const string filename = "1.txt";

    vector<Lesson> lessons = ReadLessonsFromFile(filename);

    if (lessons.empty()) {
        cout << "Нет данных для отображения или произошла ошибка." << endl;
        return 1;
    }

    PrintAllLessons(lessons);

    return 0;
}
