#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <iostream>

#include "../common/base-types.hpp"

namespace haidov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual float getArea() const noexcept = 0;
    virtual rectangle_t getFrameRect() const noexcept = 0;
    virtual void move(point_t shift) noexcept = 0;
    virtual void move(float shift_x, float shift_y) noexcept = 0;
    virtual void scale(float coef) noexcept = 0;
    virtual std::ostream &serialize(std::ostream &os) const noexcept = 0;
    friend std::ostream &operator<<(std::ostream &os, const Shape &shape)
    {
      return shape.serialize(os);
    }
    virtual Shape *clone() const = 0;
  };
}

#endif

