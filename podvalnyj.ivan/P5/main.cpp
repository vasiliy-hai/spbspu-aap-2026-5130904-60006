#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <iostream>
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"

namespace podvalnyj
{
  const int ERROR_INPUT = 1;
  const rectangle_t DEMO_RECTANGLE = {{2.0, 1.0}, 4.0, 2.0};
  const point_t TRIANGLE_FIRST = {0.0, 0.0};
  const point_t TRIANGLE_SECOND = {6.0, 0.0};
  const point_t TRIANGLE_THIRD = {0.0, 3.0};
  const point_t ELLIPSE_CENTER = {-3.0, 2.0};
  const double ELLIPSE_RADIUS_X = 2.0;
  const double ELLIPSE_RADIUS_Y = 1.0;

  void printFrame(std::ostream & output, const rectangle_t & frame)
  {
    output << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height;
  }

  void printShapes(std::ostream & output, Shape * const * shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const Shape & shape = *shapes[i];
      const double area = shape.getArea();
      const rectangle_t frame = shape.getFrameRect();
      output << area << ' ';
      printFrame(output, frame);
      output << '\n';
      total += area;
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }
    output << total << ' ';
    printFrame(output, {{(left + right) / 2, (bottom + top) / 2}, right - left, top - bottom});
    output << '\n';
  }

  void scaleShapes(Shape * const * shapes, std::size_t count, point_t pivot, double factor)
  {
    if (factor == 1.0)
    {
      return;
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      Shape & shape = *shapes[i];
      const point_t before = shape.getFrameRect().pos;
      shape.scale(factor);
      const point_t after = shape.getFrameRect().pos;
      const point_t target = {pivot.x + (before.x - pivot.x) * factor, pivot.y + (before.y - pivot.y) * factor};
      shape.move(target.x - after.x, target.y - after.y);
    }
  }

  bool readScaling(std::istream & input, point_t & pivot, double & factor)
  {
    if (!(input >> pivot.x >> pivot.y >> factor))
    {
      return false;
    }
    if (!std::isfinite(pivot.x) || !std::isfinite(pivot.y) || !std::isfinite(factor) || factor <= 0.0)
    {
      return false;
    }
    if (!input.eof())
    {
      input >> std::ws;
    }
    return input.eof() && !input.fail();
  }
}

int main()
{
  const podvalnyj::rectangle_t demo = podvalnyj::DEMO_RECTANGLE;
  podvalnyj::Rectangle rectangle(demo.pos, demo.width, demo.height);
  podvalnyj::Triangle triangle(podvalnyj::TRIANGLE_FIRST, podvalnyj::TRIANGLE_SECOND, podvalnyj::TRIANGLE_THIRD);
  podvalnyj::Ellipse ellipse(podvalnyj::ELLIPSE_CENTER, podvalnyj::ELLIPSE_RADIUS_X, podvalnyj::ELLIPSE_RADIUS_Y);
  podvalnyj::Shape * const shapes[] = {&rectangle, &triangle, &ellipse};
  const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

  podvalnyj::printShapes(std::cout, shapes, count);
  podvalnyj::point_t pivot = {0.0, 0.0};
  double factor = 0.0;
  if (!podvalnyj::readScaling(std::cin, pivot, factor))
  {
    std::cerr << "Error: invalid scaling parameters\n";
    return podvalnyj::ERROR_INPUT;
  }
  podvalnyj::scaleShapes(shapes, count, pivot, factor);
  podvalnyj::printShapes(std::cout, shapes, count);
  return 0;
}
