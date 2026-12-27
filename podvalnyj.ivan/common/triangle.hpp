#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "shape.hpp"

namespace podvalnyj
{
  class Triangle: public Shape
  {
  public:
    Triangle(point_t first, point_t second, point_t third);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t vertices_[3];
    point_t getCenter() const;
  };
}

#endif
