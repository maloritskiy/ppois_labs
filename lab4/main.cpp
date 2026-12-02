#include <algorithm>
#include <array>
#include <chrono>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "orthogonal_digraph.hpp"
#include "sorting.hpp"
#include "student.hpp"

namespace {

int readChoice(const std::string& prompt)
{
    std::string line;

    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return 0;
        }

        std::istringstream input(line);
        int choice = 0;
        char extra = '\0';

        if ((input >> choice) && !(input >> extra)) {
            return choice;
        }

        std::cout << "Некорректный ввод. Введите целое число.\n";
    }
}

bool readText(const std::string& prompt, std::string& value)
{
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, value));
}

template <typename Iterator>
void printRange(Iterator first, Iterator last)
{
    bool firstValue = true;
    for (; first != last; ++first) {
        if (!firstValue) {
            std::cout << ", ";
        }
        std::cout << *first;
        firstValue = false;
    }
    std::cout << '\n';
}

enum class SortAlgorithm
{
    MergeSort = 1,
    BozoSort = 2,
    StandardSort = 3
};

const char* sortAlgorithmName(SortAlgorithm algorithm)
{
    switch (algorithm) {
    case SortAlgorithm::MergeSort:
        return "Merge Sort";
    case SortAlgorithm::BozoSort:
        return "Bozo Sort";
    case SortAlgorithm::StandardSort:
        return "std::sort";
    }
    return "Неизвестный алгоритм";
}

void printSortCharacteristics(SortAlgorithm algorithm)
{
    switch (algorithm) {
    case SortAlgorithm::MergeSort:
        std::cout << "Временная сложность: O(n log n) в лучшем, среднем и худшем случаях.\n"
                  << "Дополнительная память: O(n) для буфера слияния; рекурсия использует O(log n).\n";
        break;
    case SortAlgorithm::BozoSort:
        std::cout << "Временная сложность: случайная. Для различных элементов ожидаемое число\n"
                  << "обменов имеет факториальный порядок Θ(n!); каждая проверка — O(n),\n"
                  << "поэтому грубая верхняя оценка ожидаемой работы — O(n * n!).\n"
                  << "Без ограничения число попыток не ограничено; с лимитом K — O(K * n).\n"
                  << "Дополнительная память: O(1).\n";
        break;
    case SortAlgorithm::StandardSort:
        std::cout << "Временная сложность: O(n log n) сравнений.\n"
                  << "Дополнительная память: зависит от реализации стандартной библиотеки;\n"
                  << "обычно используется O(log n) памяти стека.\n";
        break;
    }
}

template <typename Iterator>
void applySort(Iterator first, Iterator last, SortAlgorithm algorithm)
{
    switch (algorithm) {
    case SortAlgorithm::MergeSort:
        lab4::sorting::mergeSort(first, last);
        break;
    case SortAlgorithm::BozoSort:
        lab4::sorting::bozoSort(first, last, std::less<>{}, 1000000);
        break;
    case SortAlgorithm::StandardSort:
        std::sort(first, last);
        break;
    }
}

template <typename Container>
void demonstrateSort(const std::string& containerName,
                     Container& values,
                     SortAlgorithm algorithm)
{
    auto first = std::begin(values);
    auto last = std::end(values);
    const auto elementCount = std::distance(first, last);

    std::cout << "\nКонтейнер: " << containerName << '\n'
              << "Количество элементов: " << elementCount << '\n'
              << "Алгоритм: " << sortAlgorithmName(algorithm) << '\n';

    std::cout << "До сортировки:    ";
    printRange(first, last);

    const auto start = std::chrono::steady_clock::now();
    bool completed = true;
    std::string errorMessage;
    try {
        applySort(first, last, algorithm);
    } catch (const std::exception& error) {
        completed = false;
        errorMessage = error.what();
    }
    const auto finish = std::chrono::steady_clock::now();
    const std::chrono::duration<double, std::micro> elapsed = finish - start;

    std::cout << "Время сортировки: " << std::fixed << std::setprecision(3)
              << elapsed.count() << " мкс\n";

    if (completed) {
        std::cout << "После сортировки: ";
        printRange(first, last);
    } else {
        std::cout << "Сортировка не завершена: " << errorMessage << '\n';
        std::cout << "Текущее состояние: ";
        printRange(first, last);
    }

    printSortCharacteristics(algorithm);
}

