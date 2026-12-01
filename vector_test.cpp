#include "catch_amalgamated.hpp"
#include "vector.hpp"

#include <sstream>
#include <stdexcept>

using container::IntVector;

static IntVector make(std::initializer_list<int> values) {
    IntVector v;
    for (int x : values)
        v.push_back(x);
    return v;
}

static std::string str(const IntVector& v) {
    std::ostringstream out;
    out << v;
    return out.str();
}

TEST_CASE("A new vector is empty", "[basic]") {
    IntVector v;
    REQUIRE(v.size() == 0);
    REQUIRE(v.capacity() == 0);
    REQUIRE(v.empty());
}

TEST_CASE("push_back appends elements", "[basic]") {
    IntVector v;
    v.push_back(10);
    v.push_back(20);

    REQUIRE(v.size() == 2);
    REQUIRE_FALSE(v.empty());
    REQUIRE(v[0] == 10);
    REQUIRE(v[1] == 20);
}

TEST_CASE("pop_back removes and returns the last element", "[basic]") {
    IntVector v;
    v.push_back(1);
    v.push_back(2);

    REQUIRE(v.pop_back() == 2);
    REQUIRE(v.size() == 1);
    REQUIRE(v.pop_back() == 1);
    REQUIRE(v.empty());
}

TEST_CASE("pop_back on an empty vector throws", "[basic]") {
    IntVector v;
    REQUIRE_THROWS_AS(v.pop_back(), std::out_of_range);
}

TEST_CASE("clear removes elements but keeps capacity", "[basic]") {
    IntVector v;
    for (int i = 0; i < 5; ++i)
        v.push_back(i);
    std::size_t cap = v.capacity();

    v.clear();

    REQUIRE(v.empty());
    REQUIRE(v.capacity() == cap);
}

TEST_CASE("A cleared vector can be reused", "[basic]") {
    IntVector v;
    v.push_back(1);
    v.clear();
    v.push_back(42);

    REQUIRE(v.size() == 1);
    REQUIRE(v[0] == 42);
}

TEST_CASE("operator[] allows reading and writing", "[access]") {
    IntVector v;
    v.push_back(1);
    v.push_back(2);

    v[1] = 99;

    REQUIRE(v[0] == 1);
    REQUIRE(v[1] == 99);
}

TEST_CASE("at allows reading and writing within bounds", "[access]") {
    IntVector v;
    v.push_back(5);

    v.at(0) = 7;

    REQUIRE(v.at(0) == 7);
}

TEST_CASE("at throws for index >= size", "[access]") {
    IntVector v;
    REQUIRE_THROWS_AS(v.at(0), std::out_of_range);

    v.push_back(1);
    REQUIRE_NOTHROW(v.at(0));
    REQUIRE_THROWS_AS(v.at(1), std::out_of_range);
}

TEST_CASE("at checks size, not capacity", "[access]") {
    IntVector v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);  // capacity is now 4

    REQUIRE(v.capacity() > v.size());
    REQUIRE_THROWS_AS(v.at(3), std::out_of_range);
}

TEST_CASE("Access works on a const vector", "[access]") {
    IntVector v;
    v.push_back(3);
    const IntVector& c = v;

    REQUIRE(c[0] == 3);
    REQUIRE(c.at(0) == 3);
    REQUIRE_THROWS_AS(c.at(1), std::out_of_range);
}

TEST_CASE("First push_back allocates capacity 1", "[growth]") {
    IntVector v;
    v.push_back(1);
    REQUIRE(v.capacity() == 1);
}

TEST_CASE("Capacity doubles when the vector is full", "[growth]") {
    IntVector v;
    const std::size_t expected[] = {1, 2, 4, 4, 8, 8, 8, 8, 16};

    for (std::size_t i = 0; i < 9; ++i) {
        v.push_back(static_cast<int>(i));
        REQUIRE(v.capacity() == expected[i]);
    }
}

TEST_CASE("Elements survive reallocation", "[growth]") {
    IntVector v;
    for (int i = 0; i < 1000; ++i)
        v.push_back(i * 3);

    REQUIRE(v.size() == 1000);
    for (int i = 0; i < 1000; ++i)
        REQUIRE(v[i] == i * 3);
}

TEST_CASE("pop_back does not shrink capacity", "[growth]") {
    IntVector v;
    for (int i = 0; i < 4; ++i)
        v.push_back(i);

    v.pop_back();
    v.pop_back();

    REQUIRE(v.capacity() == 4);
}

