#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

class StringGenerator {
private:
    std::string alphabet;
    std::mt19937 generator;

    std::string randomString(int minLength, int maxLength) {
        std::uniform_int_distribution<int> lengthDistribution(minLength, maxLength);
        std::uniform_int_distribution<int> charDistribution(0, static_cast<int>(alphabet.size()) - 1);

        int length = lengthDistribution(generator);
        std::string result;

        result.reserve(length);

        for (int i = 0; i < length; ++i) {
            result.push_back(alphabet[charDistribution(generator)]);
        }

        return result;
    }

public:
    StringGenerator()
        : alphabet("!#%&()*-0123456789:;@ABCDEFGHIJKLMNOPQRSTUVWXYZ^abcdefghijklmnopqrstuvwxyz"),
          generator(std::random_device{}()) {
    }

    StringGenerator(unsigned int seed)
        : alphabet("!#%&()*-0123456789:;@ABCDEFGHIJKLMNOPQRSTUVWXYZ^abcdefghijklmnopqrstuvwxyz"),
          generator(seed) {
    }

    std::string getAlphabet() const {
        return alphabet;
    }

    std::vector<std::string> generateRandomArray(int size) {
        std::vector<std::string> result;
        result.reserve(size);

        for (int i = 0; i < size; ++i) {
            result.push_back(randomString(10, 200));
        }

        return result;
    }

    std::vector<std::string> generateReverseSortedArray(int size) {
        std::vector<std::string> result = generateRandomArray(size);

        std::sort(result.begin(), result.end());
        std::reverse(result.begin(), result.end());

        return result;
    }

    std::vector<std::string> generateNearlySortedArray(int size) {
        std::vector<std::string> result = generateRandomArray(size);

        std::sort(result.begin(), result.end());

        int swapsCount = std::max(1, size / 100);
        std::uniform_int_distribution<int> indexDistribution(0, size - 1);

        for (int i = 0; i < swapsCount; ++i) {
            int first = indexDistribution(generator);
            int second = indexDistribution(generator);
            std::swap(result[first], result[second]);
        }

        return result;
    }

    std::vector<std::string> generateCommonPrefixArray(int size, int prefixLength) {
        std::vector<std::string> result;
        result.reserve(size);

        std::string prefix;

        for (int i = 0; i < prefixLength; ++i) {
            prefix.push_back(alphabet[i % static_cast<int>(alphabet.size())]);
        }

        for (int i = 0; i < size; ++i) {
            result.push_back(prefix + randomString(10, 200));
        }

        return result;
    }

    std::vector<std::string> getSubarray(const std::vector<std::string>& source, int size) {
        return std::vector<std::string>(source.begin(), source.begin() + size);
    }
};

class StringSortTester {
private:
    static const int alphabetSize = 74;

    unsigned long long charComparisons = 0;
    std::vector<int> code;

    int getCode(char c) const {
        int value = code[static_cast<unsigned char>(c)];

        if (value == -1) {
            std::cerr << "Ошибка: строка содержит символ вне заданного алфавита из 74 символов: " << c << '\n';
            std::exit(1);
        }

        return value;
    }

    int charAt(const std::string& s, int d) const {
        if (d >= static_cast<int>(s.size())) {
            return -1;
        }

        return getCode(s[d]);
    }

    int compareCodes(int a, int b) {
        if (a >= 0 && b >= 0) {
            ++charComparisons;
        }

        if (a < b) {
            return -1;
        }

        if (a > b) {
            return 1;
        }

        return 0;
    }

    int compareStrings(const std::string& a, const std::string& b) {
        int i = 0;
        int n = static_cast<int>(a.size());
        int m = static_cast<int>(b.size());

        while (i < n && i < m) {
            ++charComparisons;

            unsigned char first = static_cast<unsigned char>(a[i]);
            unsigned char second = static_cast<unsigned char>(b[i]);

            if (first < second) {
                return -1;
            }

            if (first > second) {
                return 1;
            }

            ++i;
        }

        if (n < m) {
            return -1;
        }

        if (n > m) {
            return 1;
        }

        return 0;
    }

