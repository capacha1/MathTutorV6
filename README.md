# Math Tutor V6

<b>Table of Content</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)
- [Console Output Examples](#console-output-examples)
-   [Program Intro](#program-intro)
-   [Leveling up](#leveling-up)
-   [Leveling down](#leveling-down)
-   [Invalid Number input](#invalid-number-input)
-   [Invalid Yes or No Input](#invalid-yes-or-no-input)

## Summary
This is a Silly Simple Math Tutor for young children.
- Display the program header
- Tells a few jokes
- Gets the user's name and welcomes to the user to the game
- Asks user if they want to load their previous game
- Displays a math question of +, -,*, or /
- Gets the user's answer
- Tells the user if they are correct
- Tells the user if they are incorrect 
- Asks the user if they want another question
- Keeps track of the users questions they got right
- Levels them up if they got three questions right in a row
- Levels them down if they got three questions wrong in a row
- If user enters an answer besides a number it will ask them to put in a number
- If user enters no after question summary report will appear
- Summary report will show questions, level, attempts, and more
- Everything is neatly displayed in functions at the bottom
- Asks the user if the want to save
- Says goodbye to the user


## Maintainers 
[@capacha1](https://github.com/capacha1) Cameron Pacha
[@ConnorStolpe](https://github.com/ConnorStolpe) Connor Stolpe


## New Concepts Used
- Try and Catch
- Saving a file
- Loading a file

## New Features
- Do Try code
- Question to save your game
- Output errors if not saved correctly

## Functions: ##
| Function | What it does |
|---|---|
| 'DisplayGameIntro()' | Prints the welcome banner and somewhat silly math jokes. |
| 'GetUserName()' | Asks for the user's name, greets them, and returns the name. |
| 'GenerateRandomQuestion(mathLevel)' | Makes a random +, -, *, and / question based on the user's current level. |
| ' GiveThreeAttempts(userName, currentQuestion)' | Gives the user up to 3 attempts at a question. |
| ' CheckForLevelChange(totalCorrect, totatlIncorrect, mathLevel)' | Moves the user up a level after 3 correct answers, or down after three incorrect answers. |
| ' AskToPlayAgain(userName) ' | Asks whether to keep playing and accepts only y, yes, n, or no in an capitalization. | 
|DisplaySummaryReport(allQuestions) '| Prints a table of every question with its level and attempts, followed by by the totals and a percent correct. |
 |SaveCurrentGame(userName, allQuestions) '| Asks the user if they want to save the game. Then puts the users input into a file. |
 |LoadPreviousGame(userName, allQuestions) '| Asks the user if they want to load their previous game. Then pulls the data from any saved file. |


## Leveling up

![image](https://github.com/user-attachments/assets/5d080404-892d-4570-a55d-d109c187e1c2)

## Leveling down
![image](https://github.com/user-attachments/assets/8cf91710-b636-4ebb-87d5-522ac1ccf488)


## Invalid number input
![image](https://github.com/user-attachments/assets/b040b7bb-fba3-4e8f-a352-165760ced1d8)



## Invalid Yes or No input
![image](https://github.com/user-attachments/assets/1d748827-8a42-488e-97ee-f12847d74245)


## Summary Report Example

![image](https://github.com/user-attachments/assets/950b319e-ca14-4029-b64f-71f7a18f1215)

## Saving Game 
![image](![SavingGame.png](../../OneDrive/Pictures/Screenshots/SavingGame.png))

## Loading Previous Game
![image](![LoadingPreviousGame.png](../../OneDrive/Pictures/Screenshots/LoadingPreviousGame.png))



Thanks for playing!
End of program
```

[Back to Top](#math-tutor-v6)
