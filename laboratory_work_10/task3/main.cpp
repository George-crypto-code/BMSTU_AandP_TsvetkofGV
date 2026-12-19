#include <iostream>

enum class ValueType {
    NONE,
    INT,
    FLOAT,
    TEXT
};

union SensorData {
    long long i;
    double f;
    char text[32];
};

struct SensorValue {
    ValueType tag = ValueType::NONE;
    SensorData data;
};


static void setNone(SensorValue &sv) {
    sv.tag = ValueType::NONE;
}

static void setInt(SensorValue &sv, long long val) {
    sv.tag = ValueType::INT;
    sv.data.i = val;
}

static void setFloat(SensorValue &sv, double val) {
    sv.tag = ValueType::FLOAT;
    sv.data.f = val;
}

static void setText(SensorValue &sv, const char *str) {
    sv.tag = ValueType::TEXT;
    int idx = 0;
    while (idx < 31 && str[idx] != '\0') {
        sv.data.text[idx] = str[idx];
        idx++;
    }
    sv.data.text[idx] = '\0';
}

static bool getInt(const SensorValue &sv, long long &outVal) {
    if (sv.tag != ValueType::INT) return false;
    outVal = sv.data.i;
    return true;
}

static bool getFloat(const SensorValue &sv, double &outVal) {
    if (sv.tag != ValueType::FLOAT) return false;
    outVal = sv.data.f;
    return true;
}

static bool getText(const SensorValue &sv, const char *&outStr) {
    if (sv.tag != ValueType::TEXT) return false;
    outStr = sv.data.text;
    return true;
}

static void printSensorValue(const SensorValue &sv) {
    switch (sv.tag) {
        case ValueType::NONE:
            std::cout << "[NONE] Значение отсутствует\n";
            break;
        case ValueType::INT:
            std::cout << "[INT]  " << sv.data.i << "\n";
            break;
        case ValueType::FLOAT:
            std::cout << "[FLOAT] " << sv.data.f << "\n";
            break;
        case ValueType::TEXT:
            std::cout << "[TEXT] \"" << sv.data.text << "\"\n";
            break;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    SensorValue sensor;

    std::cout << "=== 1. Начальное состояние ===\n";
    printSensorValue(sensor);

    std::cout << "\n=== 2. Запись и чтение INT ===\n";
    setInt(sensor, 1024);
    printSensorValue(sensor);

    long long intRes = 0;
    if (getInt(sensor, intRes))
        std::cout << "Успешное чтение INT: " << intRes << "\n";


    double floatRes = 0.0;
    if (!getFloat(sensor, floatRes))
        std::cout << "ЗАЩИТА СРАБОТАЛА: нельзя прочитать FLOAT, так как активен тег INT!\n";


    std::cout << "\n=== 3. Запись и чтение FLOAT ===\n";
    setFloat(sensor, 36.65);
    printSensorValue(sensor);

    if (getFloat(sensor, floatRes))
        std::cout << "Успешное чтение FLOAT: " << floatRes << "\n";


    const char *textRes = nullptr;
    if (!getText(sensor, textRes))
        std::cout << "ЗАЩИТА СРАБОТАЛА: нельзя прочитать TEXT, так как активен тег FLOAT!\n";


    std::cout << "\n=== 4. Запись и чтение TEXT ===\n";
    setText(sensor, "OK: Temperature normal");
    printSensorValue(sensor);

    if (getText(sensor, textRes))
        std::cout << "Успешное чтение TEXT: " << textRes << "\n";


    if (!getInt(sensor, intRes))
        std::cout << "ЗАЩИТА СРАБОТАЛА: нельзя прочитать INT, так как активен тег TEXT!\n";


    std::cout << "\n=== 5. Сброс датчика (NONE) ===\n";
    setNone(sensor);
    printSensorValue(sensor);
    if (!getInt(sensor, intRes))
        std::cout << "ЗАЩИТА СРАБОТАЛА: датчик пуст (NONE), чтение запрещено!\n";


    return 0;
}
