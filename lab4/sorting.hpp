#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <random>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {
namespace sorting {

namespace detail {

template <typename RandomIt, typename Value, typename Compare>
void mergeSortImpl(RandomIt first,
                   std::size_t left,
                   std::size_t right,
                   std::vector<Value>& buffer,
                   Compare& compare)
{
    if (right - left <= 1) {
        return;
    }

    const std::size_t middle = left + (right - left) / 2;

    mergeSortImpl(first, left, middle, buffer, compare);
    mergeSortImpl(first, middle, right, buffer, compare);

    std::size_t leftIndex = left;
    std::size_t rightIndex = middle;
    buffer.clear();

    while (leftIndex < middle && rightIndex < right) {
        if (compare(*(first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(rightIndex)),
                    *(first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(leftIndex)))) {
            buffer.push_back(*(first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(rightIndex)));
            ++rightIndex;
        } else {
            // При равных элементах сначала берём левый: сортировка остаётся устойчивой.
            buffer.push_back(*(first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(leftIndex)));
            ++leftIndex;
        }
    }

    while (leftIndex < middle) {
        buffer.push_back(*(first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(leftIndex)));
        ++leftIndex;
    }

    while (rightIndex < right) {
        buffer.push_back(*(first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(rightIndex)));
        ++rightIndex;
    }

    for (std::size_t index = 0; index < buffer.size(); ++index) {
        *(first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(left + index)) =
            std::move(buffer[index]);
    }
}

template <typename RandomIt, typename Compare>
bool isSorted(RandomIt first, std::size_t length, Compare& compare)
{
    for (std::size_t index = 1; index < length; ++index) {
        const auto current = first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(index);
        const auto previous = current - 1;

        if (compare(*current, *previous)) {
            return false;
        }
    }

    return true;
}

template <typename RandomIt>
void requireRandomAccessIterator()
{
    using Category = typename std::iterator_traits<RandomIt>::iterator_category;
    static_assert(
        std::is_base_of<std::random_access_iterator_tag, Category>::value,
        "Sorting functions require random-access iterators"
    );
}

} // namespace detail

// Сортировка слиянием для диапазона с итераторами произвольного доступа.
// Compare(a, b) должен возвращать true, если a должно стоять перед b.
template <typename RandomIt, typename Compare = std::less<>>
void mergeSort(RandomIt first, RandomIt last, Compare compare = Compare{})
{
    detail::requireRandomAccessIterator<RandomIt>();

    const auto distance = last - first;
    if (distance < 0) {
        throw std::invalid_argument("Invalid range for mergeSort");
    }

    const std::size_t length = static_cast<std::size_t>(distance);
    if (length < 2) {
        return;
    }

    using Value = typename std::iterator_traits<RandomIt>::value_type;
    std::vector<Value> buffer;
    buffer.reserve(length);

    detail::mergeSortImpl(first, 0, length, buffer, compare);
}

// Перегрузка для обычного C-массива.
template <typename T, std::size_t Size, typename Compare = std::less<>>
void mergeSort(T (&array)[Size], Compare compare = Compare{})
{
    mergeSort(array, array + Size, compare);
}

// Перегрузка для std::vector.
template <typename T, typename Allocator, typename Compare = std::less<>>
void mergeSort(std::vector<T, Allocator>& values, Compare compare = Compare{})
{
    mergeSort(values.begin(), values.end(), compare);
}

// Bozo Sort: пока диапазон не отсортирован, случайно меняются местами два элемента.
// maxAttempts ограничивает время работы, чтобы программа не зависла навсегда.
template <typename RandomIt, typename Compare = std::less<>>
void bozoSort(RandomIt first,
              RandomIt last,
              Compare compare = Compare{},
              std::size_t maxAttempts = 1000000)
{
    detail::requireRandomAccessIterator<RandomIt>();

    const auto distance = last - first;
    if (distance < 0) {
        throw std::invalid_argument("Invalid range for bozoSort");
    }

    const std::size_t length = static_cast<std::size_t>(distance);
    if (length < 2 || detail::isSorted(first, length, compare)) {
        return;
    }

    if (maxAttempts == 0) {
        throw std::runtime_error("Bozo Sort reached the maximum number of attempts");
    }

    std::random_device device;
    std::mt19937 engine(device());
    std::uniform_int_distribution<std::size_t> firstIndex(0, length - 1);
    std::uniform_int_distribution<std::size_t> secondIndex(0, length - 2);

    for (std::size_t attempt = 0; attempt < maxAttempts; ++attempt) {
        const std::size_t firstPosition = firstIndex(engine);
        std::size_t secondPosition = secondIndex(engine);

        // Выбираем два разных индекса.
        if (secondPosition >= firstPosition) {
            ++secondPosition;
        }

        std::iter_swap(
            first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(firstPosition),
            first + static_cast<typename std::iterator_traits<RandomIt>::difference_type>(secondPosition)
        );

        if (detail::isSorted(first, length, compare)) {
            return;
        }
    }

    throw std::runtime_error("Bozo Sort reached the maximum number of attempts");
}

// Перегрузка для обычного C-массива.
template <typename T, std::size_t Size, typename Compare = std::less<>>
void bozoSort(T (&array)[Size],
              Compare compare = Compare{},
              std::size_t maxAttempts = 1000000)
{
    bozoSort(array, array + Size, compare, maxAttempts);
}

// Перегрузка для std::vector.
template <typename T, typename Allocator, typename Compare = std::less<>>
void bozoSort(std::vector<T, Allocator>& values,
              Compare compare = Compare{},
              std::size_t maxAttempts = 1000000)
{
    bozoSort(values.begin(), values.end(), compare, maxAttempts);
}

} // namespace sorting
} // namespace lab4