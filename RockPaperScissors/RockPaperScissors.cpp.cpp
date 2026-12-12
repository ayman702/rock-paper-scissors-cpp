#include <iostream>
#include <string>
#include<cmath>
#include<cstdlib>
using namespace std;
enum enGameChoice { Stone = 1, Papper = 2, Scissors = 3 };
enum enWinner { Player = 1, Computer = 2, draw = 3 };
struct stRoundInfo {
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice CombuterChoice;
	enWinner Winner;
	string WinnerName;
};
struct stGameResults
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};
int RandomNumber(int From, int To) {
	int ranNum = rand() % (To - From + 1) + From;
	return ranNum;
}
enGameChoice ReadPlayerChoice() {
	int playerSelection;

	do {
		cout << "your Choice :  [1]:stone, [2]:paper, [3]:Scissors ?";
		cin >> playerSelection;
		return (enGameChoice)playerSelection;
	} while (playerSelection < 1 || playerSelection>3);
}
enGameChoice ReadCombuterChoice() {
	int combuterChoice = RandomNumber(1, 3);

	return (enGameChoice)combuterChoice;

}
string WinnerName(enWinner Winner) {
	string arr[3] = { "Player1","Combuter","No Winner" };
	return arr[Winner - 1];
}
short ReadHowManyRounds() {
	short GameRounds = 1;
	do {
		cout << "How Many Round 1 to 10 ? \n";
		cin >> GameRounds;
	} while (GameRounds < 1 || GameRounds>10);
	return GameRounds;
}
enWinner WhoWonTheRound(stRoundInfo RoundInfo) {
	if (RoundInfo.Player1Choice == RoundInfo.CombuterChoice) {
		return enWinner::draw;
	}
	switch (RoundInfo.Player1Choice) {
	case enGameChoice::Stone:
		if (RoundInfo.CombuterChoice == enGameChoice::Papper) {
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Papper:
		if (RoundInfo.CombuterChoice == enGameChoice::Scissors) {
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Scissors:
		if (RoundInfo.CombuterChoice == enGameChoice::Stone) {
			return enWinner::Computer;
		}
		break;
	}
	return enWinner::Player;
}
void SetScreenColor(enWinner Winner) {
	switch (Winner) {
	case enWinner::Player:
		system("color 2F");
		break;
	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;
	case enWinner::draw:
		system("color 6F");
		break;
	}
}
enWinner WhoWonTheGame(short Player1WinTimer, short ComputerWinTime) {
	if (Player1WinTimer > ComputerWinTime)
		return enWinner::Player;
	else if (ComputerWinTime > Player1WinTimer)
		return enWinner::Computer;
	else
		return enWinner::draw;

}
stGameResults FillGameResults(int GameRound, short Player1WinTimer, short ComputerWinTime, short DrawTimes) {
	stGameResults GameResults;
	GameResults.GameRounds = GameRound;
	GameResults.Player1WinTimes = Player1WinTimer;
	GameResults.ComputerWinTimes = ComputerWinTime;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWonTheGame(Player1WinTimer, ComputerWinTime);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);
	return GameResults;
}
string ChoiceName(enGameChoice Choice) {
	string arr[3] = { "Stone","Paper","Scissors" };
	return arr[Choice - 1];
}
void PrintRoundResults(stRoundInfo RoundInfo) {
	cout << "\n____________ Round [" << RoundInfo.RoundNumber << "] ____________\n\n";
	cout << "Player1 Choice: " << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "Computer Choice: " << ChoiceName(RoundInfo.CombuterChoice) << endl;
	cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
	cout << "_________________________________________\n" << endl;
	SetScreenColor(RoundInfo.Winner);



}
stGameResults PlayGame(short HowManyRounds) {
	stRoundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;
	for (int i = 1;i <= HowManyRounds;i++) {

		cout << "Round [" << i << "] Begins:\n\n";
		RoundInfo.RoundNumber = i;
		RoundInfo.Player1Choice = ReadPlayerChoice();
		RoundInfo.CombuterChoice = ReadCombuterChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Player)
			Player1WinTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerWinTimes++;
		else
			DrawTimes++;
		PrintRoundResults(RoundInfo);
	}
	return FillGameResults(HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes);

}
string Tabs(short NumberOfTabs) {
	string t = "";
	for (int i = 1;i < NumberOfTabs;i++) {
		t = t + "\t";
		cout << t;
	}
	return t;
}
void ShowGameOverScreen() {
	cout << Tabs(2) << "________________________________________________________________\n\n";
	cout << Tabs(2) << "                        +++ GAME OVER +++\n\n";
	cout << Tabs(2) << "________________________________________________________________\n\n";
}
void ShowFinalResults(stGameResults GameResult) {

	cout << Tabs(2) << "______________________[Game Result]__________________________\n\n";
	cout << Tabs(2) << "Game Rounds        : " << GameResult.GameRounds << endl;
	cout << Tabs(2) << "Player1 won times  : " << GameResult.Player1WinTimes << endl;
	cout << Tabs(2) << "Combuter won times : " << GameResult.ComputerWinTimes << endl;
	cout << Tabs(2) << "Draw times         : " << GameResult.DrawTimes << endl;
	cout << Tabs(2) << "Final Winner     : " << GameResult.WinnerName << endl;
	cout << "\t\t_____________________________________________________________\n\n";

}
void ResetScreen() {
	system("cls");
	system("color 0F");
}
void GameStart() {

	char PlayAgin = 'y';

	do {
		ResetScreen();
		stGameResults GameResult = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalResults(GameResult);
		cout << endl << Tabs(3) << "Do you want to play again? Y/N?";
		cin >> PlayAgin;
	} while (PlayAgin == 'Y' || PlayAgin == 'y');

}
int main() {
	srand((unsigned)time(NULL));
	GameStart();


}