# IntVector

A dynamic array of integers, modeled after `std::vector<int>`.
The elements are stored in one block of heap memory, managed manually with `new[]` and `delete[]`.

It is the class version of the `IntArray` struct from last semester: constructor and
destructor replace `create()` and `destroy()`, and the members are private, so only the
class itself can change them.

## Class Diagram

```mermaid
classDiagram
    class IntVector {
        -int* data_
        -size_t size_
        -size_t capacity_
        +IntVector()
        +IntVector(const IntVector& other)
        +operator=(const IntVector& other) IntVector&
        +~IntVector()
        +size() size_t
        +capacity() size_t
        +empty() bool
        +push_back(int value) void
        +pop_back() int
        +insert(size_t index, int value) void
        +operator[](size_t index) int&
        +at(size_t index) int&
        +clear() void
        -grow() void
    }
```

Free functions in the namespace `container`:

```cpp
IntVector operator+(const IntVector& first, const IntVector& second);
std::ostream& operator<<(std::ostream& out, const IntVector& v);
```

## Functions

| Function | Description |
|---|---|
| `size()` | Number of stored elements |
| `capacity()` | Number of elements that fit into the allocated memory |
| `empty()` | `true` if the vector contains no elements |
| `push_back(int)` | Appends an element; doubles the capacity if the vector is full |
| `pop_back()` | Removes and returns the last element; throws `std::out_of_range` if empty |
| `insert(index, value)` | Inserts `value` before `index`; `index == size()` appends; throws `std::out_of_range` if `index > size()` |
| `operator[]` | Element access without bounds checking |
| `at()` | Element access with bounds checking; throws `std::out_of_range` if `index >= size()` |
| `clear()` | Removes all elements; the capacity stays the same |
| `operator+` | Concatenation: `[1, 2] + [3] == [1, 2, 3]`; the operands are not changed |
| `operator<<` | Prints the vector as `[1, 2, 3]` |

## Memory Management

**Growth:** when the vector is full, a new block with double the capacity is allocated
(capacity 0 becomes 1), the elements are copied over and the old block is deleted.

**Rule of Three:** the class owns its heap block, so it needs all three:

- **Destructor:** frees the block with `delete[]`.
- **Copy constructor:** `IntVector b(a);` gives `b` its own block with copies of the elements.
- **Copy assignment:** `b = a;` frees `b`'s old block and gives `b` its own copy of `a`'s elements.

Without them, copies would share one block: changing one would change the other, and the
block would be deleted twice.

## Build & Test

The tests are written with Catch2 v3 (amalgamated) using Test-Driven Development.

```bash
mkdir build && cd build
cmake ..
make -j4
make test
```
