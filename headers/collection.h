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
    const std::vector<T>& getAll() const { return items; }

    T* findById(int idTemp)
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });

        if (it == items.end()) return nullptr;

        return &(*it);
    }
    const T* findById(int idTemp) const
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });

        if (it == items.end()) return nullptr;

        return &(*it);
    }

    T& getById(int idTemp)
    {
        if (T* item = findById(idTemp))
            return *item;

        throw EntityNotFoundException(std::format("Entity with ID {} was not found", std::to_string(idTemp)));
    }

    const T& getById(int idTemp) const
    {
        if (const T* item = findById(idTemp))
            return *item;

        throw EntityNotFoundException(std::format("Entity with ID {} was not found", std::to_string(idTemp)));
    }

    bool add(T item)
    {
        if (findById(item.getId()) != nullptr) return false;

        items.push_back(std::move(item));

        return true;
    }
    bool removeById(int idTemp)
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });

        if (it == items.end()) return false;

        items.erase(it);
        return true;
    }

    // Заменяет существующий объект только после полной подготовки нового объекта
    // и проверки его корректности вызывающим кодом. Это позволяет выполнять изменения атомарно.
    bool replaceById(int idTemp, T replacement)
    {
        auto it = std::ranges::find_if(items, [idTemp](const auto& item){ return item.getId() == idTemp; });
        if (it == items.end())
            return false;

        *it = std::move(replacement);
        return true;
    }

    void clear() { items.clear(); }

    auto begin() { return items.begin(); }
    auto end() { return items.end(); }

    auto begin() const { return items.begin(); }
    auto end() const { return items.end(); }

    T& operator[](std::size_t index)
    {
        if (index >= items.size())
            throw OutOfRangeException("Going beyond the bounds of a collection");
        return	items[index];
    }
    const T& operator[](std::size_t index) const
    {
        if (index >= items.size())
            throw OutOfRangeException("Going beyond the bounds of a collection");
        return items[index];
    }

    bool empty() const { return items.empty(); }

    std::size_t size() const { return items.size(); }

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

    template<typename Compare>
    void sort(Compare compare) { std::ranges::sort(items, compare); }
};