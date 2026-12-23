#pragma once

#include <vector>
#include <utility>
#include <ranges>
#include <algorithm>
#include <string>
#include <format>

#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/outOfRangeException.h"

template<typename T>
class Collection
{
private:
    std::vector<T> items;
public:
    // Возвращает константную ссылку на все элементы коллекции.
    const std::vector<T>& getAll() const { return items; }

    // Ищет элемент коллекции по идентификатору и возвращает указатель на найденный объект либо nullptr.
    T* findById(int idTemp)
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });

        if (it == items.end()) return nullptr;

        return &(*it);
    }
    // Ищет элемент коллекции по идентификатору и возвращает указатель на найденный объект либо nullptr.
    const T* findById(int idTemp) const
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });

        if (it == items.end()) return nullptr;

        return &(*it);
    }

    // Возвращает элемент коллекции по идентификатору; если элемент отсутствует, сообщает об ошибке.
    T& getById(int idTemp)
    {
        if (T* item = findById(idTemp))
            return *item;

        throw EntityNotFoundException(std::format("Entity with ID {} was not found", std::to_string(idTemp)));
    }

    // Возвращает элемент коллекции по идентификатору; если элемент отсутствует, сообщает об ошибке.
    const T& getById(int idTemp) const
    {
        if (const T* item = findById(idTemp))
            return *item;

        throw EntityNotFoundException(std::format("Entity with ID {} was not found", std::to_string(idTemp)));
    }

    // Добавляет объект в коллекцию, предварительно проверяя возможность его включения.
    bool add(T item)
    {
        if (findById(item.getId()) != nullptr) return false;

        items.push_back(std::move(item));

        return true;
    }
    // Удаляет из коллекции элемент с указанным идентификатором.
    bool removeById(int idTemp)
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });

        if (it == items.end()) return false;

        items.erase(it);
        return true;
    }

    // Заменяет существующий объект только после полной подготовки нового объекта
    // и проверки его корректности вызывающим кодом. Это позволяет выполнять изменения атомарно.
    // Заменяет элемент коллекции с заданным идентификатором новым объектом.
    bool replaceById(int idTemp, T replacement)
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });
        if (it == items.end())
            return false;

        *it = std::move(replacement);
        return true;
    }

    // Удаляет все элементы коллекции.
    void clear() { items.clear(); }

    // Возвращает итератор на первый элемент коллекции.
    auto begin() { return items.begin(); }
    // Возвращает итератор, обозначающий позицию после последнего элемента коллекции.
    auto end() { return items.end(); }

    // Возвращает итератор на первый элемент коллекции.
    auto begin() const { return items.begin(); }
    // Возвращает итератор, обозначающий позицию после последнего элемента коллекции.
    auto end() const { return items.end(); }

    // Обеспечивает доступ к элементу коллекции по указанному индексу.
    T& operator[](std::size_t index)
    {
        if (index >= items.size())
            throw OutOfRangeException("Going beyond the bounds of a collection");
        return	items[index];
    }
    // Обеспечивает доступ к элементу коллекции по указанному индексу.
    const T& operator[](std::size_t index) const
    {
        if (index >= items.size())
            throw OutOfRangeException("Going beyond the bounds of a collection");
        return items[index];
    }

    // Проверяет, не содержит ли коллекция элементов.
    bool empty() const { return items.empty(); }

    // Возвращает количество элементов коллекции.
    std::size_t size() const { return items.size(); }

    // Отбирает элементы коллекции, удовлетворяющие условию, заданному предикатом.
    template<typename Predicate>
    std::vector<T*> findIf(Predicate predicate)
    {
        std::vector<T*> result;

        for (auto& item : items)
        {
            if (predicate(item))
                result.push_back(&item);
        }

        return result;
    }
    // Отбирает элементы коллекции, удовлетворяющие условию, заданному предикатом.
    template<typename Predicate>
    std::vector<const T*> findIf(Predicate predicate) const
    {
        std::vector<const T*> result;

        for (const auto& item : items)
        {
            if (predicate(item))
                result.push_back(&item);
        }

        return result;
    }

    // Сортирует элементы коллекции по переданному критерию сравнения.
    template<typename Compare>
    void sort(Compare compare) { std::ranges::sort(items, compare); }
};