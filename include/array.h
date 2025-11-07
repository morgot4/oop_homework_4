#pragma once

#include <cstdlib>
#include <initializer_list>
#include <utility>
#include <memory>
#include <stdexcept>
#include <iostream>

namespace container {

template<class T>
class Array {
    size_t size_;
    size_t capacity_;
    std::shared_ptr<T[]> data_;
    
public:
    Array();
    Array(std::initializer_list<T> init);
    
    T& operator[](size_t pos);
    const T& operator[](size_t pos) const;
    
    T& Front() const;
    T& Back() const;
    T* Data() const noexcept;
    
    bool IsEmpty() const noexcept;
    size_t Size() const noexcept;
    size_t Capacity() const noexcept;
    
    void Reserve(size_t new_cap);
    void Clear() noexcept;
    void Insert(size_t pos, const T& value);
    void Erase(size_t begin_pos, size_t end_pos);
    void Erase(size_t pos);
    void PushBack(const T& value);
    void PopBack();
    
    ~Array() = default;
};

template<class T>
double TotalArea(const Array<std::shared_ptr<T>>& arr);

template<class T>
void PrintCenters(const Array<std::shared_ptr<T>>& arr);

template<class T>
void PrintAreas(const Array<std::shared_ptr<T>>& arr);

template<class T>
void PrintVertices(const Array<T>& arr);

}

#include "array.ipp"
