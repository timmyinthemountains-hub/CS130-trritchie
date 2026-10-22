#include <iostream>
#include <cassert>
#include <string>
#include "Cooler_object.h"

using namespace std;

const double m3_per_liter = 0.001;
const double m3_per_quart = 0.000946353;
const double m3_per_in3 = 0.0000163871;
const double m3_per_oz = 0.0000295735;
const double kg_per_lb = 0.453592;
const double iceDensity = 916.8;
const double waterDensity = 1000;
const double airDensity = 1.135;
const double iceHeatCapacity = 2100;
const double waterHeatCapacity = 4184;
const double airHeatCapacity = 1005;
const double heatOfFusion = 333550;

// Function prototypes.
void test();
double liters_to_m3(double liters);
double degF_to_degC(double degF);
double degC_to_degF(double degC);
double getNumber(string message);
double getPositiveNumber(string message);
double getTemperature(string item);
double volumeInput();
void iceInput(double &iceVolume, double &iceMass, double &iceTemp);
void canInput(int &cans, double &drinkVolume, double &drinkMass, double &drinkTemp);
void coolerSpace(double coolerVolume, double iceVolume, double drinkVolume,
                 double &airVolume, double &airMass);
double iceEnergy(double iceMass, double iceTemp);
double contentsEnergy(double airMass, double drinkMass, double drinkTemp);
double tempFinal(double iceMass, double iceTemp, double drinkMass, double drinkTemp, double airMass);

int main()
{
    test();

    double coolerVolume = volumeInput();
    double iceVolume, iceMass, iceTemp;
    iceInput(iceVolume, iceMass, iceTemp);

    int cans;
    double drinkVolume, drinkMass, drinkTemp;
    canInput(cans, drinkVolume, drinkMass, drinkTemp);

    // The empty space is filled with air at 100 F.
    double airVolume, airMass;
    coolerSpace(coolerVolume, iceVolume, drinkVolume, airVolume, airMass);

    if (airVolume <= 0)
    {
        cout << "There is no additional space in the cooler. Goodbye!\n";
        return 0;
    }

    double totalHeat = contentsEnergy(airMass, drinkMass, drinkTemp)
                     - iceEnergy(iceMass, iceTemp);

    cout << "\n--- INITIAL COOLER CONTENTS ---\n";
    cout << "Cooler: " << coolerVolume / m3_per_in3 << " cubic inches\n";
    cout << "Ice: " << iceMass / kg_per_lb << " pounds, "
         << iceVolume / m3_per_in3 << " cubic inches\n";
    cout << "Ice temperature: " << iceTemp << " C ("
         << degC_to_degF(iceTemp) << " F)\n";
    cout << "Drinks: " << cans << " 12-oz cans, "
         << drinkMass / kg_per_lb << " pounds, "
         << drinkVolume / m3_per_in3 << " cubic inches\n";
    cout << "Drink temperature: " << drinkTemp << " C ("
         << degC_to_degF(drinkTemp) << " F)\n";
    cout << "Remaining air: " << airVolume / m3_per_in3
         << " cubic inches at 100 F (" << degF_to_degC(100) << " C)\n";

    cout << "\n--- RESULTS ---\n";

    if (totalHeat < 0)
    {
        double coolingLeft = -totalHeat;

        cout << "The ice did not completely melt.\n";
        cout << "Remaining cooling power: " << coolingLeft << " Joules\n";

        // Additional cans are calculated for drinks initially above 0 C.
        if (drinkTemp > 0)
        {
            double heatPerCan = 12 * m3_per_oz * waterDensity
                              * waterHeatCapacity * drinkTemp;

            int extraCans = coolingLeft / heatPerCan;

            cout << "Additional whole cans that could be cooled to 0 C: "
                 << extraCans << "\n";
        }
        else
        {
            cout << "Additional cans cannot be calculated for drinks at or below 0 C.\n";
        }
    }
    else if (totalHeat == 0)
    {
        cout << "The ice just melted. Final temperature: 0 C (32 F)\n";
    }
    else
    {
        double finalTemp = tempFinal(iceMass, iceTemp, drinkMass, drinkTemp, airMass);

        cout << "The ice completely melted.\n";
        cout << "Final temperature: " << finalTemp << " C ("
             << degC_to_degF(finalTemp) << " F)\n";
    }

    return 0;
}

