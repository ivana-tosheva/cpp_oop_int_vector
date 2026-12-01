#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <cstddef>
#include <ostream>

namespace container
{

    class IntVector
    {
    public:
        IntVector() : data_{nullptr}, size_{0}, capacity_{0} {}
        IntVector(const IntVector &other);
        IntVector &operator=(const IntVector &other);
        ~IntVector();

        std::size_t size() const;
        std::size_t capacity() const;
        bool empty() const;

        void push_back(int value);
        int pop_back();
        void insert(std::size_t index, int value);

        // Element access without bounds checking (read and write).
        int &operator[](std::size_t index);
        // Element access without bounds checking (read only, for const vectors).
        const int &operator[](std::size_t index) const;
        // Element access with bounds checking; throws std::out_of_range (read and write).
        int &at(std::size_t index);
        // Element access with bounds checking; throws std::out_of_range (read only, for const vectors).
        const int &at(std::size_t index) const;

        // Removes all elements; the capacity stays the same.
        void clear();

    private:
        // Doubles the capacity: new block, copy elements, delete old block.
        void grow();

        int *data_;
        std::size_t size_;
        std::size_t capacity_;
    };

    IntVector operator+(const IntVector &first, const IntVector &second);
    std::ostream &operator<<(std::ostream &out, const IntVector &v);
}

#endif // VECTOR_HPP
