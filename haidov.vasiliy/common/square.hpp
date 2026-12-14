#ifndef SQUARE_HPP
#define SQUARE_HPP

#include <iostream>

#include "../common/shape.hpp"

namespace haidov
{
  class Square: public Shape
  {
  public:
    Square(float width, point_t pos);
    float getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t shift) noexcept override;
    void move(float shift_x, float shift_y) noexcept override;
    void scale(float coef) noexcept override;
    std::ostream &serialize(std::ostream &os) const noexcept override;
    Shape *clone() const override;
  private:
    float width_;
    point_t pos_;
  };
}

#endif
