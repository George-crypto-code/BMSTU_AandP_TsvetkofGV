#include <iostream>
#include <fstream>
#include <cctype>

static int COUNTS[128];

static int sum() {
    int s = 0;
    for (const auto i: COUNTS) s += i;
    return s;
}

static int frequencyAnalysis() {
    std::ifstream file("../laboratory_work_09/task4/text.txt");
    if (!file.is_open()) {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    constexpr int MAX_SIZE = 200000;
    const auto text = new char[MAX_SIZE];
    file.read(text, MAX_SIZE - 1);
    const std::streamsize bytesRead = file.gcount();
    text[bytesRead] = '\0';
    file.close();

    int i = 0;
    while (text[i] != '\0') {
        auto ch = static_cast<unsigned char>(text[i]);
        if (isalpha(ch)) COUNTS[tolower(ch)]++;
        i++;
    }
    delete[] text;
    return 0;
}

static void report() {
    int total = sum();
    if (total == 0) return;

    double percents[128];
    double maxPercent = 0.0;

    // Считаем проценты и ищем максимум для масштабирования
    for (int i = 0; i < 128; i++) {
        percents[i] = static_cast<double>(COUNTS[i]) / total * 100.0;
        if (percents[i] > maxPercent) {
            maxPercent = percents[i];
        }
    }

    const int MAX_WIDTH = 40; // Максимальная ширина шкалы в символах

    // Верхняя рамка
    std::cout << "+---+";
    for (int i = 0; i < MAX_WIDTH + 2; i++) std::cout << "-";
    std::cout << "+--------+\n";

    for (int i = 0; i < 128; i++) {
        if (COUNTS[i] > 0) {
            // Пропорциональная длина полосы (с округлением +0.5 вместо std::round)
            int barLen = static_cast<int>((percents[i] / maxPercent) * MAX_WIDTH + 0.5);
            if (barLen == 0) barLen = 1; // Чтобы редкие буквы не пропадали

            std::cout << "| " << static_cast<char>(i) << " | ";

            // Рисуем заполненную часть и пустоту до правого края
            for (int j = 0; j < MAX_WIDTH; j++) {
                if (j < barLen) std::cout << "#";
                else std::cout << " ";
            }

            // Ручное выравнивание процентов (округление до 2 знаков после запятой)
            int p100 = static_cast<int>(percents[i] * 100 + 0.5);
            int whole = p100 / 100;
            int frac = p100 % 100;

            std::cout << " | ";
            if (whole < 10) std::cout << " "; // Пробел для ровного столбца, если < 10%
            std::cout << whole << ".";
            if (frac < 10) std::cout << "0"; // Ведущий ноль, например .05%
            std::cout << frac << "% |\n";
        }
    }

    // Нижняя рамка
    std::cout << "+---+";
    for (int i = 0; i < MAX_WIDTH + 2; i++) std::cout << "-";
    std::cout << "+--------+\n";
}

int main() {
    frequencyAnalysis();
    report();
    return 0;
}