TEST_CASE("Copy constructor copies all elements", "[copy]") {
    IntVector a = make({1, 2, 3});
    IntVector b(a);

    REQUIRE(b.size() == 3);
    REQUIRE(b[0] == 1);
    REQUIRE(b[1] == 2);
    REQUIRE(b[2] == 3);
}

TEST_CASE("Copy constructor creates a deep copy", "[copy]") {
    IntVector a = make({1, 2, 3});
    IntVector b(a);

    b[0] = 100;
    b.push_back(4);

    REQUIRE(a[0] == 1);
    REQUIRE(a.size() == 3);
}

TEST_CASE("Copying an empty vector", "[copy]") {
    IntVector a;
    IntVector b(a);

    REQUIRE(b.empty());
    b.push_back(1);
    REQUIRE(b[0] == 1);
}

TEST_CASE("Copy assignment creates a deep copy", "[copy]") {
    IntVector a = make({1, 2, 3});
    IntVector b = make({9});

    b = a;
    REQUIRE(b.size() == 3);
    REQUIRE(b[2] == 3);

    b[2] = 30;
    REQUIRE(a[2] == 3);
}

TEST_CASE("Self-assignment leaves the vector unchanged", "[copy]") {
    IntVector a = make({1, 2});
    IntVector& ref = a;

    a = ref;

    REQUIRE(a.size() == 2);
    REQUIRE(a[0] == 1);
    REQUIRE(a[1] == 2);
}

TEST_CASE("Copy assignment returns *this for chaining", "[copy]") {
    IntVector a = make({5});
    IntVector b, c;

    c = b = a;

    REQUIRE(c.size() == 1);
    REQUIRE(c[0] == 5);
}

TEST_CASE("operator<< prints the elements", "[operators]") {
    REQUIRE(str(IntVector{}) == "[]");
    REQUIRE(str(make({7})) == "[7]");
    REQUIRE(str(make({1, -2, 3})) == "[1, -2, 3]");
}

TEST_CASE("operator<< returns the stream for chaining", "[operators]") {
    std::ostringstream out;
    out << make({1}) << " " << make({2});
    REQUIRE(out.str() == "[1] [2]");
}

TEST_CASE("operator+ concatenates two vectors", "[operators]") {
    IntVector result = make({1, 2}) + make({3, 4, 5});
    REQUIRE(str(result) == "[1, 2, 3, 4, 5]");
}

TEST_CASE("operator+ leaves the operands unchanged", "[operators]") {
    IntVector a = make({1, 2});
    IntVector b = make({3});

    IntVector c = a + b;
    c[0] = 100;

    REQUIRE(str(a) == "[1, 2]");
    REQUIRE(str(b) == "[3]");
}

TEST_CASE("operator+ with empty vectors", "[operators]") {
    IntVector empty;
    IntVector a = make({1, 2});

    REQUIRE(str(empty + empty) == "[]");
    REQUIRE(str(a + empty) == "[1, 2]");
    REQUIRE(str(empty + a) == "[1, 2]");
}

TEST_CASE("A vector can be concatenated with itself", "[operators]") {
    IntVector a = make({1, 2});
    REQUIRE(str(a + a) == "[1, 2, 1, 2]");
}

TEST_CASE("insert at the front shifts all elements", "[insert]") {
    IntVector v = make({2, 3});
    v.insert(0, 1);
    REQUIRE(str(v) == "[1, 2, 3]");
}

TEST_CASE("insert in the middle", "[insert]") {
    IntVector v = make({1, 3});
    v.insert(1, 2);
    REQUIRE(str(v) == "[1, 2, 3]");
}

TEST_CASE("insert at index size appends", "[insert]") {
    IntVector v = make({1, 2});
    v.insert(2, 3);
    REQUIRE(str(v) == "[1, 2, 3]");
}

TEST_CASE("insert into an empty vector", "[insert]") {
    IntVector v;
    v.insert(0, 42);
    REQUIRE(v.size() == 1);
    REQUIRE(v[0] == 42);
}

TEST_CASE("insert grows the capacity when full", "[insert]") {
    IntVector v = make({1, 2});
    REQUIRE(v.capacity() == 2);

    v.insert(1, 9);

    REQUIRE(v.capacity() == 4);
    REQUIRE(str(v) == "[1, 9, 2]");
}

TEST_CASE("insert with index > size throws", "[insert]") {
    IntVector v = make({1, 2});
    REQUIRE_THROWS_AS(v.insert(3, 0), std::out_of_range);
    REQUIRE(str(v) == "[1, 2]");
}
