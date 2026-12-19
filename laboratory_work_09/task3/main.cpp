#include <iostream>

static void mergeSorted(const int a[], const int n,
                        const int b[], const int m,
                        int c[]) {
    int i = 0;
    int j = 0;
    int k = 0;

    while (i < n && j < m) {
        if (a[i] <= b[j])
            c[k++] = a[i++];
        else
            c[k++] = b[j++];
    }

    while (i < n)
        c[k++] = a[i++];

    while (j < m)
        c[k++] = b[j++];
}

static bool myConcat(char dest[], const int size, const char src[]) {
    if (size <= 0) return false;

    int destLen = 0;
    while (destLen < size && dest[destLen] != '\0') destLen++;

    if (destLen == size) return false;

    int srcLen = 0;
    while (src[srcLen] != '\0') srcLen++;

    if (destLen + srcLen + 1 > size) return false;

    for (int i = 0; i < srcLen; i++) dest[destLen + i] = src[i];

    dest[destLen + srcLen] = '\0';
    return true;
}

int main() {
    std::cout << "=== Тест mergeSorted ===" << std::endl;
    constexpr int a[] = {1, 2, 5, 8, 8};
    constexpr int b[] = {2, 3, 7, 9, 10};
    constexpr int n = 5;
    constexpr int m = 5;
    int c[n + m];

    mergeSorted(a, n, b, m, c);

    std::cout << "Результат слияния: ";
    for (const int val: c)
        std::cout << val << " ";
    std::cout << "\n\n";

    std::cout << "=== Тест myConcat ===" << std::endl;
    char buffer[15] = "Hello";

    if (myConcat(buffer, sizeof(buffer), ", world!"))
        std::cout << "Успех 1: \"" << buffer << "\"" << std::endl;
    else
        std::cout << "Ошибка 1: недостаточно места в буфере!" << std::endl;

    if (myConcat(buffer, sizeof(buffer), " C++"))
        std::cout << "Успех 2: \"" << buffer << "\"" << std::endl;
    else
        std::cout << "Ошибка 2: буфер мал! Строка осталась без изменений: \"" << buffer << "\"" << std::endl;

    return 0;
}
