
#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace lab3::body
{

std::string format_number(double value, int precision = 15);

class RigidBody
{
  public:
    virtual ~RigidBody() = default;

    virtual double volume() const = 0;
    virtual double density() const = 0;
    virtual double mass() const;

    virtual std::string description() const = 0;
};

class Sphere : public RigidBody
{
  public:
    Sphere(double radius, double density);

    double volume() const override;
    double density() const override;
    std::string description() const override;

  private:
    double radius_;
    double density_;
};

class Box : public RigidBody
{
  public:
    Box(double width, double height, double depth, double density);

    double volume() const override;
    double density() const override;
    std::string description() const override;

  private:
    double width_;
    double height_;
    double depth_;
    double density_;
};

class Cylinder : public RigidBody
{
  public:
    Cylinder(double radius, double height, double density);

    double volume() const override;
    double density() const override;
    std::string description() const override;

  private:
    double radius_;
    double height_;
    double density_;
};

class World
{
  public:
    void add(std::unique_ptr<RigidBody> body);

    std::size_t count() const;

    double total_mass() const;
    double total_volume() const;

    double average_mass() const;
    double average_density() const;

    double min_mass() const;
    double max_mass() const;

    double min_volume() const;
    double max_volume() const;

    const std::vector<std::unique_ptr<RigidBody>>& bodies() const;

  private:
    std::vector<std::unique_ptr<RigidBody>> bodies_;
};

} // namespace lab3::body
