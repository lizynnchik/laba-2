#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <clocale>
#include <windows.h>

using namespace std;

const int N = 100;
const int SEARCH_RUNS = 10000;   // усреднение замеров поиска (этап 7)
const int SWAP_RUNS = 100000;    // усреднение замеров обмена (этап 8)

// ---------- Вспомогательные функции ----------

void printArray(const vector<int>& arr) {
    for (int i = 0; i < (int)arr.size(); ++i) {
        cout << arr[i] << " ";
        if ((i + 1) % 20 == 0) cout << "\n";
    }
    if (arr.size() % 20 != 0) cout << "\n";
}

long long measureUs(chrono::steady_clock::time_point t1,
                    chrono::steady_clock::time_point t2) {
    return chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
}

double measureNsAvg(chrono::steady_clock::time_point t1,
                    chrono::steady_clock::time_point t2,
                    int runs) {
    long long totalNs =
        chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();
    return static_cast<double>(totalNs) / runs;
}

// ---------- 4 простые сортировки O(n^2) ----------

void bubbleSort(vector<int>& arr) {
    int n = (int)arr.size();
    bool swapped;
    for (int i = 0; i < n - 1; ++i) {
        swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<int>& arr) {
    int n = (int)arr.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
        }
    }
}

void insertionSort(vector<int>& arr) {
    int n = (int)arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void shakerSort(vector<int>& arr) {
    int left = 0;
    int right = (int)arr.size() - 1;
    int lastSwap;
    while (left < right) {
        lastSwap = left;
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                lastSwap = i;
            }
        }
        right = lastSwap;

        lastSwap = right;
        for (int i = right; i > left; --i) {
            if (arr[i] < arr[i - 1]) {
                swap(arr[i], arr[i - 1]);
                lastSwap = i;
            }
        }
        left = lastSwap;
    }
}

// ---------- Эффективная сортировка O(n log n): QuickSort ----------

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; ++j) {
        if (arr[j] < pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void quickSortWrapper(vector<int>& arr) {
    if (!arr.empty()) {
        quickSort(arr, 0, (int)arr.size() - 1);
    }
}

// ---------- Поиск ----------

void findMinMax(const vector<int>& arr, int& mn, int& mx) {
    mn = arr[0];
    mx = arr[0];
    for (int i = 1; i < (int)arr.size(); ++i) {
        if (arr[i] < mn) mn = arr[i];
        if (arr[i] > mx) mx = arr[i];
    }
}

int linearSearch(const vector<int>& arr, int key) {
    for (int i = 0; i < (int)arr.size(); ++i) {
        if (arr[i] == key) return i;
    }
    return -1;
}

int binarySearch(const vector<int>& arr, int key) {
    int left = 0;
    int right = (int)arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == key) return mid;
        if (arr[mid] < key) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// Линейный подсчёт элементов < value
int countLessLinear(const vector<int>& arr, int value) {
    int count = 0;
    for (int x : arr) {
        if (x < value) ++count;
    }
    return count;
}

// Линейный подсчёт элементов > value
int countGreaterLinear(const vector<int>& arr, int value) {
    int count = 0;
    for (int x : arr) {
        if (x > value) ++count;
    }
    return count;
}

// Бинарный поиск границы: первый индекс, где arr[i] >= value (lower_bound)
int lowerBoundIndex(const vector<int>& sorted, int value) {
    int left = 0;
    int right = (int)sorted.size(); // exclusive
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (sorted[mid] < value) left = mid + 1;
        else right = mid;
    }
    return left;
}

// Бинарный поиск границы: первый индекс, где arr[i] > value (upper_bound)
int upperBoundIndex(const vector<int>& sorted, int value) {
    int left = 0;
    int right = (int)sorted.size();
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (sorted[mid] <= value) left = mid + 1;
        else right = mid;
    }
    return left;
}

// Количество < a через бинарный поиск границы
int countLessBinary(const vector<int>& sorted, int a) {
    return lowerBoundIndex(sorted, a);
}

// Количество > b через бинарный поиск границы
int countGreaterBinary(const vector<int>& sorted, int b) {
    return (int)sorted.size() - upperBoundIndex(sorted, b);
}

// Поиск индексов элементов, равных value
vector<int> findMatchingIndices(const vector<int>& arr, int value) {
    vector<int> indices;
    for (int i = 0; i < (int)arr.size(); ++i) {
        if (arr[i] == value) indices.push_back(i);
    }
    return indices;
}

void makeSortedCopy(const vector<int>& original, vector<int>& sorted) {
    sorted = original;
    quickSortWrapper(sorted);
}

// ---------- Пункты меню ----------

