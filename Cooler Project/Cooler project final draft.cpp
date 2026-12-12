// Name: Timmy Ritchie
// Date: October 22, 2026
// Description: Program that calculates the final temperature of your cooler and its remaining cooling potential.

#include <iostream>
#include <cassert>
#include <string>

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

void test();
double liters_to_m3(double liters);
double degF_to_degC(double degF);
double degC_to_degF(double degC);
double getNumber(string message);
double getPositiveNumber(string message);
double getTemperature(string item, string unitQuestion, string temperatureQuestion);
double volumeInput();
void iceInput(double &iceVolume, double &iceMass, double &iceTemp);
void canInput(int &cans, double &drinkVolume, double &drinkMass, double &drinkTemp);
void coolerSpace(double coolerVolume, double iceVolume, double drinkVolume,
                 double &airVolume, double &airMass);
double iceEnergy(double iceMass, double iceTemp);
double contentsEnergy(double airMass, double drinkMass, double drinkTemp, double airTemp);
double tempFinal(double iceMass, double iceTemp, double drinkMass,
                 double drinkTemp, double airMass, double airTemp);

int main()
{
    test();

    cout << "Welcome to the Cooler-Calc-2000!!!\n";

    double coolerVolume = volumeInput();
    double iceVolume, iceMass, iceTemp;
    iceInput(iceVolume, iceMass, iceTemp);

    double airTemp = getTemperature("air",
        "Please choose the temperature units for the initial air temperature of the cooler (outside air temperature), Fahrenheit (F) or Celsius (C): ",
        "Please enter the initial temperature of the cooler (outside air temperature): ");

    int cans;
    double drinkVolume, drinkMass, drinkTemp;
    canInput(cans, drinkVolume, drinkMass, drinkTemp);

    double airVolume, airMass;
    coolerSpace(coolerVolume, iceVolume, drinkVolume, airVolume, airMass);

    if (airVolume <= 0)
    {
        cout << "Your cooler is full bro... Make some space... Get drinkin'!\n";
        return 0;
    }

    double totalHeat = contentsEnergy(airMass, drinkMass, drinkTemp, airTemp)
                     - iceEnergy(iceMass, iceTemp);

    cout << "\n--- LET'S SEE WHAT WE'RE WORKING WITH ---\n";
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
         << " cubic inches at " << airTemp << " C ("
         << degC_to_degF(airTemp) << " F)\n";

    cout << "\n THE VERDICT: \n";

    if (totalHeat < 0)
    {
        double coolingLeft = -totalHeat;

        cout << "Your ice survived! Your drinks are still chillin'!\n";
        cout << "Remaining cooling power: " << coolingLeft << " Joules\n";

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
        cout << "Perfect timing! The last ice cube just melted. Final temperature: 0 C (32 F)\n";
    }
    else
    {
        double finalTemp = tempFinal(iceMass, iceTemp, drinkMass, drinkTemp, airMass, airTemp);

        cout << "RIP ice cubes... You had one job!\n";
        cout << "Final temperature: " << finalTemp << " C ("
             << degC_to_degF(finalTemp) << " F)\n";
    }

    cout << "\nOutputs are theoretically based on a perfect cooler and are not practical in real-world conditions.\n";
    cout << "Don't drink and drive... Please recycle... and don't forget your helmet!\n";
    return 0;
}

// Checks what the user typed and turns it into a number if they typed a valid number in.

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
            cout << "Dude... That's not a number... Please try again.\n";

    } while (!valid);

    return sign * number / divisor;
}

// Keeps asking until the user enters a number greater than zero. forever and ever and ever and ever and ever.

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

// Gets a temperature in Fahrenheit or Celsius and returns it in Celsius because all the scientists's said so...

double getTemperature(string item, string unitQuestion, string temperatureQuestion)
{
    string unit;
    double temperature;
    bool valid;

    do
    {
        cout << unitQuestion;
        cin >> unit;

        if (unit == "F" || unit == "f" || unit == "C" || unit == "c")
        {
            temperature = getNumber(temperatureQuestion);

            if (unit == "F" || unit == "f")
                temperature = degF_to_degC(temperature);

            if (temperature < -273.15)
                valid = false;
            else if (item == "ice" && temperature > 0)
                valid = false;
            else
                valid = true;

            if (!valid)
                cout << "That temperature isn't going to work for "
                     << item << "... Please try again.\n";
        }
        else
        {
            valid = false;
            cout << "Measurement type is not recognized. Please try again.\n";
        }

    } while (!valid);

    return temperature;
}

