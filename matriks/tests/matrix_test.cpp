#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "../matrix.hpp"

// Helper: membuat matriks dari daftar nilai, baris per baris
Matrix from_list(std::size_t rows, std::size_t cols, std::initializer_list<double> values)
{
    Matrix m(rows, cols);
    std::size_t i = 0;
    for (double v : values)
    {
        m(i / cols, i % cols) = v;
        ++i;
    }
    return m;
}

namespace
{
    void check(bool condition, const char *message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    template <typename Exception, typename Function>
    void check_throws(Function function, const char *message)
    {
        try
        {
            function();
        }
        catch (const Exception &)
        {
            return;
        }
        throw std::runtime_error(message);
    }
} // namespace

int main()
{
    try
    {
        Matrix m(2, 3, 4.0);
        check(m.rows() == 2u && m.cols() == 3u && m(1, 2) == 4.0, "basic matrix");
        check_throws<std::out_of_range>([&]
                                        { m(2, 0); }, "bounds check");

        Matrix a = from_list(2, 2, {1, 2, 3, 4});
        Matrix b = from_list(2, 2, {10, 20, 30, 40});
        check(a + b == from_list(2, 2, {11, 22, 33, 44}), "addition");
        check(from_list(2, 2, {10, 20, 30, 40}) - a ==
                  from_list(2, 2, {9, 18, 27, 36}),
              "subtraction");
        check_throws<std::invalid_argument>([&]
                                            { a + Matrix(2, 3); }, "addition dimensions");

        Matrix c = from_list(2, 3, {1, 2, 3, 4, 5, 6});
        Matrix d = from_list(3, 2, {7, 8, 9, 10, 11, 12});
        check(c * d == from_list(2, 2, {58, 64, 139, 154}), "multiplication");
        check_throws<std::invalid_argument>([&]
                                            { c *c; }, "multiplication dimensions");

        Matrix expected = from_list(2, 3, {2, 4, 6, 8, 10, 12});
        check(c * 2.0 == expected && 2.0 * c == expected, "scalar multiplication");
        check(a == from_list(2, 2, {1, 2, 3, 4}) && a != from_list(2, 2, {1, 2, 3, 5}), "comparison");

        std::ostringstream os;
        os << a;
        check(os.str() == "1 2\n3 4", "stream output");
    }
    catch (const std::exception &error)
    {
        std::cerr << "Test failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}