void createArray(vector<int>& arr, vector<int>& original) {
    cout << "\n=== 1. Создание массива ===\n";
    cout << "1 - случайные значения [-99; 99] (mt19937)\n";
    cout << "2 - ввод вручную\n";
    cout << "Выбор: ";
    int mode;
    cin >> mode;

    arr.assign(N, 0);

    if (mode == 2) {
        cout << "Введите " << N << " целых чисел:\n";
        for (int i = 0; i < N; ++i) {
            cout << "[" << i << "] = ";
            cin >> arr[i];
        }
    } else {
        // Этап 2: mt19937 + uniform_int_distribution
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> dist(-99, 99);
        for (int i = 0; i < N; ++i) {
            arr[i] = dist(gen);
        }
        cout << "Массив заполнен случайными значениями (mt19937).\n";
    }

    original = arr;
    cout << "Текущий массив:\n";
    printArray(arr);
}

void sortAndMeasure(vector<int>& arr, const vector<int>& original) {
    cout << "\n=== 2. Сортировки и замер времени ===\n";
    cout << "(каждая сортировка — на КОПИИ исходного массива)\n";

    if (original.empty()) {
        cout << "Сначала создайте массив (пункт 1).\n";
        return;
    }

    struct SortResult {
        const char* name;
        long long us;
    };
    vector<SortResult> results;
    vector<int> a;

    auto runSort = [&](const char* name, void (*sortFn)(vector<int>&)) {
        a = original; // копия исходного
        auto t1 = chrono::steady_clock::now();
        sortFn(a);
        auto t2 = chrono::steady_clock::now();
        long long us = measureUs(t1, t2);
        results.push_back({name, us});
        cout << name << ": " << us << " мкс\n";
    };

    runSort("Пузырьковая (Bubble) O(n^2)     ", bubbleSort);
    runSort("Выбором (Selection) O(n^2)     ", selectionSort);
    runSort("Вставками (Insertion) O(n^2)   ", insertionSort);
    runSort("Шейкерная (Shaker) O(n^2)      ", shakerSort);
    runSort("Быстрая (QuickSort) O(n log n) ", quickSortWrapper);

    // текущий массив = отсортированный (после QuickSort)
    arr = a;
    cout << "\nОтсортированный массив:\n";
    printArray(arr);

    cout << "\nСравнение:\n";
    long long best = results[0].us;
    const char* bestName = results[0].name;
    for (const auto& r : results) {
        if (r.us < best) {
            best = r.us;
            bestName = r.name;
        }
    }
    cout << "Самая быстрая: " << bestName << "(" << best << " мкс)\n";
    cout << "Ожидание: QuickSort обычно быстрее простых O(n^2).\n";
}

void findMinMaxTimed(const vector<int>& original, vector<int>& sorted) {
    cout << "\n=== 3. Поиск min / max ===\n";

    if (original.empty()) {
        cout << "Сначала создайте массив (пункт 1).\n";
        return;
    }

    int mn, mx;

    // Неотсортированный — один проход
    auto t1 = chrono::steady_clock::now();
    findMinMax(original, mn, mx);
    auto t2 = chrono::steady_clock::now();
    cout << "Неотсортированный (один проход): min = " << mn
         << ", max = " << mx
         << ", время = " << measureUs(t1, t2) << " мкс\n";

    if (sorted.empty() || !is_sorted(sorted.begin(), sorted.end())) {
        makeSortedCopy(original, sorted);
    }

    // Отсортированный: первый и последний
    t1 = chrono::steady_clock::now();
    mn = sorted.front();
    mx = sorted.back();
    t2 = chrono::steady_clock::now();
    cout << "Отсортированный (первый/последний): min = " << mn
         << ", max = " << mx
         << ", время = " << measureUs(t1, t2) << " мкс\n";

    cout << "В отсортированном массиве min/max берутся за O(1).\n";
}

