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
#include <limits> // Used to validate user answer data type
#include <cctype> // Used to change a string to lower
#include <vector> // Allows for us to use the vector data type
#include <iomanip> // this is needed for the set width command or setw
#include <fstream> // include for file input and out
#include <stdexcept> // error handling for the output for files

#include "math_tutorv5.h" // header file with all the math tutor v5

using namespace std;

const int MAX_ATTEMPTS = 3; //max number of attempts per question before displaying the answer

const int LEVEL_RANGE_CHANGE = 5; // how much to increase or decrease the random number range per mathLevel

const string FILE_NAME = "mathTutor.txt";


// used to convert random number to a specific math type
enum MathType {ADD = 1, SUB = 2, MULT = 3, DIV = 4};

/*******************************************************************************************************************************************
 * Displays the Program title, ASCII art, and jokes
 ******************************************************************************************************************************************/
void DisplayProgramIntro() {
    // displays the program's header

    // ASCII art and math fun facts
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << R"(|   _       __     __                             __           __  ___      __  __       ______      __              |
|  | |     / /__  / /________  ____ ___  ___     / /_____     /  |/  /___ _/ /_/ /_     /_  __/_  __/ /_____  _____  |
|  | | /| / / _ \/ / ___/ __ \/ __ `__ \/ _ \   / __/ __ \   / /|_/ / __ `/ __/ __ \     / / / / / / __/ __ \/ ___/  |
|  | |/ |/ /  __/ / /__/ /_/ / / / / / /  __/  / /_/ /_/ /  / /  / / /_/ / /_/ / / /    / / / /_/ / /_/ /_/ / /      |
|  |__/|__/\___/_/\___/\____/_/ /_/ /_/\___/   \__/\____/  /_/  /_/\__,_/\__/_/ /_/    /_/  \__,_/\__/\____/_/       |)" << endl;

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << "|                                  Welcome to the Silly Simple Math Tutor version 1!                                 |" << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;
    cout << "Here are some cool math jokes:" << endl;
    cout << "    * There's no limit to what math can do." << endl;
    cout << "    * Some people have some polar opinions about math." << endl;
    cout << "    * Are monsters good at math? Not unless you Count Dracula." << endl;
    cout << "    * Why should you never argue with a 90-degree angle? Because it's always right." << endl;

    return;
}// end of DisplayProgramIntro

/************************************************************************************************
 * Gets the user's input from the name and displays it in a welcome message
 * Params: None
 * Returns: the user's name
 ***********************************************************************************************/
string GetUserName() {
string userName  = "?";
// Get user name and welcome them
cout << endl;
cout << "What is your full name: ";
getline(cin, userName); // Handle spaces in name
cout << "Welcome " <<userName << " to the Silly Simple Math Tutor!" << endl;
    cout << endl;

return userName;
}// end of GetUserName

/************************************************************************************************
 * Generate each random question
 * Params: mathLevel used to set the left and right number ranges
 * Return the current question's data as a int vector
 * Example: return {mathLevel, leftNum, mathSymbol, rightNum, correctAnswer};
 ***********************************************************************************************/
vector<int> GenerateRandomQuestion(int mathLevel) {

    // used to convert random number to a specific math type
    enum MathType {ADD = 1, SUB = 2, MULT = 3, DIV = 4};
    MathType mathType = ADD;

    int temp = 0; // Used for switching left and right numbers
    int leftNum = 0; // the left number
    int rightNum = 0; // the right number
    char mathSymbol = '?'; // this is the math symbol displayed in the console
    int correctAnswer = 0; // the answer that the user provides

    int levelRange = mathLevel * LEVEL_RANGE_CHANGE;

    mathType = static_cast<MathType>(rand() % 4 + 1); // generates random number for math symbol (+=0, -=1, *=2, /=3)

    leftNum = rand() %  levelRange + 1; // generates random left number output between 1 and the currentRange
    rightNum = rand() % levelRange + 1; // generates random right number output between 1 and currentRange

    //mathType = 5; //-used for testing switch default

    switch (mathType) {
        case ADD: //Addition
            mathSymbol = '+';
            correctAnswer = leftNum + rightNum;
            break;
        case SUB: //Subtraction
            mathSymbol = '-';
            if (leftNum < rightNum) { // Switch left and right num if right num is greater
                temp = leftNum;
                leftNum = rightNum;
                rightNum = temp;
            }
            correctAnswer = leftNum - rightNum;
            break;
        case MULT: //Multiplication
            mathSymbol = '*';
            correctAnswer = leftNum * rightNum;
            break;
        case DIV: //Division
            mathSymbol = '/';
            // Avoids fractions while keeping logic simple
            correctAnswer = leftNum;
            leftNum *= rightNum;
            break;
        default: // Error handling if mathType is not between 1 and 4. This should not happen
            cout << "Invalid question type: " << mathType << endl;
            cout << "Program ended with error " << endl;
            cout << "Please report this error to Cameron." << endl;
            throw runtime_error("Invalid MathType: " + mathType);
            exit(-1); // end the program
    }

    // return a vector with the current question's data
    return{mathLevel, leftNum, mathSymbol, rightNum, correctAnswer};

} // end of GenerateRandomQuestion