    int compareStringsFrom(const std::string& a, const std::string& b, int start, int& lcp) {
        int i = start;
        int n = static_cast<int>(a.size());
        int m = static_cast<int>(b.size());

        while (i < n && i < m) {
            ++charComparisons;

            unsigned char first = static_cast<unsigned char>(a[i]);
            unsigned char second = static_cast<unsigned char>(b[i]);

            if (first < second) {
                lcp = i;
                return -1;
            }

            if (first > second) {
                lcp = i;
                return 1;
            }

            ++i;
        }

        lcp = i;

        if (n < m) {
            return -1;
        }

        if (n > m) {
            return 1;
        }

        return 0;
    }

    void standardQuickSort(std::vector<std::string>& a, int left, int right) {
        if (left >= right) {
            return;
        }

        int i = left;
        int j = right;
        std::string pivot = a[left + (right - left) / 2];

        while (i <= j) {
            while (compareStrings(a[i], pivot) < 0) {
                ++i;
            }

            while (compareStrings(a[j], pivot) > 0) {
                --j;
            }

            if (i <= j) {
                std::swap(a[i], a[j]);
                ++i;
                --j;
            }
        }

        if (left < j) {
            standardQuickSort(a, left, j);
        }

        if (i < right) {
            standardQuickSort(a, i, right);
        }
    }

    void standardMerge(
        std::vector<std::string>& a,
        std::vector<std::string>& aux,
        int left,
        int mid,
        int right
    ) {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {
            if (compareStrings(a[i], a[j]) <= 0) {
                aux[k] = a[i];
                ++i;
            } else {
                aux[k] = a[j];
                ++j;
            }

            ++k;
        }

        while (i <= mid) {
            aux[k] = a[i];
            ++i;
            ++k;
        }

        while (j <= right) {
            aux[k] = a[j];
            ++j;
            ++k;
        }

        for (int p = left; p <= right; ++p) {
            a[p] = aux[p];
        }
    }

    void standardMergeSort(
        std::vector<std::string>& a,
        std::vector<std::string>& aux,
        int left,
        int right
    ) {
        if (left >= right) {
            return;
        }

        int mid = left + (right - left) / 2;

        standardMergeSort(a, aux, left, mid);
        standardMergeSort(a, aux, mid + 1, right);
        standardMerge(a, aux, left, mid, right);
    }

    void stringQuickSort(std::vector<std::string>& a, int left, int right, int d) {
        if (left >= right) {
            return;
        }

        int lt = left;
        int gt = right;
        int pivot = charAt(a[left + (right - left) / 2], d);
        int i = left;

        while (i <= gt) {
            int current = charAt(a[i], d);
            int comparison = compareCodes(current, pivot);

            if (comparison < 0) {
                std::swap(a[lt], a[i]);
                ++lt;
                ++i;
            } else if (comparison > 0) {
                std::swap(a[i], a[gt]);
                --gt;
            } else {
                ++i;
            }
        }

        stringQuickSort(a, left, lt - 1, d);

        if (pivot >= 0) {
            stringQuickSort(a, lt, gt, d + 1);
        }

        stringQuickSort(a, gt + 1, right, d);
    }

    void stringMerge(
        std::vector<std::string>& a,
        std::vector<int>& lcpArray,
        std::vector<std::string>& aux,
        std::vector<int>& auxLcp,
        int left,
        int mid,
        int right
    ) {
        int i = left;
        int j = mid + 1;
        int k = left;

        int leftLcp = 0;
        int rightLcp = 0;
        bool firstElement = true;

        while (i <= mid && j <= right) {
            int comparison;
            int currentLcp;

            if (firstElement) {
                comparison = compareStringsFrom(a[i], a[j], 0, currentLcp);
            } else if (leftLcp < rightLcp) {
                comparison = 1;
                currentLcp = leftLcp;
            } else if (leftLcp > rightLcp) {
                comparison = -1;
                currentLcp = rightLcp;
            } else {
                comparison = compareStringsFrom(a[i], a[j], leftLcp, currentLcp);
            }

            if (comparison <= 0) {
                aux[k] = a[i];
                auxLcp[k] = firstElement ? 0 : leftLcp;
                ++i;

                if (i <= mid) {
                    leftLcp = lcpArray[i];
                }

                rightLcp = currentLcp;
            } else {
                aux[k] = a[j];
                auxLcp[k] = firstElement ? 0 : rightLcp;
                ++j;

                leftLcp = currentLcp;

                if (j <= right) {
                    rightLcp = lcpArray[j];
                }
            }

            firstElement = false;
            ++k;
        }

        while (i <= mid) {
            aux[k] = a[i];
            auxLcp[k] = firstElement ? 0 : leftLcp;
            firstElement = false;
            ++i;
            ++k;

            if (i <= mid) {
                leftLcp = lcpArray[i];
            }
        }

        while (j <= right) {
            aux[k] = a[j];
            auxLcp[k] = firstElement ? 0 : rightLcp;
            firstElement = false;
            ++j;
            ++k;

            if (j <= right) {
                rightLcp = lcpArray[j];
            }
        }

        for (int p = left; p <= right; ++p) {
            a[p] = aux[p];
            lcpArray[p] = auxLcp[p];
        }
    }

