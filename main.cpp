/********************************************************************************************************************************************
 Program....: MathTutorV6
 Programmers: Cameron Pacha and Connor Stolpe
 Section....: 2 10:00am
 Date.......: 2026.12.4
 GitHub Repo: https://github.com/capacha1/MathTutorV6
 Description: An easy math tutor for young children. In version 6, it displays the program's intro, gets the full user's name, asks the user
              if they want to load previous game, asks a simple question of + - * or /, tells them if they are correct or incorrect, asks if they
              want to go again, repeats if they do,and mathLevels up or down if they get 3 correct or incorrect. After answering allQuestions if
              the user submits no then a summary report will appears. This shows the allQuestions they did the mathLevel they were on and amount
              of attempts.Last it asks if they want to save the questions they just answered.
********************************************************************************************************************************************/

#include <iostream> // Used for cin and cout Plus left and right alignment
#include <string> // Allows string variables
#include <cstdlib> // Used for random number generation
#include <ctime> // Allows random to be unpredictable using the time
#include <cctype> // Used to change a string to lower
#include <vector> // Allows for us to use the vector data type
#include <iomanip> // this is needed for the set width command or setw
#include <stdexcept> // error handling for the output for files

#include "math_tutorv5.h" // header file with all the math tutor v5


using namespace std;



int main() {


    string userInput = "?"; // Does the user want another math problem
    string userName = "?"; // Gets the userName

    int mathLevel = 1; // Current mathLevel the user is on

    int totalIncorrect = 0; // Keeps track if user has gotten 3 correct in a currentQuestion
    int totalCorrect = 0; // Keeps track if user has gotten 3 incorrect in a currentQuestion
    
    vector<vector<int> >allQuestions; //makes a 2D vector

    srand(time(NULL)); // Sets random seed to the time

    DisplayProgramIntro();

    userName = GetUserName();

    try {
        mathLevel = LoadPreviousGame(userName, allQuestions);
    }catch (runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;
    }

    do {
        cout << endl;

        vector<int> currentQuestion = GenerateRandomQuestion(mathLevel);

        try {
            currentQuestion = GenerateRandomQuestion(mathLevel);
        } catch (runtime_error &excpt) {
            cout << endl;
            cout << excpt.what() << endl; // display the error
            return -1; // end the program nicely :)
        }

        bool isCorrect = GiveThreeAttempts(userName, currentQuestion);

        if (isCorrect) {
            totalCorrect++;
        } else {
            totalIncorrect++;
        }

        //takes the finished currentQuestion vector and adds a new entry at the end
        allQuestions.push_back(currentQuestion);

        CheckForLevelChange(totalCorrect, totalIncorrect, mathLevel);

        // clearing the newline from the input buffer
        getline(cin, userInput);

        userInput = YesNoQuestion(userName + " would you like to go again yes = y | no = n? ");
    } while (userInput == "y" || userInput == "yes"); // Go again if the user says "y" or "yes"


    DisplaySummaryReport(allQuestions);

    try {
        SaveCurrentGame( userName, allQuestions );
    } catch (runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;
    }


    // End of program
    cout << endl;
    cout << "Thanks for playing!" << endl;
    cout << "End of program" << endl;
    return 0;
}