void runSelectedContainer(int containerChoice, SortAlgorithm algorithm)
{
    switch (containerChoice) {
    case 1: {
        int values[] = {6, 1, 5, 2, 4, 3};
        demonstrateSort("обычный C-массив int[6]", values, algorithm);
        break;
    }
    case 2: {
        std::array<int, 6> values = {6, 1, 5, 2, 4, 3};
        demonstrateSort("std::array<int, 6>", values, algorithm);
        break;
    }
    case 3: {
        std::vector<int> values = {6, 1, 5, 2, 4, 3};
        demonstrateSort("std::vector<int>", values, algorithm);
        break;
    }
    case 4: {
        std::deque<int> values = {6, 1, 5, 2, 4, 3};
        demonstrateSort("std::deque<int>", values, algorithm);
        break;
    }
    case 5: {
        std::vector<lab4::Student> values = {
            lab4::Student("Olga", 9.5),
            lab4::Student("Ivan", 7.4),
            lab4::Student("Maria", 9.2),
            lab4::Student("Alex", 8.5)
        };
        demonstrateSort("std::vector<Student>", values, algorithm);
        std::cout << "Правило сравнения Student: сначала средний балл, затем имя.\n";
        break;
    }
    default:
        std::cout << "Такого контейнера нет.\n";
        break;
    }
}

void sortingMenu()
{
    while (true) {
        std::cout << "\n    Сортировки\n"
                  << "1. Выбрать контейнер и алгоритм сортировки\n"
                  << "0. Назад\n";

        const int choice = readChoice("Выберите действие: ");
        if (choice == 0) {
            return;
        }
        if (choice != 1) {
            std::cout << "Такого пункта меню нет.\n";
            continue;
        }

        std::cout << "\nВыберите контейнер / тип данных:\n"
                  << "1. Обычный C-массив int[6]\n"
                  << "2. std::array<int, 6>\n"
                  << "3. std::vector<int>\n"
                  << "4. std::deque<int>\n"
                  << "5. std::vector<Student> (пользовательский тип)\n"
                  << "0. Назад\n";
        const int containerChoice = readChoice("Контейнер: ");
        if (containerChoice == 0) {
            continue;
        }
        if (containerChoice < 1 || containerChoice > 5) {
            std::cout << "Такого контейнера нет.\n";
            continue;
        }

        std::cout << "\nВыберите алгоритм:\n"
                  << "1. Merge Sort\n"
                  << "2. Bozo Sort\n"
                  << "3. std::sort (стандартная сортировка для сравнения)\n"
                  << "0. Назад\n";
        const int algorithmChoice = readChoice("Алгоритм: ");
        if (algorithmChoice == 0) {
            continue;
        }
        if (algorithmChoice < 1 || algorithmChoice > 3) {
            std::cout << "Такого алгоритма нет.\n";
            continue;
        }

        runSelectedContainer(containerChoice, static_cast<SortAlgorithm>(algorithmChoice));
    }
}

void showIncidentAndAdjacent(const lab4::OrthogonalDigraph<std::string>& graph,
                             const std::string& vertex)
{
    std::cout << "Исходящие смежные вершины: ";
    printRange(graph.adjacentVerticesBegin(vertex), graph.adjacentVerticesEnd(vertex));

    std::cout << "Те же вершины в обратном порядке: ";
    printRange(graph.adjacentVerticesRBegin(vertex), graph.adjacentVerticesREnd(vertex));

    std::cout << "Инцидентные рёбра (входящие, затем исходящие): ";
    bool firstEdge = true;
    for (auto edge = graph.incidentEdgesBegin(vertex);
         edge != graph.incidentEdgesEnd(vertex); ++edge) {
        const auto current = *edge;
        if (!firstEdge) {
            std::cout << ", ";
        }
        std::cout << current.first << " -> " << current.second;
        firstEdge = false;
    }
    if (firstEdge) {
        std::cout << "нет";
    }
    std::cout << '\n';

    std::cout << "Инцидентные рёбра в обратном порядке: ";
    firstEdge = true;
    for (auto edge = graph.incidentEdgesRBegin(vertex);
         edge != graph.incidentEdgesREnd(vertex); ++edge) {
        const auto current = *edge;
        if (!firstEdge) {
            std::cout << ", ";
        }
        std::cout << current.first << " -> " << current.second;
        firstEdge = false;
    }
    if (firstEdge) {
        std::cout << "нет";
    }
    std::cout << '\n';
}

