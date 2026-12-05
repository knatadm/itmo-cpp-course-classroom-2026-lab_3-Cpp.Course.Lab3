#include "lab3/body/body.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace lab3::body
{

namespace
{

constexpr double pi = 3.14159265358979323846;

double check_positive(double value, const char* name)
{
    if (!std::isfinite(value) || value <= 0.0)
    {
        throw std::invalid_argument(std::string(name) + " must be positive and finite");
    }

    return value;
}

} // namespace

std::string format_number(double value, int precision)
{
    std::ostringstream out;
    out << std::setprecision(precision) << value;
    std::string text = out.str();

    const bool is_plain_number = text.find_first_of(".eEn") == std::string::npos;
    if (is_plain_number)
    {
        text += ".0";
    }

    return text;
}

double RigidBody::mass() const
{
    return volume() * density();
}

Sphere::Sphere(double radius, double density)
    : radius_(check_positive(radius, "Radius")), density_(check_positive(density, "Density"))
{
}

double Sphere::volume() const
{
    return (4.0 / 3.0) * pi * radius_ * radius_ * radius_;
}

double Sphere::density() const
{
    return density_;
}

std::string Sphere::description() const
{
    return "Sphere: r=" + format_number(radius_) + ", density=" + format_number(density_);
}

Box::Box(double width, double height, double depth, double density)
    : width_(check_positive(width, "Width")), height_(check_positive(height, "Height")),
      depth_(check_positive(depth, "Depth")), density_(check_positive(density, "Density"))
{
}

double Box::volume() const
{
    return width_ * height_ * depth_;
}

double Box::density() const
{
    return density_;
}

std::string Box::description() const
{
    return "Parallelepiped: " + format_number(width_) + "x" + format_number(height_) + "x" + format_number(depth_) +
           ", density=" + format_number(density_);
}

Cylinder::Cylinder(double radius, double height, double density)
    : radius_(check_positive(radius, "Radius")), height_(check_positive(height, "Height")),
      density_(check_positive(density, "Density"))
{
}

double Cylinder::volume() const
{
    return pi * radius_ * radius_ * height_;
}

double Cylinder::density() const
{
    return density_;
}

std::string Cylinder::description() const
{
    return "Cylinder: r=" + format_number(radius_) + ", height=" + format_number(height_) +
           ", density=" + format_number(density_);
}

void World::add(std::unique_ptr<RigidBody> body)
{
    if (!body)
    {
        throw std::invalid_argument("Cannot add a null body");
    }

    bodies_.push_back(std::move(body));
}

std::size_t World::count() const
{
    return bodies_.size();
}

double World::total_mass() const
{
    double result = 0.0;

    for (const auto& body : bodies_)
    {
        result += body->mass();
    }

    return result;
}

double World::total_volume() const
{
    double result = 0.0;

    for (const auto& body : bodies_)
    {
        result += body->volume();
    }

    return result;
}

double World::average_mass() const
{
    if (bodies_.empty())
    {
        return 0.0;
    }

    return total_mass() / static_cast<double>(count());
}

double World::average_density() const
{
    const double volume = total_volume();

    if (volume == 0.0)
    {
        return 0.0;
    }

    return total_mass() / volume;
}

double World::min_mass() const
{
    if (bodies_.empty())
    {
        return 0.0;
    }

    double result = bodies_.front()->mass();

    for (const auto& body : bodies_)
    {
        result = std::min(result, body->mass());
    }

    return result;
}

double World::max_mass() const
{
    if (bodies_.empty())
    {
        return 0.0;
    }

    double result = bodies_.front()->mass();

    for (const auto& body : bodies_)
    {
        result = std::max(result, body->mass());
    }

    return result;
}

double World::min_volume() const
{
    if (bodies_.empty())
    {
        return 0.0;
    }

    double result = bodies_.front()->volume();

    for (const auto& body : bodies_)
    {
        result = std::min(result, body->volume());
    }

    return result;
}

double World::max_volume() const
{
    if (bodies_.empty())
    {
        return 0.0;
    }

    double result = bodies_.front()->volume();

    for (const auto& body : bodies_)
    {
        result = std::max(result, body->volume());
    }

    return result;
}

const std::vector<std::unique_ptr<RigidBody>>& World::bodies() const
{
    return bodies_;
}

} // namespace lab3::body