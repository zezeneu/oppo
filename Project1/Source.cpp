#include <iostream>
#include <clocale>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

struct lesson {
	string date;
	string time;
	string teacher;
};

int main() {
	setlocale(LC_ALL, "rus");
	ifstream ist("1.txt");
	if (!ist.is_open()) {
		cout << "Ошибка: не удалось открыть файл 1.txt" << endl;
		return 1;
	}
	vector<lesson> lessons;
	string line;
	while (getline(ist, line)) {
		if (line.empty()) continue;
		lesson obj;
		size_t first_space = line.find(' ');
		if (first_space == string::npos) continue;
		obj.date = line.substr(0, first_space);
		size_t second_space = line.find(' ', first_space + 1);
		if (second_space == string::npos) continue;
		obj.time = line.substr(first_space + 1, second_space - first_space - 1);
		string teacher_part = line.substr(second_space + 1);
		if (teacher_part.length() >= 2 &&
			teacher_part.front() == '"' &&
			teacher_part.back() == '"') {
			obj.teacher = teacher_part.substr(1, teacher_part.length() - 2);
		}
		else {
			obj.teacher = teacher_part;
		}
		lessons.push_back(obj);
	}

	ist.close();
	for (int i = 0; i < lessons.size(); i++) {
		cout << "Занятие " << i + 1 << ":" << endl;
		cout << "  Дата: " << lessons[i].date << endl;
		cout << "  Время: " << lessons[i].time << endl;
		cout << "  Преподаватель: " << lessons[i].teacher << "  ";
		if (i < lessons.size() - 1) {
			cout << endl;
		}
	}
	cout << endl;

	return 0;
}