void printGraph(const lab4::OrthogonalDigraph<std::string>& graph)
{
    std::cout << graph << '\n';

    std::cout << "Вершины в обратном порядке: ";
    printRange(graph.crbegin(), graph.crend());

    std::cout << "Рёбра в обратном порядке: ";
    bool firstEdge = true;
    for (auto edge = graph.edgesCRBegin(); edge != graph.edgesCREnd(); ++edge) {
        const auto current = *edge;
        if (!firstEdge) {
            std::cout << ", ";
        }
        std::cout << current.first << " -> " << current.second;
        firstEdge = false;
    }
    if (firstEdge) {
        std::cout << "нет";
    }
    std::cout << '\n';
}

void graphMenu()
{
    lab4::OrthogonalDigraph<std::string> graph;

    while (true) {
        std::cout << "\n   Ориентированный граф\n"
                  << "1. Добавить вершину\n"
                  << "2. Удалить вершину\n"
                  << "3. Добавить ребро\n"
                  << "4. Удалить ребро\n"
                  << "5. Показать количество вершин и рёбер\n"
                  << "6. Показать граф и обойти его итераторами\n"
                  << "7. Проверить наличие вершины и ребра\n"
                  << "8. Показать степени вершины\n"
                  << "9. Показать степень ребра\n"
                  << "10. Показать смежные вершины и инцидентные рёбра\n"
                  << "11. Очистить граф\n"
                  << "0. Назад\n";

        const int choice = readChoice("Выберите действие: ");
        if (choice == 0) {
            return;
        }

        std::string first;
        std::string second;

        try {
            switch (choice) {
            case 1:
                if (!readText("Название новой вершины: ", first)) {
                    return;
                }
                graph.addVertex(first);
                std::cout << "Вершина добавлена.\n";
                break;

            case 2:
                if (!readText("Название удаляемой вершины: ", first)) {
                    return;
                }
                graph.removeVertex(first);
                std::cout << "Вершина и связанные с ней рёбра удалены.\n";
                break;

            case 3:
                if (!readText("Начальная вершина: ", first) ||
                    !readText("Конечная вершина: ", second)) {
                    return;
                }
                graph.addEdge(first, second);
                std::cout << "Ребро добавлено.\n";
                break;

            case 4:
                if (!readText("Начальная вершина: ", first) ||
                    !readText("Конечная вершина: ", second)) {
                    return;
                }
                graph.removeEdge(first, second);
                std::cout << "Ребро удалено.\n";
                break;

            case 5:
                std::cout << "Количество вершин: " << graph.vertexCount() << '\n'
                          << "Количество рёбер: " << graph.edgeCount() << '\n';
                break;

            case 6:
                printGraph(graph);
                break;

            case 7:
                if (!readText("Название вершины: ", first)) {
                    return;
                }
                std::cout << (graph.hasVertex(first) ? "Вершина существует.\n"
                                                     : "Вершина не найдена.\n");
                if (!readText("Начальная вершина ребра: ", first) ||
                    !readText("Конечная вершина ребра: ", second)) {
                    return;
                }
                std::cout << (graph.hasEdge(first, second) ? "Ребро существует.\n"
                                                           : "Ребро не найдено.\n");
                break;

            case 8:
                if (!readText("Название вершины: ", first)) {
                    return;
                }
                std::cout << "Входящая степень: " << graph.inDegree(first) << '\n'
                          << "Исходящая степень: " << graph.outDegree(first) << '\n'
                          << "Общая степень: " << graph.vertexDegree(first) << '\n';
                break;

            case 9:
                if (!readText("Начальная вершина ребра: ", first) ||
                    !readText("Конечная вершина ребра: ", second)) {
                    return;
                }
                std::cout << "Степень ребра (число других рёбер с общей вершиной): "
                          << graph.edgeDegree(first, second) << '\n';
                break;

            case 10:
                if (!readText("Название вершины: ", first)) {
                    return;
                }
                showIncidentAndAdjacent(graph, first);
                break;

            case 11:
                graph.clear();
                std::cout << "Граф очищен.\n";
                break;

            default:
                std::cout << "Такого пункта меню нет.\n";
                break;
            }
        } catch (const std::exception& error) {
            std::cout << "Операция не выполнена: " << error.what() << '\n';
        }
    }
}

} // namespace

int main()
{
    while (true) {
        std::cout << "\n       Главное меню\n"
                  << "1. Алгоритмы сортировки\n"
                  << "2. Ориентированный граф\n"
                  << "0. Выход\n";

        const int choice = readChoice("Выберите раздел: ");
        switch (choice) {
        case 0:
            std::cout << "Завершение программы.\n";
            return 0;
        case 1:
            sortingMenu();
            break;
        case 2:
            graphMenu();
            break;
        default:
            std::cout << "Такого пункта меню нет.\n";
            break;
        }
    }
}