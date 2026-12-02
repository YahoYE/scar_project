#include "Benchmark.h"
#include "List.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <vector>
#include <cstring>

// Минимальная реализация динамического массива (если не подключается класс из ЛР №1)
struct DynamicArray
{
private:
    int* _data;
    int _size;
    int _capacity;

    void Resize(int newCapacity)
    {
        int* newData = new int[newCapacity];
        if (_size > 0)
        {
            std::memcpy(newData, _data, _size * sizeof(int));
        }
        delete[] _data;
        _data = newData;
        _capacity = newCapacity;
    }

public:
    DynamicArray(int initialCapacity = 16) : _size(0), _capacity(initialCapacity)
    {
        _data = new int[_capacity];
    }

    ~DynamicArray()
    {
        delete[] _data;
    }

    int GetSize() const { return _size; }

    void AddElement(int value, int index)
    {
        if (index < 0 || index > _size) return;
        if (_size >= _capacity)
        {
            Resize(_capacity * 2);
        }
        if (index < _size)
        {
            std::memmove(&_data[index + 1], &_data[index], (_size - index) * sizeof(int));
        }
        _data[index] = value;
        _size++;
    }

    void RemoveByIndex(int index)
    {
        if (index < 0 || index >= _size) return;
        if (index < _size - 1)
        {
            std::memmove(&_data[index], &_data[index + 1], (_size - index - 1) * sizeof(int));
        }
        _size--;
    }
};

using Clock = std::chrono::high_resolution_clock;

// Вспомогательная функция замера калибровочной операции (вставка/удаление в конец)
double MeasureListEndCalibration(List& list, int iterations)
{
    auto start = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        list.InsertAtEnd(1);
        list.RemoveNodeByIndex(list.GetSize() - 1);
    }
    auto end = Clock::now();
    return std::chrono::duration<double, std::micro>(end - start).count() / iterations;
}

double MeasureArrayEndCalibration(DynamicArray& arr, int iterations)
{
    auto start = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        arr.AddElement(1, arr.GetSize());
        arr.RemoveByIndex(arr.GetSize() - 1);
    }
    auto end = Clock::now();
    return std::chrono::duration<double, std::micro>(end - start).count() / iterations;
}

// 1. Вставка в начало
void BenchInsertBegin(int n, int iterations, double& arrUs, double& listUs)
{
    DynamicArray arr(n + 10);
    List list;
    for (int i = 0; i < n; ++i)
    {
        arr.AddElement(i, arr.GetSize());
        list.InsertAtEnd(i);
    }

    // Прогрев кэша
    for (int i = 0; i < 50; ++i)
    {
        arr.AddElement(1, 0);
        arr.RemoveByIndex(arr.GetSize() - 1);
        list.InsertAtBeginning(1);
        list.RemoveNodeByIndex(list.GetSize() - 1);
    }

    auto startArr = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        arr.AddElement(1, 0);
        arr.RemoveByIndex(arr.GetSize() - 1);
    }
    auto endArr = Clock::now();
    arrUs = std::chrono::duration<double, std::micro>(endArr - startArr).count() / iterations;

    auto startList = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        list.InsertAtBeginning(1);
        list.RemoveNodeByIndex(list.GetSize() - 1);
    }
    auto endList = Clock::now();
    listUs = std::chrono::duration<double, std::micro>(endList - startList).count() / iterations;
}

// 2. Вставка в конец
void BenchInsertEnd(int n, int iterations, double& arrUs, double& listUs)
{
    DynamicArray arr(n + iterations + 10);
    List list;
    for (int i = 0; i < n; ++i)
    {
        arr.AddElement(i, arr.GetSize());
        list.InsertAtEnd(i);
    }

    auto startArr = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        arr.AddElement(1, arr.GetSize());
    }
    auto endArr = Clock::now();
    arrUs = std::chrono::duration<double, std::micro>(endArr - startArr).count() / iterations;

    auto startList = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        list.InsertAtEnd(1);
    }
    auto endList = Clock::now();
    listUs = std::chrono::duration<double, std::micro>(endList - startList).count() / iterations;
}

// 3. Вставка в середину
void BenchInsertMiddle(int n, int iterations, double& arrUs, double& listUs)
{
    DynamicArray arr(n + 10);
    List list;
    for (int i = 0; i < n; ++i)
    {
        arr.AddElement(i, arr.GetSize());
        list.InsertAtEnd(i);
    }

    int mid = n / 2;

    auto startArr = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        arr.AddElement(1, mid);
        arr.RemoveByIndex(arr.GetSize() - 1);
    }
    auto endArr = Clock::now();
    arrUs = std::chrono::duration<double, std::micro>(endArr - startArr).count() / iterations;

    auto startList = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        list.AddNode(new Node(1), mid);
        list.RemoveNodeByIndex(list.GetSize() - 1);
    }
    auto endList = Clock::now();
    listUs = std::chrono::duration<double, std::micro>(endList - startList).count() / iterations;
}

// 4. Удаление из начала
void BenchRemoveBegin(int n, int iterations, double& arrUs, double& listUs)
{
    DynamicArray arr(n + 10);
    List list;
    for (int i = 0; i < n; ++i)
    {
        arr.AddElement(i, arr.GetSize());
        list.InsertAtEnd(i);
    }

    auto startArr = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        arr.RemoveByIndex(0);
        arr.AddElement(1, arr.GetSize());
    }
    auto endArr = Clock::now();
    arrUs = std::chrono::duration<double, std::micro>(endArr - startArr).count() / iterations;

    auto startList = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        list.RemoveNodeByIndex(0);
        list.InsertAtEnd(1);
    }
    auto endList = Clock::now();
    listUs = std::chrono::duration<double, std::micro>(endList - startList).count() / iterations;
}

