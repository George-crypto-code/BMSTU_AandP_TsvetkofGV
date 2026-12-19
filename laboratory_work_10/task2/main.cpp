#include <iostream>
#include <cstddef>

struct BadOrder {
    char c;
    double d;
    short s;
    int i;
};

struct MixedOrder {
    int i;
    char c;
    double d;
    short s;
};

struct OptimalOrder {
    double d;
    int i;
    short s;
    char c;
};

#pragma pack(push, 1)
struct PackedOrder {
    char c;
    double d;
    short s;
    int i;
};
#pragma pack(pop)

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "=== 1. Выравнивание базовых типов (alignof) ===\n";
    std::cout << "char:   " << alignof(char) << " байт (sizeof = " << sizeof(char) << ")\n";
    std::cout << "short:  " << alignof(short) << " байта (sizeof = " << sizeof(short) << ")\n";
    std::cout << "int:    " << alignof(int) << " байта (sizeof = " << sizeof(int) << ")\n";
    std::cout << "double: " << alignof(double) << " байт (sizeof = " << sizeof(double) << ")\n\n";

    std::cout << "=== 2. Размеры и смещения полей (offsetof) ===\n";

    std::cout << "[BadOrder] sizeof = " << sizeof(BadOrder) << " байт | alignof = " << alignof(BadOrder) << "\n";
    std::cout << "  c (char):   offset = " << offsetof(BadOrder, c) << "\n";
    std::cout << "  d (double): offset = " << offsetof(BadOrder, d) << "\n";
    std::cout << "  s (short):  offset = " << offsetof(BadOrder, s) << "\n";
    std::cout << "  i (int):    offset = " << offsetof(BadOrder, i) << "\n\n";

    std::cout << "[MixedOrder] sizeof = " << sizeof(MixedOrder) << " байт | alignof = " << alignof(MixedOrder) << "\n";
    std::cout << "  i (int):    offset = " << offsetof(MixedOrder, i) << "\n";
    std::cout << "  c (char):   offset = " << offsetof(MixedOrder, c) << "\n";
    std::cout << "  d (double): offset = " << offsetof(MixedOrder, d) << "\n";
    std::cout << "  s (short):  offset = " << offsetof(MixedOrder, s) << "\n\n";

    std::cout << "[OptimalOrder] sizeof = " << sizeof(OptimalOrder) << " байт | alignof = " << alignof(OptimalOrder) <<
            "\n";
    std::cout << "  d (double): offset = " << offsetof(OptimalOrder, d) << "\n";
    std::cout << "  i (int):    offset = " << offsetof(OptimalOrder, i) << "\n";
    std::cout << "  s (short):  offset = " << offsetof(OptimalOrder, s) << "\n";
    std::cout << "  c (char):   offset = " << offsetof(OptimalOrder, c) << "\n\n";

    std::cout << "[PackedOrder (#pragma pack(1))] sizeof = " << sizeof(PackedOrder) << " байт | alignof = " << alignof(
        PackedOrder) << "\n";
    std::cout << "  c (char):   offset = " << offsetof(PackedOrder, c) << "\n";
    std::cout << "  d (double): offset = " << offsetof(PackedOrder, d) << "\n";
    std::cout << "  s (short):  offset = " << offsetof(PackedOrder, s) << "\n";
    std::cout << "  i (int):    offset = " << offsetof(PackedOrder, i) << "\n\n";

    std::cout << "Выигрыш OptimalOrder по сравнению с BadOrder: "
            << (sizeof(BadOrder) - sizeof(OptimalOrder)) << " байт ("
            << (100 - sizeof(OptimalOrder) * 100 / sizeof(BadOrder)) << "% экономии).\n";

    return 0;
}
