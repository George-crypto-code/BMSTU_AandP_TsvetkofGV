#include <iostream>

static int recStrLen(const char *str) {
    if (*str == '\0') {
        return 0;
    }
    return 1 + recStrLen(str + 1);
}

static bool recIsPalindromeHelper(const char *str, const int left, const int right) {
    if (left >= right) {
        return true;
    }
    if (str[left] != str[right]) {
        return false;
    }
    return recIsPalindromeHelper(str, left + 1, right - 1);
}

static bool recIsPalindrome(const char *str) {
    int len = recStrLen(str);
    if (len <= 1) return true;
    return recIsPalindromeHelper(str, 0, len - 1);
}

static void recMergeSorted(const int *a, const int sizeA, const int *b, const int sizeB, int *result) {
    if (sizeA == 0 && sizeB == 0) {
        return;
    }
    if (sizeA == 0) {
        *result = *b;
        recMergeSorted(a, 0, b + 1, sizeB - 1, result + 1);
        return;
    }
    if (sizeB == 0) {
        *result = *a;
        recMergeSorted(a + 1, sizeA - 1, b, 0, result + 1);
        return;
    }

    if (*a <= *b) {
        *result = *a;
        recMergeSorted(a + 1, sizeA - 1, b, sizeB, result + 1);
    }
    else {
        *result = *b;
        recMergeSorted(a, sizeA, b + 1, sizeB - 1, result + 1);
    }
}

static void printArray(const int *arr, const int size) {
    if (size <= 0) {
        std::cout << "\n";
        return;
    }
    std::cout << *arr << " ";
    printArray(arr + 1, size - 1);
}

int main() {
    constexpr auto word = "algorithm";
    std::cout << "Length of '" << word << "': " << recStrLen(word) << "\n";

    constexpr auto pal1 = "level";
    constexpr auto *pal2 = "hello";
    std::cout << "'" << pal1 << "' is palindrome: " << (recIsPalindrome(pal1) ? "Yes" : "No") << "\n";
    std::cout << "'" << pal2 << "' is palindrome: " << (recIsPalindrome(pal2) ? "Yes" : "No") << "\n";

    constexpr int arr1[] = {1, 4, 7, 10};
    constexpr int arr2[] = {2, 3, 7, 8, 12};
    int merged[9];

    recMergeSorted(arr1, 4, arr2, 5, merged);
    std::cout << "Merged array: ";
    printArray(merged, 9);

    return 0;
}