// 5. Удаление из конца
void BenchRemoveEnd(int n, int iterations, double& arrUs, double& listUs)
{
    int safeIter = (iterations < n) ? iterations : n - 1;
    DynamicArray arr(n + 10);
    List list;
    for (int i = 0; i < n; ++i)
    {
        arr.AddElement(i, arr.GetSize());
        list.InsertAtEnd(i);
    }

    auto startArr = Clock::now();
    for (int i = 0; i < safeIter; ++i)
    {
        arr.RemoveByIndex(arr.GetSize() - 1);
    }
    auto endArr = Clock::now();
    arrUs = std::chrono::duration<double, std::micro>(endArr - startArr).count() / safeIter;

    auto startList = Clock::now();
    for (int i = 0; i < safeIter; ++i)
    {
        list.RemoveNodeByIndex(list.GetSize() - 1);
    }
    auto endList = Clock::now();
    listUs = std::chrono::duration<double, std::micro>(endList - startList).count() / safeIter;
}

// 6. Удаление из середины
void BenchRemoveMiddle(int n, int iterations, double& arrUs, double& listUs)
{
    DynamicArray arr(n + 10);
    List list;
    for (int i = 0; i < n; ++i)
    {
        arr.AddElement(i, arr.GetSize());
        list.InsertAtEnd(i);
    }

    int mid = n / 2;

    auto startArr = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        arr.RemoveByIndex(mid);
        arr.AddElement(1, arr.GetSize());
    }
    auto endArr = Clock::now();
    arrUs = std::chrono::duration<double, std::micro>(endArr - startArr).count() / iterations;

    auto startList = Clock::now();
    for (int i = 0; i < iterations; ++i)
    {
        list.RemoveNodeByIndex(mid);
        list.InsertAtEnd(1);
    }
    auto endList = Clock::now();
    listUs = std::chrono::duration<double, std::micro>(endList - startList).count() / iterations;
}

void PrintTableHeader(const char* title)
{
    std::cout << "\n=== " << title << " ===\n";
    std::cout << std::setw(10) << "N"
              << " | " << std::setw(18) << "DynamicArray (us)"
              << " | " << std::setw(18) << "DoublyList (us)" << "\n";
    std::cout << "----------------------------------------------------\n";
}

void RunFullBenchmark()
{
    std::vector<int> mainSizes = { 100, 1000, 10000, 50000, 100000 };
    std::vector<int> smallSizes = { 20, 40, 60, 80, 100 };

    std::cout << std::fixed << std::setprecision(4);

    // 1. Вставка в начало
    PrintTableHeader("1. Insert at Beginning");
    for (int n : mainSizes)
    {
        int iters = (n >= 50000) ? 500 : 2000;
        double a, l;
        BenchInsertBegin(n, iters, a, l);
        std::cout << std::setw(10) << n << " | " << std::setw(18) << a << " | " << std::setw(18) << l << "\n";
    }

    // 2. Вставка в конец
    PrintTableHeader("2. Insert at End");
    for (int n : mainSizes)
    {
        double a, l;
        BenchInsertEnd(n, 5000, a, l);
        std::cout << std::setw(10) << n << " | " << std::setw(18) << a << " | " << std::setw(18) << l << "\n";
    }

    // 3а. Вставка в середину (основной диапазон)
    PrintTableHeader("3a. Insert at Middle (Main)");
    for (int n : mainSizes)
    {
        int iters = (n >= 50000) ? 500 : 2000;
        double a, l;
        BenchInsertMiddle(n, iters, a, l);
        std::cout << std::setw(10) << n << " | " << std::setw(18) << a << " | " << std::setw(18) << l << "\n";
    }

    // 3б. Вставка в середину (шаг 20..100 по методичке)
    PrintTableHeader("3b. Insert at Middle (Step 20..100)");
    for (int n : smallSizes)
    {
        double a, l;
        BenchInsertMiddle(n, 10000, a, l);
        std::cout << std::setw(10) << n << " | " << std::setw(18) << a << " | " << std::setw(18) << l << "\n";
    }

    // 4. Удаление из начала
    PrintTableHeader("4. Remove from Beginning");
    for (int n : mainSizes)
    {
        int iters = (n >= 50000) ? 500 : 2000;
        double a, l;
        BenchRemoveBegin(n, iters, a, l);
        std::cout << std::setw(10) << n << " | " << std::setw(18) << a << " | " << std::setw(18) << l << "\n";
    }

    // 5. Удаление из конца
    PrintTableHeader("5. Remove from End");
    for (int n : mainSizes)
    {
        double a, l;
        BenchRemoveEnd(n, 5000, a, l);
        std::cout << std::setw(10) << n << " | " << std::setw(18) << a << " | " << std::setw(18) << l << "\n";
    }

    // 6. Удаление из середины
    PrintTableHeader("6. Remove from Middle");
    for (int n : mainSizes)
    {
        int iters = (n >= 50000) ? 500 : 2000;
        double a, l;
        BenchRemoveMiddle(n, iters, a, l);
        std::cout << std::setw(10) << n << " | " << std::setw(18) << a << " | " << std::setw(18) << l << "\n";
    }
}