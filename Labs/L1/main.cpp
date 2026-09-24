/*
    StdIO Lab
    Printing ASCII Art Using Standard Input/Output

    Updated By: <Timmy Ritchie>
    Date: <9/23/2026>

    This program produces an ASCII art on the console using C++ std IO.

    Algorithm steps:
    1. Declare variables to store data/values
    2. Write and use function to center text within a give column width
    3. Write a series of input/output statements to get data/values and print them on the console.
*/

#include <iostream> // C++ library for std IO
#include <iomanip> // C++ library for formatting IO
#include <string> // C++ library for string data

using namespace std; //resolve cout, cin, endl, etc. identifiers for C++ stdio

// function to center string
// given width of the column and the string, function returns centered string within the column
// https://stackoverflow.com/questions/14861018/center-text-in-fixed-width-field-with-stream-manipulators-in-c
string centerText(int width, const string& str) {
    int len = str.length();
    if(width < len) {
        return str;
    }
    int diff = width - len;
    int pad1 = diff/2;
    int pad2 = diff - pad1;
    return string(pad1, ' ') + str + string(pad2, ' ');
}

//main entry point of the program
int main()
{
    const int middleWidth = 60;
    const int bulbWidth = 24;
    const int boatWidth = 24;
    cout << centerText(100, "STD IO Lab using C and C++ libraries") << endl;
    // create a string with 50 = signs; center the string and print it out
    cout << centerText(100, string(50, '=')) << endl << endl;
    string labTitle; // declare a variable to store your name
    // prompt to enter your name from standard input
    cout << "Enter Lab Title: ";
    // store the entered data/title into labTitle variable
    getline(cin, labTitle);

    //FIXME1: declare a variable to store programmer's name #fixed#
    string programmerName;

    //FIXME2: prompt to enter programmer's name and store the entered data into the declared variable #fixed#
    cout << "Enter Programmer Name: ";
    getline(cin, programmerName);

    //FIXME3: prompt user to enter course name (e.g., CSCI 111) and store the data into a declared variable #fixed#
    string courseName;
    cout << "Enter Course Name: ";
    getline(cin, courseName);

    //FIXME4: prompt user to enter semester info (e.g., Fall 2022) and store the data into a declared variable #fixed#
    string semesterInfo;
    cout << "Enter Semester Info: ";
    getline(cin, semesterInfo);

   // light bulb ASCII art
    const string bulb1 = "  .---." + string(2, ' ');
    const string bulb2 = " /     \\" + string(1, ' ');
    const string bulb3 = "|  .*.  |";
    const string bulb4 = "|  | |  |";
    const string bulb5 = "|  ' '  |";
    const string bulb6 = " \\     /" + string(1, ' ');
    const string bulb7 = "  |===|" + string(2, ' ');
    const string bulb8 = "  |===|" + string(2, ' ');
    const string bulb9 = "   \\_/" + string(3, ' ');

    // sailboat ASCII art
    const string boat1 = "         |\\" + string(10, ' ');
    const string boat2 = "         | \\" + string(9, ' ');
    const string boat3 = "         |  \\" + string(8, ' ');
    const string boat4 = "         |   \\" + string(7, ' ');
    const string boat5 = "         |    \\" + string(6, ' ');
    const string boat6 = "         |_____\\" + string(5, ' ');
    const string boat7 = "   ______||_______" + string(3, ' ');
    const string boat8 = "   \\             /" + string(3, ' ');
    const string boat9 = "~~~~~~~~~~~~~~~~~~~~~"; // light bulb ASCII art

    string asterics = string(middleWidth, '*'); // create a string with 60 asterisks

    // create the first line of the ASCII art
    string bulbLine1 = centerText(bulbWidth, bulb1);
    string infoLine1 = centerText(middleWidth-2, asterics);
    string boatLine1 = centerText(boatWidth, boat1);

    // Print the 1st line
    cout << bulbLine1 << infoLine1 << boatLine1 << endl;

    // create the 2nd line of the ASCII art
    string bulbLine2 = centerText(bulbWidth, bulb2);
    string infoLine2 = centerText(middleWidth-2, labTitle);
    string boatLine2 = centerText(boatWidth, boat2);

    // Print the 2nd line
    cout << bulbLine2 << '*' << infoLine2 << '*' << boatLine2 << endl;

    //FIXME5: Create and print the 3rd line of the ASCII art #fixed#
    string bulbLine3 = centerText(bulbWidth, bulb3);
    string infoLine3 = centerText(middleWidth-2, programmerName);
    string boatLine3 = centerText(boatWidth, boat3);
    cout << bulbLine3 << '*' << infoLine3 << '*' << boatLine3 << endl;

    //FIXME6: Create and print the 4th line of the ASCII art #fixed#
    string bulbLine4 = centerText(bulbWidth, bulb4);
    string infoLine4 = centerText(middleWidth-2, courseName);
    string boatLine4 = centerText(boatWidth, boat4);
    cout << bulbLine4 << '*' << infoLine4 << '*' << boatLine4 << endl;

    //FIXME7: Create and print the 5th line of the ASCII art #fixed#
    string bulbLine5 = centerText(bulbWidth, bulb5);
    string infoLine5 = centerText(middleWidth-2, semesterInfo);
    string boatLine5 = centerText(boatWidth, boat5);
    cout << bulbLine5 << '*' << infoLine5 << '*' << boatLine5 << endl;

    // additional lines for the light bulb and sailboat
    string blankInfo = centerText(middleWidth-2, "");
    cout << centerText(bulbWidth, bulb6) << '*' << blankInfo << '*' << centerText(boatWidth, boat6) << endl;
    cout << centerText(bulbWidth, bulb7) << '*' << blankInfo << '*' << centerText(boatWidth, boat7) << endl;
    cout << centerText(bulbWidth, bulb8) << '*' << blankInfo << '*' << centerText(boatWidth, boat8) << endl;
    cout << centerText(bulbWidth, bulb9) << asterics << centerText(boatWidth, boat9) << endl;

    //Note: You can add more lines or print more ASCII arts of your choice ... if you'd like to...

    cout << "\nGood bye... hit enter to exit the program.\n";
    //FIXME8: make the console wait for user input #fixed#
    cin.get();

    return 0; //exit program by returning 0 status to the system
}