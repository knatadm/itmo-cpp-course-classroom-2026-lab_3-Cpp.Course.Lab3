
#include "lab3/body/body.hpp"

#include <fstream>
#include <iostream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace lab3::body;

const std::string FILE_NAME = "bodies.txt";


double parse_number(const char* text)
{
    std::string value = text;
    std::size_t pos = 0;

    double number = std::stod(value, &pos);

    if (pos != value.size())
    {
        throw std::invalid_argument("Invalid number");
    }

    return number;
}


void load_world(World& world)
{
    std::ifstream file(FILE_NAME);

    if (!file)
    {
        return;
    }

    std::string line;

    while (std::getline(file, line))
    {
        std::istringstream input(line);

        std::string type;
        input >> type;

        if (type == "sphere")
        {
            double radius;
            double density;

            if (!(input >> radius >> density))
            {
                throw std::runtime_error("Invalid data in file");
            }

            world.add(std::make_unique<Sphere>(radius, density));
        }
        else if (type == "box")
        {
            double width;
            double height;
            double depth;
            double density;

            if (!(input >> width >> height >> depth >> density))
            {
                throw std::runtime_error("Invalid data in file");
            }

            world.add(
                std::make_unique<Box>(width, height, depth, density)
            );
        }
        else if (type == "cylinder")
        {
            double radius;
            double height;
            double density;

            if (!(input >> radius >> height >> density))
            {
                throw std::runtime_error("Invalid data in file");
            }

            world.add(
                std::make_unique<Cylinder>(radius, height, density)
            );
        }
        else
        {
            throw std::runtime_error("Unknown body type in file");
        }

        std::string extra;

        if (input >> extra)
        {
            throw std::runtime_error("Extra data in file");
        }
    }
}


void save_body(const std::string& data)
{
    std::ofstream file(FILE_NAME, std::ios::app);

    if (!file)
    {
        throw std::runtime_error("Cannot open file");
    }

    file << data << '\n';
}


int main(int argc, char** argv)
{
    try
    {
        if (argc < 2)
        {
            std::cerr << "Usage: body_cli add|list|stats\n";
            return 1;
        }

        std::string command = argv[1];

        World world;

        if (command == "add")
        {
            if (argc < 3)
            {
                throw std::invalid_argument("Body type is missing");
            }

            std::string type = argv[2];
            std::string data;

            if (type == "sphere")
            {
                if (argc != 5)
                {
                    throw std::invalid_argument(
                        "Usage: add sphere RADIUS DENSITY"
                    );
                }

                double radius = parse_number(argv[3]);
                double density = parse_number(argv[4]);

                world.add(std::make_unique<Sphere>(radius, density));

                data = "sphere " + std::to_string(radius)
                    + " " + std::to_string(density);

                std::cout << "Added sphere: r=" << radius
                          << ", density=" << density << '\n';
            }
            else if (type == "box")
            {
                if (argc != 7)
                {
                    throw std::invalid_argument(
                        "Usage: add box WIDTH HEIGHT DEPTH DENSITY"
                    );
                }

                double width = parse_number(argv[3]);
                double height = parse_number(argv[4]);
                double depth = parse_number(argv[5]);
                double density = parse_number(argv[6]);

                world.add(
                    std::make_unique<Box>(
                        width, height, depth, density
                    )
                );

                data = "box " + std::to_string(width)
                    + " " + std::to_string(height)
                    + " " + std::to_string(depth)
                    + " " + std::to_string(density);

                std::cout << "Added parallelepiped: "
                          << width << "x" << height << "x" << depth
                          << ", density=" << density << '\n';
            }
            else if (type == "cylinder")
            {
                if (argc != 6)
                {
                    throw std::invalid_argument(
                        "Usage: add cylinder RADIUS HEIGHT DENSITY"
                    );
                }

                double radius = parse_number(argv[3]);
                double height = parse_number(argv[4]);
                double density = parse_number(argv[5]);

                world.add(
                    std::make_unique<Cylinder>(
                        radius, height, density
                    )
                );

                data = "cylinder " + std::to_string(radius)
                    + " " + std::to_string(height)
                    + " " + std::to_string(density);

                std::cout << "Added cylinder: r=" << radius
                          << ", height=" << height
                          << ", density=" << density << '\n';
            }
            else
            {
                throw std::invalid_argument("Unknown body type");
            }

            save_body(data);
        }
        else if (command == "list" || command == "stats")
        {
            if (argc != 2)
            {
                throw std::invalid_argument("Too many arguments");
            }

            load_world(world);

            if (command == "list")
            {
                const auto& bodies = world.bodies();

                for (std::size_t i = 0; i < bodies.size(); ++i)
                {
                    std::cout << i + 1 << ". "
                              << bodies[i]->description() << '\n';
                }
            }
            else
            {
                std::cout << std::fixed << std::setprecision(3);

                std::cout << "Bodies: " << world.count() << '\n';
                std::cout << "Total mass: " << world.total_mass() << '\n';
                std::cout << "Total volume: " << world.total_volume() << '\n';
                std::cout << "Average mass: " << world.average_mass() << '\n';
                std::cout << "Average density: " << world.average_density() << '\n';
                std::cout << "Min mass: " << world.min_mass() << '\n';
                std::cout << "Max mass: " << world.max_mass() << '\n';
                std::cout << "Min volume: " << world.min_volume() << '\n';
                std::cout << "Max volume: " << world.max_volume() << '\n';
            }
        }
        else
        {
            throw std::invalid_argument("Unknown command");
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}

