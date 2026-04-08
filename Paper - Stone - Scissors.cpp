// Include required libraries
#include <iostream>
#include <cstdlib>
#include <ctime>

 // Use namespace std for short
using namespace std;


// Define the choices available in game.
enum enGameChoice {Stone = 1, Paper = 2, Scissors = 3};

// Define possible winners for a round or game.
enum enWinner {Player1 = 1, Computer = 2, Draw = 3};

// Store the details of the game round.
struct stRoundInfo
{
   short RoundNumber = 0;
   enGameChoice Player1Choice;
   enGameChoice ComputerChoice;
   enWinner Winner;
   string WinnerName;
};

// Store game results after all rounds are finalized.
struct stGameResults
{
   short GameRounds = 0;
   short Player1WinTimes = 0;
   short ComputerWinTimes = 0;
   short DrawTimes = 0;
   enWinner GameWinner;
   string WinnerName = "";
};


// Generate and return a random number
int RandomNumber(int From, int To)
{
   return rand() % (To - From + 1) + From;
}

// Function to return computer choice (Stone - Paper - Scissors)
enGameChoice GetComputerChoice()
{
   return (enGameChoice)RandomNumber(1, 3);
}

// Determine the winner of a round based on player and computer choices.
enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
   if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
       return enWinner::Draw;

   switch (RoundInfo.Player1Choice)
   {
   case enGameChoice::Stone:
       return (RoundInfo.ComputerChoice == enGameChoice::Paper) ? enWinner::Computer : enWinner::Player1;
   case enGameChoice::Paper:
       return (RoundInfo.ComputerChoice == enGameChoice::Scissors) ? enWinner::Computer : enWinner::Player1;
   case enGameChoice::Scissors:
       return (RoundInfo.ComputerChoice == enGameChoice::Stone) ? enWinner::Computer : enWinner::Player1;
   }
}

// Purpose: Determine the final game winner based on win counts.
enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes)
{
   if (Player1WinTimes > ComputerWinTimes) return enWinner::Player1;
   else if (ComputerWinTimes > Player1WinTimes) return enWinner::Computer;
   else return enWinner::Draw;
}

// Purpose: Converts an enGameChoice enum to a string representation.
string ChoiceName(enGameChoice Choice)
{
   string arrGameChoices[3] = { "Stone", "Paper", "Scissors" };
   return arrGameChoices[Choice - 1];
}

// Get the winner's name as a string instead of struct
string WinnerName(enWinner Winner)
{
   string arrWinnerName[3] = { "Player1", "Computer", "No Winner (Draw)" };
   return arrWinnerName[Winner - 1];
}

// Let the player make their move.
enGameChoice ReadPlayer1Choice()
{
   short Choice;
   do
   {
       cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ";
       cin >> Choice;
   } while (Choice < 1 || Choice > 3);
   return (enGameChoice)Choice;
}

// Display  single round results.
void PrintRoundResults(stRoundInfo RoundInfo)
{
   cout << "\n____________ Round [" << RoundInfo.RoundNumber << "] ____________\n\n";
   cout << "Player1 Choice: " << ChoiceName(RoundInfo.Player1Choice) << endl;
   cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
   cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
   cout << "_________________________________________\n" << endl;
}


// Main function for running the game and choosing the required reounds.
stGameResults PlayGame(short HowManyRounds)
{
   stRoundInfo RoundInfo;
   short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

   for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
   {
       cout << "\nRound [" << GameRound << "] begins:\n";
       RoundInfo.RoundNumber = GameRound;
       RoundInfo.Player1Choice = ReadPlayer1Choice();
       RoundInfo.ComputerChoice = GetComputerChoice();
       RoundInfo.Winner = WhoWonTheRound(RoundInfo);
       RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

       if (RoundInfo.Winner == enWinner::Player1)
           Player1WinTimes++;
       else if (RoundInfo.Winner == enWinner::Computer)
           ComputerWinTimes++;
       else
           DrawTimes++;

       PrintRoundResults(RoundInfo);
   }

   return { HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes, WhoWonTheGame(Player1WinTimes, ComputerWinTimes), WinnerName(WhoWonTheGame(Player1WinTimes, ComputerWinTimes)) };
}

// Control game rounds between player and PC.
void StartGame()
{
   char PlayAgain = 'Y';

   do
   {
       system("cls");
       stGameResults GameResults = PlayGame(3);
       cout << "\nGame Over! Winner: " << GameResults.WinnerName << endl;

       cout << "\nDo you want to play again? (Y/N): ";
       cin >> PlayAgain;

   } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
   srand((unsigned)time(NULL));
   StartGame();
   return 0;
}