/************************************************************************************************
 * Loop until the user inputs a numeric value and then return the value
 * Params: None
 * Return: the user's numeric input
 ***********************************************************************************************/
int GetNumericValue() {

    int userAnswer = 0;

    // Loop until the user enter numeric data
    while (!(cin >> userAnswer)) {
        cin.clear();//clear the cin error flag
        // need to include the limits library to use numeric_limits
        cin.ignore(numeric_limits<streamsize>::max(),
            '\n');
        cout << "\tInvalid input!" << endl;
        cout << "\t Please enter a number: ";
    } // end of get userAnswer while loop

    return userAnswer;
}//end of GetNumericValue

/************************************************************************************************
 * Give the user 3 attempts to answer the question correctly
 * Params: userName to address the user, and current question data as a vector
 * Return true if they answered it correctly otherwise false
 ***********************************************************************************************/
bool GiveThreeAttempts(string userName, vector<int> &currentQuestion) {
    int userAnswer = 0;
    bool isCorrect = false;

    //pull the questions data out of the vector
   int mathLevel = currentQuestion.at(0);
   int leftNum = currentQuestion.at(1);
   char mathSymbol = static_cast<char>(currentQuestion.at(2));
   int rightNum = currentQuestion.at(3);
   int correctAnswer = currentQuestion.at(4);

    for (int i = 1; i <= MAX_ATTEMPTS; i++) { // Gives the user three attempts

        // Get and check user answer
        cout << "[Level #" << mathLevel << "] " << userName << ", what is "
        << leftNum << mathSymbol << rightNum << "? ";

        int userAnswer = GetNumericValue();

        if (userAnswer == correctAnswer) { // Checks if user answer is correct
            cout << "\tCongrats, you got it correct!" << endl;
            isCorrect = true;
            currentQuestion.push_back(i);
            break;
        }
        else if (i == 3) { // If the user has used their last attempt and it waa not right
            currentQuestion.push_back(0);
            cout << "\tSorry you are out of attempts" << endl;
            cout << "\tThe correct answer was " << correctAnswer << endl;
        }
        else { // If the answer is incorrect and the user has attempts left
            cout << "\tBummer, that was incorrect" << endl;
            cout << "\tYou have " << MAX_ATTEMPTS-i << " attempt(s) left." << endl;
        }
    } //end of for loop

    return isCorrect;
} // end of GiveThreeAttempts

void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel) {

    if (totalCorrect == 3) { // If the user gets 3 correct in a currentQuestion

        mathLevel++;
        cout << "WooHoo - Leveling you up to mathLevel " << mathLevel << endl;
        cout << "The numbers are now between 1 and " << (mathLevel * LEVEL_RANGE_CHANGE) << endl << endl;
        totalCorrect = 0;
        totalCorrect = 0; // Resets total correct streak
    }
    else if (totalIncorrect == 3) { // If the user gets three incorrect in a currentQuestion (not including incorrect attempts)

        mathLevel--;
        cout << "BooHoo - mathLeveling you down to mathLevel " << mathLevel << endl;
        cout << "The numbers are now between 1 and " << (mathLevel * LEVEL_RANGE_CHANGE) << endl << endl;
        totalCorrect = 0;
        totalIncorrect = 0; // Resets total incorrect streak
    }
}

/************************************************************************************************
 * Keeps looping until the user enter y, yes, n, no
 * Params: strings - user's name
 * Returns the user's y/yes/n/no input
 ***********************************************************************************************/
string YesNoQuestion(string question) {

    string userInput = "?";

    // validate y, yes, n, no
    while (true) { // Checks if user y or n expected is valid
        cout << question;
        getline(cin, userInput);
        cout << endl;

        // to lower case the user's input
        for (int i = 0; i < userInput.size(); i++) { // Changes user answer to all lowercase
            userInput.at(i) = tolower(userInput.at(i));
        }
        if (userInput == "y" || userInput == "yes" || userInput == "n" || userInput == "no") {
            break; // break out of the inner while loop
        } else {
            cout << "\tInvalid input please try again..."
            << endl;
        }// end of inner while loop to validated y, yes, n, no
    }// end of while loop

    return userInput;
}// end of AskToPlayAgain

/************************************************************************************************
 * Display summary report after y or yes is inputted
 * Params: 2D Vector of allQuestions
 * Return: void
 ***********************************************************************************************/