void averageMinMax(const vector<int>& original, vector<int>& sorted) {
    cout << "\n=== 4. Среднее min и max, поиск совпадений ===\n";

    if (original.empty()) {
        cout << "Сначала создайте массив (пункт 1).\n";
        return;
    }

    int mn, mx;
    findMinMax(original, mn, mx);
    int avg = (int)lround((mn + mx) / 2.0);

    cout << "min = " << mn << ", max = " << mx
         << ", среднее (округление) = " << avg << "\n";

    // Замер в НЕОТСОРТИРОВАННОМ
    auto t1 = chrono::steady_clock::now();
    vector<int> idxUnsorted = findMatchingIndices(original, avg);
    auto t2 = chrono::steady_clock::now();
    long long timeUnsorted = measureUs(t1, t2);

    cout << "\nНеотсортированный массив:\n";
    cout << "  Индексы: ";
    if (idxUnsorted.empty()) cout << "(нет)";
    else for (int idx : idxUnsorted) cout << idx << " ";
    cout << "\n  Количество: " << idxUnsorted.size()
         << ", время: " << timeUnsorted << " мкс\n";

    if (sorted.empty() || !is_sorted(sorted.begin(), sorted.end())) {
        makeSortedCopy(original, sorted);
    }

    // Замер в ОТСОРТИРОВАННОМ
    t1 = chrono::steady_clock::now();
    vector<int> idxSorted = findMatchingIndices(sorted, avg);
    t2 = chrono::steady_clock::now();
    long long timeSorted = measureUs(t1, t2);

    cout << "\nОтсортированный массив:\n";
    cout << "  Индексы: ";
    if (idxSorted.empty()) cout << "(нет)";
    else for (int idx : idxSorted) cout << idx << " ";
    cout << "\n  Количество: " << idxSorted.size()
         << ", время: " << timeSorted << " мкс\n";
}

void countLessAndGreater(const vector<int>& original, vector<int>& sorted) {
    cout << "\n=== 5–6. Элементы < a и > b (отсортированный массив) ===\n";

    if (original.empty()) {
        cout << "Сначала создайте массив (пункт 1).\n";
        return;
    }

    if (sorted.empty() || !is_sorted(sorted.begin(), sorted.end())) {
        makeSortedCopy(original, sorted);
    }

    int a, b;
    cout << "Введите число a: ";
    cin >> a;
    cout << "Введите число b: ";
    cin >> b;

    // Линейный подсчёт
    auto t1 = chrono::steady_clock::now();
    int lessLin = countLessLinear(sorted, a);
    int greaterLin = countGreaterLinear(sorted, b);
    auto t2 = chrono::steady_clock::now();
    long long linTime = measureUs(t1, t2);

    // Бинарный подсчёт (через границы)
    t1 = chrono::steady_clock::now();
    int lessBin = countLessBinary(sorted, a);
    int greaterBin = countGreaterBinary(sorted, b);
    t2 = chrono::steady_clock::now();
    long long binTime = measureUs(t1, t2);

    cout << "\nЭлементов < " << a << ":\n";
    cout << "  линейно:  " << lessLin << "\n";
    cout << "  бинарно:  " << lessBin << "\n";

    cout << "Элементов > " << b << ":\n";
    cout << "  линейно:  " << greaterLin << "\n";
    cout << "  бинарно:  " << greaterBin << "\n";

    cout << "\nВремя линейного подсчёта: " << linTime << " мкс\n";
    cout << "Время бинарного подсчёта:  " << binTime << " мкс\n";
    cout << "(бинарный ищет границы за O(log n), линейный — за O(n))\n";
}

void searchCompare(const vector<int>& original, vector<int>& sorted) {
    cout << "\n=== 7. Бинарный поиск vs линейный ===\n";

    if (original.empty()) {
        cout << "Сначала создайте массив (пункт 1).\n";
        return;
    }

    if (sorted.empty() || !is_sorted(sorted.begin(), sorted.end())) {
        makeSortedCopy(original, sorted);
    }

    int key;
    cout << "Введите число для поиска: ";
    cin >> key;

    // Один проход — для результата (найден / не найден)
    int linIdx = linearSearch(original, key);
    int binIdx = binarySearch(sorted, key);

    // Усреднение по многим запускам (этап 7: N=100 — шумно)
    volatile int sink = 0; // чтобы компилятор не выкинул вызовы

    auto t1 = chrono::steady_clock::now();
    for (int r = 0; r < SEARCH_RUNS; ++r) {
        sink = linearSearch(original, key);
    }
    auto t2 = chrono::steady_clock::now();
    double linAvgNs = measureNsAvg(t1, t2, SEARCH_RUNS);

    t1 = chrono::steady_clock::now();
    for (int r = 0; r < SEARCH_RUNS; ++r) {
        sink = binarySearch(sorted, key);
    }
    t2 = chrono::steady_clock::now();
    double binAvgNs = measureNsAvg(t1, t2, SEARCH_RUNS);

    (void)sink;

    if (linIdx >= 0)
        cout << "Линейный: найден (индекс в исходном = " << linIdx << ")\n";
    else
        cout << "Линейный: не найден\n";

    if (binIdx >= 0)
        cout << "Бинарный: найден (индекс в отсортированном = " << binIdx << ")\n";
    else
        cout << "Бинарный: не найден\n";

    cout << "Усреднение по " << SEARCH_RUNS << " запускам:\n";
    cout << "  Линейный: " << linAvgNs << " нс/поиск\n";
    cout << "  Бинарный: " << binAvgNs << " нс/поиск\n";
    cout << "Бинарный требует отсортированный массив; сложность O(log n) vs O(n).\n";
}

