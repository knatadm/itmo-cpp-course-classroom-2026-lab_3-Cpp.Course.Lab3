
#include <catch2/catch_all.hpp>

#include "lab3/body/body.hpp"

#include <memory>
#include <stdexcept>

using namespace lab3::body;



TEST_CASE("Sphere volume", "[sphere]")
{
    Sphere sphere(2.0, 3.0);

    REQUIRE(sphere.volume() == Catch::Approx(33.5103).epsilon(0.001));
}

TEST_CASE("Sphere density", "[sphere]")
{
    Sphere sphere(2.0, 3.0);

    REQUIRE(sphere.density() == 3.0);
}

TEST_CASE("Sphere mass", "[sphere]")
{
    Sphere sphere(2.0, 3.0);

    REQUIRE(sphere.mass() == Catch::Approx(100.531).epsilon(0.001));
}

TEST_CASE("Sphere description", "[sphere]")
{
    Sphere sphere(2.0, 3.0);

    REQUIRE(sphere.description().find("Sphere") != std::string::npos);
}



TEST_CASE("Box volume", "[box]")
{
    Box box(2.0, 3.0, 4.0, 5.0);

    REQUIRE(box.volume() == 24.0);
}

TEST_CASE("Box density", "[box]")
{
    Box box(2.0, 3.0, 4.0, 5.0);

    REQUIRE(box.density() == 5.0);
}

TEST_CASE("Box mass", "[box]")
{
    Box box(2.0, 3.0, 4.0, 5.0);

    REQUIRE(box.mass() == 120.0);
}

TEST_CASE("Box description", "[box]")
{
    Box box(2.0, 3.0, 4.0, 5.0);

    REQUIRE(box.description().find("Box") != std::string::npos);
}



TEST_CASE("Cylinder volume", "[cylinder]")
{
    Cylinder cylinder(2.0, 3.0, 4.0);

    REQUIRE(cylinder.volume() == Catch::Approx(37.6991).epsilon(0.001));
}

TEST_CASE("Cylinder density", "[cylinder]")
{
    Cylinder cylinder(2.0, 3.0, 4.0);

    REQUIRE(cylinder.density() == 4.0);
}

TEST_CASE("Cylinder mass", "[cylinder]")
{
    Cylinder cylinder(2.0, 3.0, 4.0);

    REQUIRE(cylinder.mass() == Catch::Approx(150.796).epsilon(0.001));
}

TEST_CASE("Cylinder description", "[cylinder]")
{
    Cylinder cylinder(2.0, 3.0, 4.0);

    REQUIRE(cylinder.description().find("Cylinder") != std::string::npos);
}



TEST_CASE("Sphere rejects invalid parameters", "[validation]")
{
    REQUIRE_THROWS_AS(Sphere(0.0, 2.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Sphere(-1.0, 2.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Sphere(1.0, 0.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Sphere(1.0, -2.0), std::invalid_argument);
}

TEST_CASE("Box rejects invalid parameters", "[validation]")
{
    REQUIRE_THROWS_AS(Box(0.0, 2.0, 3.0, 4.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Box(2.0, -1.0, 3.0, 4.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Box(2.0, 3.0, 0.0, 4.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Box(2.0, 3.0, 4.0, -1.0), std::invalid_argument);
}

TEST_CASE("Cylinder rejects invalid parameters", "[validation]")
{
    REQUIRE_THROWS_AS(Cylinder(0.0, 2.0, 3.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Cylinder(2.0, -1.0, 3.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Cylinder(2.0, 3.0, 0.0), std::invalid_argument);
}




TEST_CASE("Empty world", "[world]")
{
    World world;

    REQUIRE(world.count() == 0);
    REQUIRE(world.total_mass() == 0.0);
    REQUIRE(world.total_volume() == 0.0);
    REQUIRE(world.average_mass() == 0.0);
    REQUIRE(world.average_density() == 0.0);
    REQUIRE(world.min_mass() == 0.0);
    REQUIRE(world.max_mass() == 0.0);
    REQUIRE(world.min_volume() == 0.0);
    REQUIRE(world.max_volume() == 0.0);
}

TEST_CASE("World adds bodies", "[world]")
{
    World world;

    world.add(std::make_unique<Box>(2.0, 3.0, 4.0, 5.0));
    world.add(std::make_unique<Sphere>(1.0, 2.0));

    REQUIRE(world.count() == 2);
}

TEST_CASE("World calculates total mass", "[world]")
{
    World world;

    world.add(std::make_unique<Box>(2.0, 3.0, 4.0, 5.0));
    world.add(std::make_unique<Box>(1.0, 1.0, 1.0, 2.0));

    REQUIRE(world.total_mass() == 122.0);
}

TEST_CASE("World calculates total volume", "[world]")
{
    World world;

    world.add(std::make_unique<Box>(2.0, 3.0, 4.0, 5.0));
    world.add(std::make_unique<Box>(1.0, 1.0, 1.0, 2.0));

    REQUIRE(world.total_volume() == 25.0);
}

TEST_CASE("World calculates average mass", "[world]")
{
    World world;

    world.add(std::make_unique<Box>(2.0, 3.0, 4.0, 5.0));
    world.add(std::make_unique<Box>(1.0, 1.0, 1.0, 2.0));

    REQUIRE(world.average_mass() == 61.0);
}

TEST_CASE("World calculates average density", "[world]")
{
    World world;

    world.add(std::make_unique<Box>(2.0, 3.0, 4.0, 5.0));
    world.add(std::make_unique<Box>(1.0, 1.0, 1.0, 2.0));

    REQUIRE(world.average_density() == Catch::Approx(4.88));
}

TEST_CASE("World calculates minimum and maximum mass", "[world]")
{
    World world;

    world.add(std::make_unique<Box>(2.0, 3.0, 4.0, 5.0));
    world.add(std::make_unique<Box>(1.0, 1.0, 1.0, 2.0));

    REQUIRE(world.min_mass() == 2.0);
    REQUIRE(world.max_mass() == 120.0);
}

TEST_CASE("World calculates minimum and maximum volume", "[world]")
{
    World world;

    world.add(std::make_unique<Box>(2.0, 3.0, 4.0, 5.0));
    world.add(std::make_unique<Box>(1.0, 1.0, 1.0, 2.0));

    REQUIRE(world.min_volume() == 1.0);
    REQUIRE(world.max_volume() == 24.0);
}

TEST_CASE("World rejects null body", "[world]")
{
    World world;

    REQUIRE_THROWS_AS(
        world.add(std::unique_ptr<RigidBody>{}),
        std::invalid_argument
    );
}
