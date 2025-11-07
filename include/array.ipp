namespace container {

template<class T>
Array<T>::Array() : size_(0), capacity_(0), data_(nullptr) {}

template<class T>
Array<T>::Array(std::initializer_list<T> init) 
    : size_(init.size()), capacity_(init.size()) {
    if (size_ > 0) {
        data_ = std::shared_ptr<T[]>(new T[size_]);
        size_t idx = 0;
        for (const auto& item : init) {
            data_[idx++] = item;
        }
    }
}

template<class T>
T& Array<T>::operator[](size_t pos) {
    if (pos >= size_) {
        throw std::out_of_range("index out of bounds");
    }
    return data_[pos];
}

template<class T>
const T& Array<T>::operator[](size_t pos) const {
    if (pos >= size_) {
        throw std::out_of_range("index out of bounds");
    }
    return data_[pos];
}

template<class T>
T& Array<T>::Front() const {
    if (size_ == 0) {
        throw std::out_of_range("array is empty");
    }
    return data_[0];
}

template<class T>
T& Array<T>::Back() const {
    if (size_ == 0) {
        throw std::out_of_range("array is empty");
    }
    return data_[size_ - 1];
}

template<class T>
T* Array<T>::Data() const noexcept {
    return data_.get();
}

template<class T>
bool Array<T>::IsEmpty() const noexcept {
    return size_ == 0;
}

template<class T>
size_t Array<T>::Size() const noexcept {
    return size_;
}

template<class T>
size_t Array<T>::Capacity() const noexcept {
    return capacity_;
}

template<class T>
void Array<T>::Reserve(size_t new_cap) {
    if (new_cap <= capacity_) return;
    
    std::shared_ptr<T[]> new_data(new T[new_cap]);
    
    for (size_t i = 0; i < size_; ++i) {
        new_data[i] = std::move(data_[i]);
    }
    
    data_ = new_data;
    capacity_ = new_cap;
}

template<class T>
void Array<T>::Clear() noexcept {
    data_.reset();
    size_ = 0;
    capacity_ = 0;
}

template<class T>
void Array<T>::Insert(size_t pos, const T& value) {
    if (size_ == capacity_) {
        Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    
    if (pos >= size_) {
        PushBack(value);
        return;
    }
    
    for (size_t i = size_; i > pos; --i) {
        data_[i] = std::move(data_[i - 1]);
    }
    data_[pos] = value;
    ++size_;
}

template<class T>
void Array<T>::Erase(size_t begin_pos, size_t end_pos) {
    if (begin_pos >= end_pos || end_pos > size_) return;
    
    size_t shift = end_pos - begin_pos;
    for (size_t i = end_pos; i < size_; ++i) {
        data_[begin_pos + i - end_pos] = std::move(data_[i]);
    }
    size_ -= shift;
}

template<class T>
void Array<T>::Erase(size_t pos) {
    Erase(pos, pos + 1);
}

template<class T>
void Array<T>::PushBack(const T& value) {
    if (size_ == capacity_) {
        Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_++] = value;
}

template<class T>
void Array<T>::PopBack() {
    if (size_ > 0) --size_;
}

template<class T>
double TotalArea(const Array<std::shared_ptr<T>>& arr) {
    double total = 0;
    for (size_t i = 0; i < arr.Size(); ++i) {
        total += arr[i]->Area();
    }
    return total;
}

template<class T>
void PrintCenters(const Array<std::shared_ptr<T>>& arr) {
    for (size_t i = 0; i < arr.Size(); ++i) {
        std::cout << "Figure center " << (i + 1) << ": " << arr[i]->Center() << "\n";
    }
}

template<class T>
void PrintAreas(const Array<std::shared_ptr<T>>& arr) {
    for (size_t i = 0; i < arr.Size(); ++i) {
        std::cout << "Figure area " << (i + 1) << ": " << arr[i]->Area() << "\n";
    }
}

template<class T>
void PrintVertices(const Array<T>& arr) {
    for (size_t i = 0; i < arr.Size(); ++i) {
        std::cout << "Figure " << (i + 1) << ": " << arr[i] << "\n";
    }
}

}

