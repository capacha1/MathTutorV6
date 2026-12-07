
/********************************************************************************************************************************************
 Program....: MathTutorV6
 Programmers: Cameron Pacha Connor Stolpe
 Section....: 2 10:00am
 Date.......: 2026.12.4
 GitHub Repo: https://github.com/capacha1/MathTutorV6
 Description: An easy math tutor for young children. In version 6, it displays the program's intro, gets the full user's name, asks the user
              if they want to load previous game, asks a simple question of + - * or /, tells them if they are correct or incorrect, asks if they
              want to go again, repeats if they do,and mathLevels up or down if they get 3 correct or incorrect. After answering allQuestions if
              the user submits no then a summary report will appears. This shows the allQuestions they did the mathLevel they were on and amount
              of attempts.Last it asks if they want to save the questions they just answered.
********************************************************************************************************************************************/

#ifndef MATHTUTORV5_MATH_TUTORV5_H
#define MATHTUTORV5_MATH_TUTORV5_H

#include <string>
#include <vector>

using namespace std;

void DisplayProgramIntro();

string GetUserName();

int LoadPreviousGame(string userName, vector<vector<int>> &allQuestions);

vector<int> GenerateRandomQuestion(int mathLevel);
int GetNumericValue();
bool GiveThreeAttempts(string userName, vector<int> &currentQuestion);
void CheckForLevelChange(int &totalCorrect, int &totalIncorrect,
                         int &Level);
string YesNoQuestion(string question);
void DisplaySummaryReport(const vector<vector<int>> &allQuestions);
void SaveCurrentGame(string userName, const vector<vector<int>> &allQuestions);

#endif //MATHTUTORV5_MATH_TUTORV5_H