    void stringMergeSort(
        std::vector<std::string>& a,
        std::vector<int>& lcpArray,
        std::vector<std::string>& aux,
        std::vector<int>& auxLcp,
        int left,
        int right
    ) {
        if (left >= right) {
            if (left == right) {
                lcpArray[left] = 0;
            }

            return;
        }

        int mid = left + (right - left) / 2;

        stringMergeSort(a, lcpArray, aux, auxLcp, left, mid);
        stringMergeSort(a, lcpArray, aux, auxLcp, mid + 1, right);
        stringMerge(a, lcpArray, aux, auxLcp, left, mid, right);
    }

    void msdRadixSort(
        std::vector<std::string>& a,
        std::vector<std::string>& aux,
        int left,
        int right,
        int d,
        bool useSwitch
    ) {
        if (left >= right) {
            return;
        }

        if (useSwitch && right - left + 1 < alphabetSize) {
            stringQuickSort(a, left, right, d);
            return;
        }

        std::vector<int> count(alphabetSize + 2, 0);
        std::vector<int> start(alphabetSize + 2, 0);
        std::vector<int> used(alphabetSize + 1, 0);

        for (int i = left; i <= right; ++i) {
            int key = charAt(a[i], d) + 1;
            ++count[key];
        }

        for (int i = 0; i <= alphabetSize; ++i) {
            start[i + 1] = start[i] + count[i];
        }

        for (int i = left; i <= right; ++i) {
            int key = charAt(a[i], d) + 1;
            aux[left + start[key] + used[key]] = a[i];
            ++used[key];
        }

        for (int i = left; i <= right; ++i) {
            a[i] = aux[i];
        }

        for (int key = 1; key <= alphabetSize; ++key) {
            int segmentLeft = left + start[key];
            int segmentRight = left + start[key + 1] - 1;

            if (segmentLeft < segmentRight) {
                msdRadixSort(a, aux, segmentLeft, segmentRight, d + 1, useSwitch);
            }
        }
    }

    void runSort(const std::string& algorithm, std::vector<std::string>& a) {
        std::vector<std::string> aux(a.size());

        if (algorithm == "quick") {
            if (!a.empty()) {
                standardQuickSort(a, 0, static_cast<int>(a.size()) - 1);
            }
        } else if (algorithm == "merge") {
            if (!a.empty()) {
                standardMergeSort(a, aux, 0, static_cast<int>(a.size()) - 1);
            }
        } else if (algorithm == "string_quick") {
            if (!a.empty()) {
                stringQuickSort(a, 0, static_cast<int>(a.size()) - 1, 0);
            }
        } else if (algorithm == "string_merge") {
            if (!a.empty()) {
                std::vector<int> lcpArray(a.size(), 0);
                std::vector<int> auxLcp(a.size(), 0);
                stringMergeSort(a, lcpArray, aux, auxLcp, 0, static_cast<int>(a.size()) - 1);
            }
        } else if (algorithm == "radix") {
            if (!a.empty()) {
                msdRadixSort(a, aux, 0, static_cast<int>(a.size()) - 1, 0, false);
            }
        } else if (algorithm == "radix_quick") {
            if (!a.empty()) {
                msdRadixSort(a, aux, 0, static_cast<int>(a.size()) - 1, 0, true);
            }
        } else {
            std::cerr << "Ошибка: неизвестный алгоритм сортировки: " << algorithm << '\n';
            std::exit(1);
        }
    }

