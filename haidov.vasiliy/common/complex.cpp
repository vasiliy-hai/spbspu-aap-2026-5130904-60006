#include "../common/complex.hpp"
#include <limits>

namespace haidov
{
  Complex::Complex() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  void Complex::swap(Complex &other) noexcept
  {
    Shape **const shapes = shapes_;
    const size_t count = size_;
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = shapes;
    other.size_ = count;
  }

  Complex::Complex(const Complex &other):
    Complex()
  {
    Complex copy;
    if (!other.empty())
    {
      copy.shapes_ = new Shape *[other.size_];
      for (size_t i = 0; i < other.size_; ++i)
      {
        copy.shapes_[i] = other.shapes_[i]->clone();
        ++copy.size_;
      }
    }
    swap(copy);
  }

  Complex::Complex(Complex &&other) noexcept:
    Complex()
  {
    swap(other);
  }

  Complex::~Complex()
  {
    clear();
  }

  Complex &Complex::operator=(const Complex &other)
  {
    if (this != &other)
    {
      Complex copy(other);
      swap(copy);
    }
    return *this;
  }

  Complex &Complex::operator=(Complex &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  void Complex::checkIndex(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid index");
    }
  }

  void Complex::preappend(const Shape &shape)
  {
    add(shape, 0);
  }

  void Complex::append(const Shape &shape)
  {
    add(shape, size_);
  }

  void Complex::add(const Shape &shape, size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid index");
    }
    Shape **const shapes = new Shape *[size_ + 1];
    try
    {
      shapes[index] = shape.clone();
    }
    catch (...)
    {
      delete[] shapes;
      throw;
    }
    for (size_t i = 0; i < index; ++i)
    {
      shapes[i] = shapes_[i];
    }
    for (size_t i = index; i < size_; ++i)
    {
      shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = shapes;
    ++size_;
  }

  Shape &Complex::first()
  {
    return at(0);
  }

  const Shape &Complex::first() const
  {
    return at(0);
  }

  Shape &Complex::last()
  {
    return at(size_ - 1);
  }

  const Shape &Complex::last() const
  {
    return at(size_ - 1);
  }

  Shape &Complex::at(size_t index)
  {
    checkIndex(index);
    return get(index);
  }

  const Shape &Complex::at(size_t index) const
  {
    checkIndex(index);
    return get(index);
  }

  Shape &Complex::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape &Complex::get(size_t index) const
  {
    return *shapes_[index];
  }

  void Complex::remove(size_t index)
  {
    checkIndex(index);
    delete shapes_[index];
    --size_;
    for (size_t i = index; i < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    shapes_[size_] = nullptr;
    if (empty())
    {
      clear();
    }
  }

  void Complex::dropFirst()
  {
    remove(0);
  }

  void Complex::dropLast()
  {
    remove(size_ - 1);
  }

  void Complex::clear() noexcept
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t Complex::size() const noexcept
  {
    return size_;
  }

  bool Complex::empty() const noexcept
  {
    return size_ == 0;
  }
}
