#include <iostream>
#include <cstdlib>//«·»—‰«„Ã ÌﬁÊ„ »⁄„· ·⁄»… ÕÃ— Ê —ﬁ… „ﬁ’
#include <ctime> 
using namespace std;

enum enGameChoce{Stone=1,Paper=2,Scissor=3};

enum enWinner{Player1=1,Computer=2,Draw=3};

struct StroundInfo
{

	short RoundNum = 0;
	enGameChoce Player1Choice;
	enGameChoce ComputerChoice;
	enWinner Winner;
	string WinnerName;

}; 

struct StGameResults
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";


};

int RandomNumber(int From, int To)
{
	return rand() % (To - From + 1) + From;
}

enGameChoce GetComputerChoice() {

	return (enGameChoce)RandomNumber(1,3);
}

enWinner WhoWonTheRound(StroundInfo RoundInfo) {

	if (RoundInfo.ComputerChoice == RoundInfo.Player1Choice)
		return enWinner::Draw;

	switch (RoundInfo.Player1Choice)
	{
	case enGameChoce::Stone:
		if (RoundInfo.ComputerChoice == enGameChoce::Paper)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoce::Paper:
		if (RoundInfo.ComputerChoice == enGameChoce::Scissor)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoce::Scissor:
		if (RoundInfo.ComputerChoice == enGameChoce::Stone)
		{
			return enWinner::Computer;
		}
		break;
	}
	return enWinner::Player1;
}

enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes) {

	if (Player1WinTimes > ComputerWinTimes) return enWinner::Player1;
	else if (ComputerWinTimes> Player1WinTimes) return enWinner::Computer;
	else
	{
		return enWinner::Draw;
	}

}

string ChoiceName(enGameChoce Choice) {

	string arrGameChoices[3] = { "Stone", "Paper", "Scissors" };
	return arrGameChoices[ Choice - 1 ];

}

string WinnerName(enWinner Winner) {

	string arrWinnerName[3] = { "Player1", "Computer", "No Winner (Draw)" };
	return arrWinnerName[Winner - 1];

}

enGameChoce ReadPlayer1Choice() {

	short Choice;

	do
	{
		cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ";
		cin >> Choice;

	} while (Choice< 1|| Choice > 3);
	return (enGameChoce)Choice;
}

void SetWinnerScreenColor(enWinner Winner) {

	switch (Winner)
	{
	case Player1:
		system("color 2F");
		break;
	case Computer:
		system("color 4F");
		cout << "\a";
		break;
	default:
		system("color 6F");
		break;
	}

}

void PrintRoundResults(StroundInfo RoundInfo) {

	cout << "\n____________ Round [" << RoundInfo.RoundNum << "] ____________\n\n";
	cout << "Player1 Choice: " << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
	cout << "_________________________________________\n" << endl;
}

StGameResults PlayGame(short HowManyRounds) {

	StroundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins:\n";
		RoundInfo.RoundNum = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);
		SetWinnerScreenColor(RoundInfo.Winner);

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

int ReadHowmanyRounds(/*int numOfRounds*/) {

	int numOfRounds = 0;
	do
	{
		cout << "Enter How Many Rounds Do you Want From [1 10] ";
		cin >> numOfRounds;
	} while (numOfRounds < 1|| numOfRounds > 10);
	return numOfRounds;

}

void GameOver() {

	cout << "\t\t" << "--------------------------------\n";
	cout << "\t\t" << "         +++G A M E O V E R+++\n";
	cout<<"\t\t"<< "--------------------------------\n\n";

}


void ShowFinalGameResults(StGameResults GameResults) {

	cout << "\t\t" << "----------------[ Game Results ]----------------\n\n";
	cout << "\t\t" << "Game Rounds\t: " << GameResults.GameRounds<<endl;
	cout << "\t\t" << "Player1 win times : " << GameResults.Player1WinTimes << endl;
	cout << "\t\t" << "Player1 win times : " << GameResults.ComputerWinTimes << endl;
	cout << "\t\t" << "Draw win times : " << GameResults.DrawTimes << endl;
	cout << "\t\t" << "The Final Winnar is " << GameResults.WinnerName << endl;
	cout << "\t\t" << "-----------------------------------------------"<<endl;
	SetWinnerScreenColor(GameResults.GameWinner);

}

void ResatScreen() {

	system("cls");
	system("color 0F");

}

void StartGame() {

	char PlayAgain = 'Y';
	do
	{
		ResatScreen();  // Clear the screen before starting a new game.
		StGameResults GameResults = PlayGame(ReadHowmanyRounds()); // Play 3 rounds.
		GameOver();/* cout <<"\t\t\tthe Winer IS: " << GameResults.WinnerName << endl;*/
		ShowFinalGameResults(GameResults);

		cout << "\nDo you want to play again? (Y/N): ";
		cin >> PlayAgain;

	} while ((PlayAgain == 'Y' || PlayAgain == 'y'));

}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();
	return 0;

}

