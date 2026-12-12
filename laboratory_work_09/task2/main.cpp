#include <iostream>

static int len(const char *line) {
    int i = 0;
    while (line[i] != '\0')
        i++;
    return i;
}

static bool compareStrings(const char *line1, const char *line2, const int start, const int end) {
    for (int i = start; i < end; i++)
        if (line1[i] != line2[i - start])
            return false;
    return true;
}

static int myStrStr(const char *s1, const char *s2, const int startPos = 0) {
    const int len1 = len(s1);
    const int len2 = len(s2);

    if (len2 == 0 || len2 > len1)
        return -1;

    for (int i = startPos; i <= len1 - len2; i++)
        if (compareStrings(s1, s2, i, i + len2))
            return i;
    return -1;
}

static bool replaceAll(char *s, const int bufSize, const char *t, const char *r) {
    int len_s = len(s);
    const int len_t = len(t);
    const int len_r = len(r);

    if (len_t == 0)
        return false;

    int searchPos = 0;
    int index = myStrStr(s, t, searchPos);

    while (index != -1) {
        const int newLen = len_s - len_t + len_r;
        if (newLen + 1 > bufSize)
            return false;
        if (len_r > len_t) {
            const int diff = len_r - len_t;
            for (int i = len_s; i >= index + len_t; i--)
                s[i + diff] = s[i];
        }
        else if (len_r < len_t) {
            const int diff = len_t - len_r;
            for (int i = index + len_t; i <= len_s; i++)
                s[i - diff] = s[i];
        }
        for (int i = 0; i < len_r; i++)
            s[index + i] = r[i];
        len_s = newLen;
        searchPos = index + len_r;
        index = myStrStr(s, t, searchPos);
    }

    return true;
}

int main() {
    char text[30] = "hello world+, world!";
    if (replaceAll(text, sizeof(text), "world", "C++"))
        std::cout << text << std::endl;
    else
        std::cout << "Ошибка: переполнение буфера!" << std::endl;
    return 0;
}
