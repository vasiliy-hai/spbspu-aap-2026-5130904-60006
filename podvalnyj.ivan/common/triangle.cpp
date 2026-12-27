#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

podvalnyj::Triangle::Triangle(point_t first, point_t second, point_t third):
  vertices_{first, second, third}
{
  const double area = getArea();
  if (!(area > 0.0) || !std::isfinite(area))
  {
    throw std::invalid_argument("Invalid triangle");
  }
}

double podvalnyj::Triangle::getArea() const
{
  const point_t a = vertices_[0];
  const point_t b = vertices_[1];
  const point_t c = vertices_[2];
  return std::abs((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x)) / 2;
}

podvalnyj::rectangle_t podvalnyj::Triangle::getFrameRect() const
{
  const double left = std::min({vertices_[0].x, vertices_[1].x, vertices_[2].x});
  const double right = std::max({vertices_[0].x, vertices_[1].x, vertices_[2].x});
  const double bottom = std::min({vertices_[0].y, vertices_[1].y, vertices_[2].y});
  const double top = std::max({vertices_[0].y, vertices_[1].y, vertices_[2].y});
  return {{(left + right) / 2, (bottom + top) / 2}, right - left, top - bottom};
}

podvalnyj::point_t podvalnyj::Triangle::getCenter() const
{
  const double x = (vertices_[0].x + vertices_[1].x + vertices_[2].x) / 3;
  const double y = (vertices_[0].y + vertices_[1].y + vertices_[2].y) / 3;
  return {x, y};
}

void podvalnyj::Triangle::move(point_t pos)
{
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void podvalnyj::Triangle::move(double dx, double dy)
{
  for (point_t & vertex : vertices_)
  {
    vertex.x += dx;
    vertex.y += dy;
  }
}

void podvalnyj::Triangle::scale(double factor)
{
  if (!(factor > 0.0) || !std::isfinite(factor))
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getCenter();
  for (point_t & vertex : vertices_)
  {
    vertex.x = center.x + (vertex.x - center.x) * factor;
    vertex.y = center.y + (vertex.y - center.y) * factor;
  }
}