// Read a number as a string so letters do not break the input loop.
double getNumber(string message)
{
    string entry;
    bool valid;
    double number, divisor;
    int sign;

    do
    {
        cout << message;
        cin >> entry;

        number = 0;
        divisor = 1;
        sign = 1;

        bool decimal = false, digitFound = false;
        valid = true;

        // Add a space to mark the end of the input.
        entry = entry + " ";

        for (int i = 0; entry[i] != ' '; i++)
        {
            char ch = entry[i];

            if (i == 0 && (ch == '-' || ch == '+'))
            {
                if (ch == '-')
                    sign = -1;
            }
            else if (ch == '.' && !decimal)
            {
                decimal = true;
            }
            else if (ch >= '0' && ch <= '9')
            {
                digitFound = true;
                number = number * 10 + (ch - '0');

                if (decimal)
                    divisor = divisor * 10;
            }
            else
            {
                valid = false;
            }
        }

        if (!digitFound)
            valid = false;

        if (!valid)
            cout << "Input is not recognized. Please enter a number.\n";

    } while (!valid);

    return sign * number / divisor;
}

double getPositiveNumber(string message)
{
    double number;

    do
    {
        number = getNumber(message);

        if (number <= 0)
            cout << "Please enter a number greater than zero.\n";

    } while (number <= 0);

    return number;
}
double getPositiveNumber(string message)
{
    double number;

    do
    {
        number = getNumber(message);

        if (number <= 0)
            cout << "Please enter a number greater than zero.\n";

    } while (number <= 0);

    return number;
}
double getTemperature(string item)
{
    string unit;
    double temperature;
    bool valid;

    do
    {
        cout << "Please choose " << item
             << " temperature units, Fahrenheit (F) or Celsius (C): ";

        cin >> unit;

        if (unit == "F" || unit == "f" || unit == "C" || unit == "c")
        {
            temperature = getNumber("Please enter the initial temperature: ");

            if (unit == "F" || unit == "f")
                temperature = degF_to_degC(temperature);

            valid = (temperature >= -273.15 && !(item == "ice" && temperature > 0));

            if (!valid)
                cout << "That temperature is not valid for "
                     << item << ". Please try again.\n";
        }
        else
        {
            valid = false;
            cout << "Measurement type is not recognized. Please try again.\n";
        }

    } while (!valid);

    return temperature;
}
double volumeInput()
{
    string unit;

    do
    {
        cout << "Please select quarts (q), liters (l), or cubic inches (in3): ";
        cin >> unit;

        if (unit == "q" || unit == "l" || unit == "in3")
        {
            double volume = getPositiveNumber("Please enter the volume of the cooler: ");

            if (unit == "q")
                return volume * m3_per_quart;

            if (unit == "l")
                return liters_to_m3(volume);

            return volume * m3_per_in3;
        }

        cout << "Measurement type is not recognized. Please try again.\n";

    } while (true);
}
void iceInput(double &iceVolume, double &iceMass, double &iceTemp)
{
    iceMass = getPositiveNumber("Please enter the amount of ice in pounds: ") * kg_per_lb;
    iceVolume = iceMass / iceDensity;
    iceTemp = getTemperature("ice");
}
void canInput(int &cans, double &drinkVolume, double &drinkMass, double &drinkTemp)
{
    double count;

    do
    {
        count = getPositiveNumber("Please enter the number of 12-oz cans: ");

        if (count > 1000000000 || count != int(count))
            cout << "Please enter a positive whole number of cans.\n";

    } while (count > 1000000000 || count != int(count));

    cans = count;
    drinkVolume = cans * 12 * m3_per_oz;
    drinkMass = drinkVolume * waterDensity;
    drinkTemp = getTemperature("cans");
}
void coolerSpace(double coolerVolume, double iceVolume, double drinkVolume,
                 double &airVolume, double &airMass)
{
    airVolume = coolerVolume - iceVolume - drinkVolume;
    airMass = airVolume * airDensity;
}
double iceEnergy(double iceMass, double iceTemp)
{
    return iceMass * iceHeatCapacity * (0 - iceTemp)
         + iceMass * heatOfFusion;
}
double contentsEnergy(double airMass, double drinkMass, double drinkTemp)
{
    return airMass * airHeatCapacity * degF_to_degC(100)
         + drinkMass * waterHeatCapacity * drinkTemp;
}
double tempFinal(double iceMass, double iceTemp, double drinkMass,
                 double drinkTemp, double airMass)
{
    return (iceMass * waterHeatCapacity * iceTemp
          + drinkMass * waterHeatCapacity * drinkTemp
          + airMass * airHeatCapacity * degF_to_degC(100))
         / (iceMass * waterHeatCapacity + drinkMass * waterHeatCapacity
          + airMass * airHeatCapacity);
}
double liters_to_m3(double liters)
{
    return liters * m3_per_liter;
}

double degF_to_degC(double degF)
{
    return (degF - 32) * 5.0 / 9.0;
}

double degC_to_degF(double degC)
{
    return degC * 9.0 / 5.0 + 32;
}
void test()
{
    assert(liters_to_m3(1) == 0.001);
    assert(degF_to_degC(32) == 0);
}