#include <iostream>
#include <cstdio>

struct Record {
    int id;
    char name[24];
    double value;
};

static long getFileSize(const char *filename) {
    FILE *f = std::fopen(filename, "rb");
    if (!f) return -1;
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    std::fclose(f);
    return size;
}

int main() {
    setlocale(LC_ALL, "Russian");

    constexpr auto filename = "records.bin";
    constexpr int N = 3;

    constexpr Record outData[N] = {
        {101, "Sensor_Alpha", 23.45},
        {102, "Sensor_Beta", 19.80},
        {103, "Sensor_Gamma", 31.12}
    };

    FILE *outFile = std::fopen(filename, "wb");
    if (!outFile) {
        std::cerr << "Ошибка открытия файла для записи!\n";
        return 1;
    }

    const size_t writtenCount = std::fwrite(outData, sizeof(Record), N, outFile);
    std::fclose(outFile);

    std::cout << "Записано элементов: " << writtenCount << " из " << N << "\n";

    const long fileSize = getFileSize(filename);
    constexpr size_t expectedSize = sizeof(Record) * N;

    std::cout << "\n=== Проверка размеров ===\n";
    std::cout << "sizeof(Record):             " << sizeof(Record) << " байт\n";
    std::cout << "Ожидаемый размер (N * sz):  " << expectedSize << " байт\n";
    std::cout << "Фактический размер файла:   " << fileSize << " байт\n";

    if (fileSize == static_cast<long>(expectedSize))
        std::cout << "Вывод: Размер файла ТОЧНО равен N * sizeof(Record).\n";

    Record inData[N] = {};

    FILE *inFile = std::fopen(filename, "rb");
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения!\n";
        return 1;
    }

    const size_t readCount = std::fread(inData, sizeof(Record), N, inFile);
    std::fclose(inFile);

    std::cout << "\n=== Прочитанные из файла данные (" << readCount << " шт.) ===\n";
    for (int i = 0; i < N; i++) {
        std::cout << "ID: " << inData[i].id
                << " | Имя: " << inData[i].name
                << " | Значение: " << inData[i].value << "\n";
    }

    return 0;
}
