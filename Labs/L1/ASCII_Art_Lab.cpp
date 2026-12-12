% Timmy Ritchie
% CSCI-130
% ASCII Art Lab

#include <iostream> 
#include <iomanip> 
#include <string> 

using namespace std; 

// I am using the centerText function for this assignment because it is a way easier and more 
// straightword process that I will actually use in the future. The centerText() function takes
// a string of text and centers it within a specified column width by adding empty spaces to both
// sides of the string. It is not a built-in C++ function. Instead it's a user-defined function that
// allows you to center your text and ASCII artwork without manually counting spaces for every line.
// Since we did not cover it in lecture, I put a description after each line below where it is applicable.

string centerText(int width, const string& str) {
    int len = str.length(); // Counts the characters in the string.
    if(width < len) { // Checks if the string is wider than the column.
        return str; // Returns the original string if it is too wide.
    }
    int diff = width - len; // Calculates how many empty spaces are needed.
    int pad1 = diff/2; // Calculates the spaces needed on the left.
    int pad2 = diff - pad1; // Calculates the spaces needed on the right.
    return string(pad1, ' ') + str + string(pad2, ' '); // Combines the spaces and text.
}

int main()
{
    const int middleWidth = 60;
    const int bulbWidth = 24;
    const int boatWidth = 24;
    cout << centerText(100, "STD IO Lab using C and C++ libraries") << endl;
    cout << centerText(100, string(50, '=')) << endl << endl;
    string labTitle;
    cout << "Enter Lab Title: ";
    getline(cin, labTitle);
    string programmerName;
    cout << "Enter Programmer Name: ";
    getline(cin, programmerName);
    string courseName;
    cout << "Enter Course Name: ";
    getline(cin, courseName);
    string semesterInfo;
    cout << "Enter Semester Info: ";
    getline(cin, semesterInfo);

    const string bulb1 = "  .---." + string(2, ' ');
    const string bulb2 = " /     \\" + string(1, ' ');
    const string bulb3 = "|  .*.  |";
    const string bulb4 = "|  | |  |";
    const string bulb5 = "|  ' '  |";
    const string bulb6 = " \\     /" + string(1, ' ');
    const string bulb7 = "  |===|" + string(2, ' ');
    const string bulb8 = "  |===|" + string(2, ' ');
    const string bulb9 = "   \\_/" + string(3, ' ');

    const string boat1 = "         |\\" + string(10, ' ');
    const string boat2 = "         | \\" + string(9, ' ');
    const string boat3 = "         |  \\" + string(8, ' ');
    const string boat4 = "         |   \\" + string(7, ' ');
    const string boat5 = "         |    \\" + string(6, ' ');
    const string boat6 = "         |_____\\" + string(5, ' ');
    const string boat7 = "   ______||_______" + string(3, ' ');
    const string boat8 = "   \\             /" + string(3, ' ');
    const string boat9 = "~~~~~~~~~~~~~~~~~~~~~"; 

    string asterics = string(middleWidth, '*');

    string bulbLine1 = centerText(bulbWidth, bulb1);
    string infoLine1 = centerText(middleWidth-2, asterics);
    string boatLine1 = centerText(boatWidth, boat1);

    cout << bulbLine1 << infoLine1 << boatLine1 << endl;

    string bulbLine2 = centerText(bulbWidth, bulb2);
    string infoLine2 = centerText(middleWidth-2, labTitle);
    string boatLine2 = centerText(boatWidth, boat2);

    cout << bulbLine2 << '*' << infoLine2 << '*' << boatLine2 << endl;

    string bulbLine3 = centerText(bulbWidth, bulb3);
    string infoLine3 = centerText(middleWidth-2, programmerName);
    string boatLine3 = centerText(boatWidth, boat3);
    cout << bulbLine3 << '*' << infoLine3 << '*' << boatLine3 << endl;

    string bulbLine4 = centerText(bulbWidth, bulb4);
    string infoLine4 = centerText(middleWidth-2, courseName);
    string boatLine4 = centerText(boatWidth, boat4);
    cout << bulbLine4 << '*' << infoLine4 << '*' << boatLine4 << endl;

    string bulbLine5 = centerText(bulbWidth, bulb5);
    string infoLine5 = centerText(middleWidth-2, semesterInfo);
    string boatLine5 = centerText(boatWidth, boat5);
    cout << bulbLine5 << '*' << infoLine5 << '*' << boatLine5 << endl;

    string blankInfo = centerText(middleWidth-2, "");
    cout << centerText(bulbWidth, bulb6) << '*' << blankInfo << '*' << centerText(boatWidth, boat6) << endl;
    cout << centerText(bulbWidth, bulb7) << '*' << blankInfo << '*' << centerText(boatWidth, boat7) << endl;
    cout << centerText(bulbWidth, bulb8) << '*' << blankInfo << '*' << centerText(boatWidth, boat8) << endl;
    cout << centerText(bulbWidth, bulb9) << asterics << centerText(boatWidth, boat9) << endl;

    cout << "\nGood bye... hit enter to exit the program.\n";
    cin.get();

    return 0;
}