#include <iostream>
#include <string>

struct Student {
    std::string lastName;
    std::string firstName;
    int groupNumber;
    int grades[3];
};

static int readValidInt(const std::string &prompt, const int minVal, const int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal)
            return value;
        std::cout << "Ошибка! Введите целое число от " << minVal << " до " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

static Student inputStudent() {
    Student s;
    std::cout << "Фамилия: ";
    std::cin >> s.lastName;

    std::cout << "Имя: ";
    std::cin >> s.firstName;

    s.groupNumber = readValidInt("Номер группы (> 0): ", 1, 999999);

    for (int i = 0; i < 3; i++)
        s.grades[i] = readValidInt("Оценка " + std::to_string(i + 1) +
                                   " (1-5): ", 1, 5);

    return s;
}

static double getAverageGrade(const Student &s) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        sum += s.grades[i];
    }
    return static_cast<double>(sum) / 3.0;
}

static void printStudent(const Student &s) {
    const double avg = getAverageGrade(s);
    const int avg100 = static_cast<int>(avg * 100 + 0.5);

    std::cout << s.lastName << " " << s.firstName
            << " | Группа: " << s.groupNumber
            << " | Оценки: " << s.grades[0] << ", " << s.grades[1] << ", " << s.grades[2]
            << " | Средний балл: " << (avg100 / 100) << "."
            << ((avg100 % 100 < 10) ? "0" : "") << (avg100 % 100) << "\n";
}

static int findBestStudent(const Student *students, const int count) {
    if (count <= 0) return -1;

    int bestIndex = 0;
    double bestAvg = getAverageGrade(students[0]);

    for (int i = 1; i < count; i++) {
        if (const double currentAvg = getAverageGrade(students[i]); currentAvg > bestAvg) {
            bestAvg = currentAvg;
            bestIndex = i;
        }
    }
    return bestIndex;
}

int main() {
    setlocale(LC_ALL, "Russian");

    constexpr int N = 5;
    Student group[N] = {
        {"Иванов", "Алексей", 101, {4, 5, 4}},
        {"Смирнова", "Елена", 102, {5, 5, 5}},
        {"Кузнецов", "Дмитрий", 101, {3, 4, 3}},
        {"Попова", "Анна", 103, {5, 4, 5}},
        {"Соколов", "Максим", 102, {4, 4, 4}}
    };

    std::cout << "=== Ввод данных для обновления записи #3 ===\n";
    group[2] = inputStudent();

    std::cout << "\n=== Список всех студентов ===\n";
    for (int i = 0; i < N; i++) {
        std::cout << i + 1 << ". ";
        printStudent(group[i]);
    }

    if (const int bestIdx = findBestStudent(group, N); bestIdx != -1) {
        std::cout << "\n=== Лучший студент ===\n";
        printStudent(group[bestIdx]);
    }

    return 0;
}
