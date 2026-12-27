#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "../shape.hpp"

namespace zakirov
{
  class Ellipse final: public Shape
  {
  public:
    Ellipse(point_t pos, double radius_x, double radius_y);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    point_t pos_;
    double radius_x_;
    double radius_y_;
  };
}

#endif
