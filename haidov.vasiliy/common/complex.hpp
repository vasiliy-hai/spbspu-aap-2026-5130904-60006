#ifndef COMPLEX_HPP
#define COMPLEX_HPP

#include <iostream>

#include "../common/shape.hpp"

namespace haidov
{
  class Complex
  {
  public:
    Complex() noexcept;
    Complex(const Complex& other);
    Complex(Complex&& other) noexcept;
    ~Complex();
    Complex& operator=(const Complex& other);
    Complex& operator=(Complex&& other) noexcept;
    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(const Shape& shape, size_t index);
    const Shape& at(size_t index) const;
    Shape& at(size_t index);
    const Shape& get(size_t index) const;
    Shape& get(size_t index);
    const Shape& last() const;
    Shape& last();
    const Shape& first() const;
    Shape& first();
    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;
  private:
    Shape** shapes_;
    size_t size_;
    void checkIndex(size_t index) const;
    void swap(Complex& other) noexcept;
  };
}

#endif
