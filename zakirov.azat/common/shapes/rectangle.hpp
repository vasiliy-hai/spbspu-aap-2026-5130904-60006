#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "../shape.hpp"

namespace zakirov
{
  class Rectangle final: public Shape
  {
  public:
    Rectangle(double width, double height, point_t pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    rectangle_t rect_;
  };
}

#endif
