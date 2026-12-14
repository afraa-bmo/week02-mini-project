#include <iostream>
#include <string>

// Reads a conversion direction (C2F or F2C) and a temperature from standard input,
// then prints the converted temperature or an error message.
int main()
{
    std::string direction;
    double temperature;

    // Both values must be read successfully, and nothing else may follow them.
    std::string extra;
    if (!(std::cin >> direction >> temperature) || (std::cin >> extra))
    {
        std::cout << "Invalid input\n";
        return 0;
    }

    if (direction == "C2F")
    {
        double fahrenheit = temperature * 9 / 5 + 32;
        std::cout << "Result: " << fahrenheit << " F\n";
    }
    else if (direction == "F2C")
    {
        double celsius = (temperature - 32) * 5 / 9;
        std::cout << "Result: " << celsius << " C\n";
    }
    else
    {
        std::cout << "Unsupported direction\n";
    }
    return 0;
}
