#include <iostream>
#include <vector>
#include <chrono>

struct BadStruct {
    char c1;
    double d1;
    char c2;
    int i1;
    char c3;
};

struct GoodStruct {
    double d1;
    int i1;
    char c1;
    char c2;
    char c3;
};

int main() {
    setlocale(LC_ALL, "Russian");

    constexpr size_t N = 1'000'000;

    std::cout << "Размер BadStruct:  " << sizeof(BadStruct) << " байт ("
            << (sizeof(BadStruct) * N) / (1024.0 * 1024.0) << " МБ на массив)\n";
    std::cout << "Размер GoodStruct: " << sizeof(GoodStruct) << " байт ("
            << (sizeof(GoodStruct) * N) / (1024.0 * 1024.0) << " МБ на массив)\n\n";

    std::vector<BadStruct> badArr(N);
    std::vector<GoodStruct> goodArr(N);

    for (size_t i = 0; i < N; ++i) {
        const double val = static_cast<double>(i % 100) * 0.5;
        badArr[i] = {'a', val, 'b', static_cast<int>(i), 'c'};
        goodArr[i] = {val, static_cast<int>(i), 'a', 'b', 'c'};
    }

    volatile double sink = 0.0;

    double warmup = 0.0;
    for (size_t i = 0; i < N; ++i) warmup += goodArr[i].d1;
    sink = warmup;

    const auto startBad = std::chrono::high_resolution_clock::now();
    double sumBad = 0.0;
    for (size_t i = 0; i < N; ++i) {
        sumBad += badArr[i].d1;
    }
    const auto endBad = std::chrono::high_resolution_clock::now();

    const auto startGood = std::chrono::high_resolution_clock::now();
    double sumGood = 0.0;
    for (size_t i = 0; i < N; ++i) {
        sumGood += goodArr[i].d1;
    }
    sink = sumGood;
    const auto endGood = std::chrono::high_resolution_clock::now();

    const auto timeBad = std::chrono::duration_cast<std::chrono::microseconds>(endBad - startBad).count();
    const auto timeGood = std::chrono::duration_cast<std::chrono::microseconds>(endGood - startGood).count();

    std::cout << "Результат суммы (проверка): " << sink << "\n";
    std::cout << "Время обработки BadStruct:  " << timeBad << " мкс\n";
    std::cout << "Время обработки GoodStruct: " << timeGood << " мкс\n";

    if (timeGood > 0 && timeBad > timeGood) {
        std::cout << "Ускорение: в " << static_cast<double>(timeBad) / timeGood << " раза\n";
    }

    return 0;
}