void DisplaySummaryReport(const vector<vector<int>> &allQuestions) {

    // variables to pull data out of my 2D vector
    int mathLevel = 1; // Current mathLevel the user is on
    int leftNum = 0; // the left number
    char mathSymbol = '?'; // this is the math symbol displayed in the console
    int rightNum = 0; // the right number
    int correctAnswer = 0;
    int attempts = 0; // variable used to display number of attempts

    int totalIncorrect = 0; // Keeps track if user has gotten 3 correct in a currentQuestion
    int totalCorrect = 0; // Keeps track if user has gotten 3 incorrect in a currentQuestion

    // report heading
    cout << "======================================================" << endl;
    cout << "                  Summary Report              " << endl;
    cout << "======================================================" << endl;
    cout << "  Level              Questions              Attempts" << endl;
    cout << "  ------       ---------------------       ----------" << endl;

    // loop through the 2D vector to display all allQuestions
    for (int i = 0; i < allQuestions.size(); i++) {
        //pull the current currentQuestion's data out into more readable variables
        mathLevel = allQuestions.at(i).at(0);
        leftNum = allQuestions.at(i).at(1);
        mathSymbol = static_cast<char>(allQuestions.at(i).at(2));
        rightNum = allQuestions.at(i).at(3);
        correctAnswer = allQuestions.at(i).at(4);
        attempts = allQuestions.at(i).at(5);

        //displays the question and sets the distance of them apart
        cout << " " << setw(4) << right << mathLevel << " "
             << setw(15) << right << leftNum << " "
             << mathSymbol << " "
             << setw(2) << right << rightNum << " "
             << setw(2) << right << "="
             << setw(5) << right << correctAnswer << " ";

        //displays the attempts
        if (attempts != 0) {
            cout << "             " << attempts << endl;
            totalCorrect++;
        }
        else {
            cout << "         Incorrect" << endl;
            totalIncorrect++;
        }
    }
    //displays the summary stats
    //Gathers the total amount of allQuestions and outputs it

    cout << "\nTotal Questions:    " << setw(5) << right << allQuestions.size() << endl;
    //Gathers the total amount of correct allQuestions and outputs it
    cout << "Total Correct:      " << setw(5) << totalCorrect << endl;
    //Gathers the total amount of incorrect allQuestions and outputs it
    cout << "Total Incorrect:    " << setw(5) << totalIncorrect << endl;
    //Takes the total amount of correct allQuestions multiplies by 100 then divides by the total amount
    //Gathers the average and outputs it with a percent sign
    cout << "Average Correct:    " << setw(5) << totalCorrect * 100 / allQuestions.size() << "%" << endl;

}//end of DisplaySummaryReport

/************************************************************************************************
 * Asks the user if they want to save the current game and stores there answers in a fiel
 * Params: strings - userInput and ofstream
 * Return: errors and where questions where saved
 ***********************************************************************************************/

void SaveCurrentGame(string userName, const vector<vector<int>> &allQuestions) {

    // Output file stream
    ofstream outFS;

    // Ask the user if they want to save
    string userInput = YesNoQuestion(userName + " would you like to go save yes = y | no = n? ");

    // Displays a message if no or n is slected and returns to main
    if (userInput == "n" || userInput == "no") {
        cout << "Saving the game was cancelled." << endl;
        return;
    }

    cout << "Saving game, please wait..." << endl;

    // Open File
    outFS.open(FILE_NAME);

    // Throws back an error if file can't be found
    if (!outFS.is_open()) {
        throw runtime_error("Could not open file" + FILE_NAME + " for writing.");
    }
        // Writes a 2D vector to the file
        for (int i = 0; i < allQuestions.size(); i++) {
            outFS << allQuestions.at(i).at(0) << " "
                  << allQuestions.at(i).at(1) << " "
                  << allQuestions.at(i).at(2) << " "
                  << allQuestions.at(i).at(3) << " "
                  << allQuestions.at(i).at(4) << " "
                  << allQuestions.at(i).at(5) << " " << endl;
        }
    outFS.close();

    cout << allQuestions.size() << " Questions were saved to " << FILE_NAME << "." << endl;
    } // end of SaveCurrentGame

/************************************************************************************************
 * Loads previous game if available
 * Params: 2D Vector of allQuestions
 * Return: void
 ***********************************************************************************************/

int LoadPreviousGame(string userName, vector<vector<int>> &allQuestions){

    string userInput;
    ifstream inFS;
    int mathLevel = 1; // Current mathLevel the user is on
    int leftNum = 0;
    int mathSymbol = 0;
    int rightNum = 0;
    int correctAnswer = 0;
    int attempts = 0;

    // Opens the file
    inFS.open(FILE_NAME);
    if (!inFS.is_open()) {
        cout << "It looks like you have never played the game before." << endl;
        cout << "Good luck!" << endl;
        return mathLevel;
    }

    // Ask if they want to load a save

    userInput = YesNoQuestion("Would you like to load your previous game? yes = y no = n:" );

    if (userInput == "n" || userInput == "no") {
        cout << "Load game was cancelled." << endl;
        inFS.close();
        return mathLevel;
    }

    cout << "Loading game, please wait... " << endl;

    allQuestions.clear();

    // Reads a question then adds it to the 2D vector
    while (inFS >> mathLevel >> leftNum >> mathSymbol >> rightNum >> correctAnswer >> attempts) {
        allQuestions.push_back({mathLevel, leftNum, mathSymbol, rightNum, correctAnswer, attempts});
    }

    // Throws back an error if file cannot be found
    if (!inFS.is_open()) {
        throw runtime_error("Something went wrong with reading the " + FILE_NAME + "file.");
    }
    inFS.close();

    cout << allQuestions.size() << " Questions were loaded to " << FILE_NAME << "." << endl;

    return mathLevel;

}