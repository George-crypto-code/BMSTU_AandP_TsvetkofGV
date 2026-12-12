#include <iostream>

static int myStrLen(const char *line) {
    int i = 0;
    while (line[i] != '\0') i++;
    return i;
}

static void myReverse(char *line) {
    const size_t len = myStrLen(line);
    for (int i = 0; i < len / 2; i++) {
        const char t = line[i];
        line[i] = line[len - 1 - i];
        line[len - 1 - i] = t;
    }
}

static int countWords(const char *line) {
    int words = 0;
    bool inWord = false;
    for (size_t i = 0; line[i] != '\0'; i++)
        if (line[i] != ' ') {
            if (!inWord) {
                words++;
                inWord = true;
            }
        }
        else inWord = false;
    return words;
}


int main() {
    char string[] = "Hello  World!";
    std::cout << "Length: " << myStrLen(string) << std::endl;
    myReverse(string);
    std::cout << "Reversed string: " << string << std::endl;
    std::cout << "Count words: " << countWords(string) << std::endl;
    return 0;
}