void swapByIndex(vector<int>& arr) {
    cout << "\n=== 8. Обмен элементов по индексам ===\n";

    if (arr.empty()) {
        cout << "Сначала создайте массив (пункт 1).\n";
        return;
    }

    int i, j;
    cout << "Введите два индекса (0.." << N - 1 << "): ";
    cin >> i >> j;

    if (i < 0 || i >= N || j < 0 || j >= N) {
        cout << "Ошибка: индексы вне диапазона.\n";
        return;
    }

    cout << "До обмена: arr[" << i << "] = " << arr[i]
         << ", arr[" << j << "] = " << arr[j] << "\n";

    // Этап 8: один обмен очень быстрый — усредняем по циклу
    // Нечётное число итераций → после цикла элементы остаются обменянными
    auto t1 = chrono::steady_clock::now();
    for (int r = 0; r < SWAP_RUNS; ++r) {
        swap(arr[i], arr[j]);
    }
    auto t2 = chrono::steady_clock::now();
    double avgNs = measureNsAvg(t1, t2, SWAP_RUNS);

    // Если SWAP_RUNS чётный — вернуть обмен один раз для видимого результата
    if (SWAP_RUNS % 2 == 0) {
        swap(arr[i], arr[j]);
    }

    cout << "После обмена: arr[" << i << "] = " << arr[i]
         << ", arr[" << j << "] = " << arr[j] << "\n";
    cout << "Среднее время одного обмена (" << SWAP_RUNS << " итераций): "
         << avgNs << " нс\n";
}

void individualTask(vector<int>& arr) {
    cout << "\n=== 9. Индивидуальное задание ===\n";
    cout << "Поменять местами первую и вторую половины массива.\n";
    cout << "При нечётном N центральный элемент остаётся на месте.\n";

    if (arr.empty()) {
        cout << "Сначала создайте массив (пункт 1).\n";
        return;
    }

    cout << "До обмена половин:\n";
    printArray(arr);

    int n = (int)arr.size();
    int half = n / 2;

    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < half; ++i) {
        swap(arr[i], arr[n - half + i]);
    }
    auto t2 = chrono::steady_clock::now();

    cout << "После обмена половин:\n";
    printArray(arr);
    cout << "Время обмена половин: " << measureUs(t1, t2) << " мкс\n";

    int posFirst = 0;
    for (int k = 0; k < half; ++k) {
        if (arr[k] > 0) ++posFirst;
    }

    int negSecond = 0;
    for (int k = n - half; k < n; ++k) {
        if (arr[k] < 0) ++negSecond;
    }

    cout << "Положительных в первой половине: " << posFirst << "\n";
    cout << "Отрицательных во второй половине: " << negSecond << "\n";
}

void showMenu() {
    cout << "\n========== ЛАБОРАТОРНАЯ РАБОТА №2 ==========\n";
    cout << "1. Создать массив (случайный / вручную)\n";
    cout << "2. Сортировки + замер времени\n";
    cout << "3. Поиск min/max + замер времени\n";
    cout << "4. Среднее min/max, индексы совпадений\n";
    cout << "5. Элементы < a и > b (линейно + бинарно)\n";
    cout << "6. То же (повторный запуск п.5)\n";
    cout << "7. Бинарный поиск vs линейный\n";
    cout << "8. Обмен элементов по индексам\n";
    cout << "9. Индивидуальное задание (обмен половин)\n";
    cout << "0. Выход\n";
    cout << "============================================\n";
    cout << "Выбор: ";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    vector<int> arr;
    vector<int> original;
    vector<int> sorted;

    int choice = -1;
    while (choice != 0) {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                createArray(arr, original);
                sorted.clear();
                break;
            case 2:
                sortAndMeasure(arr, original);
                sorted = arr;
                break;
            case 3:
                findMinMaxTimed(original, sorted);
                break;
            case 4:
                averageMinMax(original, sorted);
                break;
            case 5:
            case 6:
                countLessAndGreater(original, sorted);
                break;
            case 7:
                searchCompare(original, sorted);
                break;
            case 8:
                if (arr.empty()) arr = original;
                swapByIndex(arr);
                break;
            case 9:
                if (arr.empty()) arr = original;
                individualTask(arr);
                break;
            case 0:
                cout << "Выход.\n";
                break;
            default:
                cout << "Неверный пункт меню.\n";
        }
    }

    return 0;
}
