#include "Converter.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc != 5 || std::string(argv[1]) != "--in" || std::string(argv[3]) != "--ct")
    {
        std::cout << "Usage: BasicUT --in <input> --ct <conversion_type>\n"
                     "Types: 0=MillimeterToMeter, 1=CentimeterToMeter, 2=DecimeterToMeter, "
                     "3=MeterToKilometer, 4=MeterToMillimeter, 5=MeterToCentimeter, "
                     "6=MeterToDecimeter, 7=KilometerToMeter\n";
        return argc == 1 ? 0 : 1;
    }

    try
    {
        const double value = std::stod(argv[2]);
        const int type = std::stoi(argv[4]);
        if (type < 0 || type > 7)
            throw std::invalid_argument("Invalid conversion type");
        const auto ct = static_cast<NConverter::EConversionType>(type);
        std::cout << std::setprecision(12) << NConverter::Convert(value, ct) << '\n';
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