    void checkSorted(const std::string& algorithm, const std::vector<std::string>& a) {
        if (!std::is_sorted(a.begin(), a.end())) {
            std::cerr << "Ошибка: алгоритм отсортировал массив неверно: " << algorithm << '\n';
            std::exit(1);
        }
    }

public:
    StringSortTester()
        : code(256, -1) {
        std::string alphabet = "!#%&()*-0123456789:;@ABCDEFGHIJKLMNOPQRSTUVWXYZ^abcdefghijklmnopqrstuvwxyz";

        for (int i = 0; i < static_cast<int>(alphabet.size()); ++i) {
            code[static_cast<unsigned char>(alphabet[i])] = i;
        }
    }

    double measureTimeMicroseconds(
        const std::string& algorithm,
        const std::vector<std::string>& input
    ) {
        std::vector<std::string> a = input;

        charComparisons = 0;

        auto start = std::chrono::high_resolution_clock::now();
        runSort(algorithm, a);
        auto finish = std::chrono::high_resolution_clock::now();

        checkSorted(algorithm, a);

        return std::chrono::duration<double, std::micro>(finish - start).count();
    }

    unsigned long long measureCharComparisons(
        const std::string& algorithm,
        const std::vector<std::string>& input
    ) {
        std::vector<std::string> a = input;

        charComparisons = 0;
        runSort(algorithm, a);

        checkSorted(algorithm, a);

        return charComparisons;
    }

    double averageTimeMicroseconds(
        const std::string& algorithm,
        const std::vector<std::string>& input,
        int repeats
    ) {
        double sum = 0.0;

        for (int i = 0; i < repeats; ++i) {
            sum += measureTimeMicroseconds(algorithm, input);
        }

        return sum / repeats;
    }

    unsigned long long averageCharComparisons(
        const std::string& algorithm,
        const std::vector<std::string>& input,
        int repeats
    ) {
        unsigned long long sum = 0;

        for (int i = 0; i < repeats; ++i) {
            sum += measureCharComparisons(algorithm, input);
        }

        return sum / static_cast<unsigned long long>(repeats);
    }

    std::vector<std::string> sortForOutput(
        const std::string& algorithm,
        const std::vector<std::string>& input
    ) {
        std::vector<std::string> a = input;

        charComparisons = 0;
        runSort(algorithm, a);
        checkSorted(algorithm, a);

        return a;
    }
};

int main(int argc, char* argv[]) {
    StringSortTester tester;

    if (std::string(argv[1]) == "--check") {
        std::string algorithm = argv[2];

        int n;
        std::cin >> n;

        std::vector<std::string> data(n);

        for (int i = 0; i < n; ++i) {
            std::cin >> data[i];
        }

        std::vector<std::string> sorted = tester.sortForOutput(algorithm, data);

        for (const std::string& value : sorted) {
            std::cout << value << '\n';
        }

        return 0;
    }

    int repeats = 5;

    if (argc >= 3) {
        repeats = std::atoi(argv[2]);
    }

    StringGenerator generator(42);

    std::vector<std::string> randomData = generator.generateRandomArray(3000);
    std::vector<std::string> reverseData = generator.generateReverseSortedArray(3000);
    std::vector<std::string> nearlyData = generator.generateNearlySortedArray(3000);
    std::vector<std::string> prefixData = generator.generateCommonPrefixArray(3000, 50);

    std::vector<std::string> algorithms = {
        "quick",
        "merge",
        "string_quick",
        "string_merge",
        "radix",
        "radix_quick"
    };

    std::cout << "type,size,algorithm,time_us,char_comparisons\n";

    for (int size = 100; size <= 3000; size += 100) {
        std::vector<std::string> currentRandom = generator.getSubarray(randomData, size);
        std::vector<std::string> currentReverse = generator.getSubarray(reverseData, size);
        std::vector<std::string> currentNearly = generator.getSubarray(nearlyData, size);
        std::vector<std::string> currentPrefix = generator.getSubarray(prefixData, size);

        std::vector<std::pair<std::string, std::vector<std::string>>> datasets = {
            {"random", currentRandom},
            {"reverse", currentReverse},
            {"nearly", currentNearly},
            {"prefix", currentPrefix}
        };

        for (const auto& dataset : datasets) {
            for (const std::string& algorithm : algorithms) {
                double time = tester.averageTimeMicroseconds(algorithm, dataset.second, repeats);
                unsigned long long comparisons = tester.averageCharComparisons(algorithm, dataset.second, repeats);

                std::cout << dataset.first << ','
                          << size << ','
                          << algorithm << ','
                          << time << ','
                          << comparisons << '\n';
            }
        }
    }

    return 0;
}