// Gets the cooler's volume and converts it into cubic meters.

double volumeInput()
{
    string unit;

    do
    {
        cout << "To begin, please select the unit of volume for your cooler: quarts (q), liters (l), or cubic inches (in3): ";
        cin >> unit;

        if (unit == "q" || unit == "l" || unit == "in3")
        {
            double volume = getPositiveNumber("Please enter the volume of the cooler in the unit that you previously selected: ");

            if (unit == "q")
                return volume * m3_per_quart;

            if (unit == "l")
                return liters_to_m3(volume);

            return volume * m3_per_in3;
        }

        cout << "Measurement type is not recognized. Please try again.\n";

    } while (true);
}

// Gets the ice amount and temperature, then converts them to fancy science people units.

void iceInput(double &iceVolume, double &iceMass, double &iceTemp)
{
    iceMass = getPositiveNumber("Please enter the amount of ice that you are putting in the cooler in pounds: ") * kg_per_lb;
    iceVolume = iceMass / iceDensity;
    iceTemp = getTemperature("ice",
        "Please choose the temperature units for the initial temperature of the ice, Fahrenheit (F) or Celsius (C): ",
        "Please enter the initial temperature of the ice: ");
}

// Gets the number of cans and their temperature, volume, and weight.

void canInput(int &cans, double &drinkVolume, double &drinkMass, double &drinkTemp)
{
    double count;

    do
    {
        count = getPositiveNumber("Please enter the number of 12-oz cans that you will be putting in the cooler: ");

        if (count > 1000000000 || count != int(count))
            cout << "Please enter a positive whole number of cans. Half a can doesn't count!\n";

    } while (count > 1000000000 || count != int(count));

    cans = count;
    drinkVolume = cans * 12 * m3_per_oz;
    drinkMass = drinkVolume * waterDensity;
    drinkTemp = getTemperature("cans",
        "Please choose the can's temperature units, Fahrenheit (F) or Celsius (C): ",
        "Please enter the initial temperature of the cans: ");
}

// Calculates the internal space and weight of the air in the cooler.

void coolerSpace(double coolerVolume, double iceVolume, double drinkVolume,
                 double &airVolume, double &airMass)
{
    airVolume = coolerVolume - iceVolume - drinkVolume;
    airMass = airVolume * airDensity;
}

// Calculates the energy needed to warm the ice to 0 C and melt it.

double iceEnergy(double iceMass, double iceTemp)
{
    return iceMass * iceHeatCapacity * (0 - iceTemp)
         + iceMass * heatOfFusion;
}

// Calculates the heat given off by the drinks and air cooling to 0 C.

double contentsEnergy(double airMass, double drinkMass, double drinkTemp, double airTemp)
{
    return airMass * airHeatCapacity * airTemp
         + drinkMass * waterHeatCapacity * drinkTemp;
}

// Calculates the final temperature using the assignment formula.

double tempFinal(double iceMass, double iceTemp, double drinkMass,
                 double drinkTemp, double airMass, double airTemp)
{
    return (iceMass * waterHeatCapacity * iceTemp
          + drinkMass * waterHeatCapacity * drinkTemp
          + airMass * airHeatCapacity * airTemp)
         / (iceMass * waterHeatCapacity + drinkMass * waterHeatCapacity
          + airMass * airHeatCapacity);
}

// Changes liters into cubic meters.

double liters_to_m3(double liters)
{
    return liters * m3_per_liter;
}

// Changes Fahrenheit into Celsius.

double degF_to_degC(double degF)
{
    return (degF - 32) * 5.0 / 9.0;
}

// Changes Celsius into Fahrenheit.

double degC_to_degF(double degC)
{
    return degC * 9.0 / 5.0 + 32;
}

// Runs the conversion checks.

void test()
{
    assert(liters_to_m3(1) == 0.001);
    assert(degF_to_degC(32) == 0);
}