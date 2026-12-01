#include "vector.hpp"

#include <stdexcept>

namespace container
{
    IntVector::IntVector(const IntVector &other) : data_{nullptr}, size_{other.size_}, capacity_{other.capacity_}
    {
        if (capacity_ > 0)
            data_ = new int[capacity_];

        for (std::size_t i = 0; i < size_; i++)
            data_[i] = other.data_[i];
    }

    IntVector &IntVector::operator=(const IntVector &other)
    {
        if (this == &other)
            return *this;

        int *fresh = nullptr;
        if (other.capacity_ > 0)
            fresh = new int[other.capacity_];
        for (std::size_t i = 0; i < other.size_; i++)
            fresh[i] = other.data_[i];

        // Old memory no longer needed, free it and take over the new block.
        delete[] data_;
        data_ = fresh;
        size_ = other.size_;
        capacity_ = other.capacity_;

        return *this;
    }

    // delete[] (not delete) because the memory was allocated with new[]
    IntVector::~IntVector()
    {
        delete[] data_;
    }

    std::size_t IntVector::size() const { return size_; }
    std::size_t IntVector::capacity() const { return capacity_; }
    bool IntVector::empty() const { return size_ == 0; }

    void IntVector::grow()
    {
        std::size_t new_capacity = capacity_ == 0 ? 1 : 2 * capacity_;
        int *fresh = new int[new_capacity];
        for (std::size_t i = 0; i < size_; i++)
            fresh[i] = data_[i];

        delete[] data_;
        data_ = fresh;
        capacity_ = new_capacity;
    }

    void IntVector::push_back(int value)
    {
        if (size_ == capacity_)
            grow();
        data_[size_++] = value;
    }

    int IntVector::pop_back()
    {
        if (empty())
            throw std::out_of_range("empty IntVector pop_back");
        return data_[--size_];
    }

    void IntVector::insert(std::size_t index, int value)
    {
        if (index > size_)
            throw std::out_of_range("Index out of range for IntVector::insert");
        if (size_ == capacity_)
            grow();

        for (std::size_t i = size_; i > index; i--)
            data_[i] = data_[i - 1];

        data_[index] = value;
        size_++;
    }

    // No bounds check: fast, but an invalid index is undefined behaviour.
    int &IntVector::operator[](std::size_t index) { return data_[index]; }
    const int &IntVector::operator[](std::size_t index) const { return data_[index]; }

    // Bounds check against size_ (not capacity_): slots beyond size_ don't have valid elements.
    int &IntVector::at(std::size_t index)
    {
        if (index >= size_)
            throw std::out_of_range("IntVector::at: index out of range");
        return data_[index];
    }

    const int &IntVector::at(std::size_t index) const
    {
        if (index >= size_)
            throw std::out_of_range("IntVector::at: index out of range");
        return data_[index];
    }

    // Only size_ is reset: the memory stays allocated and is reused by push_back.
    void IntVector::clear() { size_ = 0; }

    // copy first into result, then push_back second
    IntVector operator+(const IntVector &first, const IntVector &second)
    {
        IntVector result(first);
        for (std::size_t i = 0; i < second.size(); i++)
            result.push_back(second[i]);
        return result;
    }

    std::ostream &operator<<(std::ostream &out, const IntVector &v)
    {
        out << '[';
        for (std::size_t i = 0; i < v.size(); i++)
        {
            if (i > 0)
                out << ", ";
            out << v[i];
        }
        return out << ']';
    }

} // namespace container
