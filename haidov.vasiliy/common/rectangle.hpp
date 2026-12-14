#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <iostream>

#include "../common/shape.hpp"

namespace haidov
{
  class Rectangle: public Shape, rectangle_t
  {
  public:
    Rectangle(float width, float height, point_t pos);
    float getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t shift) noexcept override;
    void move(float shift_x, float shift_y) noexcept override;
    void scale(float coef) noexcept override;
    std::ostream &serialize(std::ostream &os) const noexcept override;
    Shape *clone() const override;
  };
}

#endif

