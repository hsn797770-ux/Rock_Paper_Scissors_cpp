/*
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;
enum enplaying {stone = 1,Paper = 2,Scissor = 3};

int ReadScreen(string Message)
{
	int Rounds;
	cout <<Message<< endl;
	cin >> Rounds;
	return Rounds;
}

int RandomNumber(int From, int To) {
	return rand() % (To - From + 1) + From;
}

enplaying UserOption(int Option) {
	if (Option == enplaying::stone)
		return enplaying::stone;
	else if (Option == enplaying::Scissor)
		return enplaying::Scissor;
	else
		return enplaying::Paper;
}

string EnumToString(enplaying choice) {
	switch (choice) {
	case stone:  
		return "stone";
	case Paper:
		return "Paper";
	case Scissor:
		return "Scissor";
	default: 
		return "Unknown";
	}
}

enplaying ComputerOption(int Random) {

	if (Random == enplaying::stone)
		return enplaying::stone;
	else if (Random == enplaying::Scissor)
		return enplaying::Scissor;
	else
		return enplaying::Paper;
}

void CompaireToResults(enplaying Computer, enplaying User,int &Draw,int &WinnerCom,int &LoseCom)
{
		if (Computer == User) {
			cout << "Round Winner : " << "[No Winner] ." << endl;
			system("color 6F");
			Draw += 1;
		}
		else if (Computer < User || Computer - User == 2) {
			cout << "Round Winner : " << "Player Winner ." << endl;
			system("color 2F");
			WinnerCom += 1;
		}
		else {
			cout << "Round Winner : " << "Computer Winner ." << endl;
			system("color 4F");
			system("echo \a");
			LoseCom += 1;
		}
}

void PrintResults(int NumberOfRound,int &Draw,int &WinnerCom,int &LoseCom)
{
	for (int i = 1; i <= NumberOfRound; i++)
	{
		enplaying Computer = ComputerOption(RandomNumber(1, 3));
		enplaying User = UserOption(ReadScreen("Enter Your Option ? [1] : stone, [2] : Paper, [3] : Scissor"));
		cout << "----------------Round [ " << i << "] ------------------" << endl;
		cout << "player choice : " << EnumToString(User) << endl;
		cout << "Computer choice : " << EnumToString(Computer) << endl;
		CompaireToResults(Computer, User,Draw,WinnerCom,LoseCom);
		cout << "---------------------------------------------------------" << endl;
	}
}

void PrintAllResultsinTheGame(int Rounds,int Draw,int Winnercom,int LoseCom)
{
	cout << "-----------------------------------------------------";
	cout << "\n\t\t+++ G a m e O v e r +++\t\t\n";
	cout << "-----------------------------------------------------";
	cout << "\n-------------------Game Result-----------------------\n";
	cout << "Game Rounds        : " << Rounds << endl;
	cout << "Player1 won times  : " << Winnercom << endl;
	cout << "Computer won times : " << LoseCom << endl;
	cout << "Draw times         : " << Draw << endl;
	if (Winnercom > LoseCom)
		cout << "Final Winner : Player Winner . " << endl;
	else if(LoseCom>Winnercom)
		cout << "Final Winner : Computer Winner . " << endl;
	else
		cout << "Final Winner : Now Winner . " << endl;

}

int main()
{
	srand((unsigned)time(NULL));
	char PlayAgain;
	do {
		int Draw = 0, WinnerCom = 0, LoseCom = 0;
		int Rounds = ReadScreen("Enter How Many Rounds the Game Will be .");
		PrintResults(Rounds, Draw, WinnerCom, LoseCom);
		PrintAllResultsinTheGame(Rounds, Draw, WinnerCom, LoseCom);
		cout << "\n\nDo you want to play again ?? (Y/N) ..";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
	return 0;
}
*/


#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;
enum enGameChoice { stone = 1, Paper = 2, Scissor = 3 };

enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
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
	return rand() % (To - From + 1) + From;
}

string WinnerName(enWinner Winner)
{
	string arrWinnerNames[3] = { "Player1","Computer","No Winner" };
	return arrWinnerNames[Winner - 1];
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo) 
{
	if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
	{
		return enWinner::Draw;
    }

	switch (RoundInfo.Player1Choice)
	{
	case enGameChoice::stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissor)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Scissor:
		if (RoundInfo.ComputerChoice == enGameChoice::stone)
		{
			return enWinner::Computer;
		}
		break;
	}
	return enWinner::Player1;
}

string ChoiceName(enGameChoice Choice) 
{
	string arrGameChoices[3] = { "Stone","Paper","Scissors" };

	return arrGameChoices[Choice - 1];

}

void SetWinnerScreenColor(enWinner Winner) 
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F");//screen green
		break;
	case enWinner::Computer:
		system("color 4F");//screen red
		cout << "\a";
		break;
	default:
		system("color 6F");//screen yellow
		break;
    }
}

void PrintRoundResults(stRoundInfo RoundInfo) 
{
	cout << "\n______________Round [" << RoundInfo.RoundNumber << "] ______________\n\n";
	cout << "Player1  Choice: " << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner     : [" << RoundInfo.WinnerName << "] \n";
	cout << "____________________________________\n" << endl;

	SetWinnerScreenColor(RoundInfo.Winner);
}

enWinner WhoWonTheGame(short Player1WinTimes,short ComputerWinTimes)
{
	if (Player1WinTimes > ComputerWinTimes)
		return enWinner::Player1;
	else if (ComputerWinTimes > Player1WinTimes)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}

stGameResults FillGameResults(int GameRounds,short Player1WinTimes,short ComputerWintimes,short DrawTimes)
{
	stGameResults GameResults;

	GameResults.GameRounds = GameRounds;
	GameResults.Player1WinTimes = Player1WinTimes;
	GameResults.ComputerWinTimes = ComputerWintimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWonTheGame(Player1WinTimes, ComputerWintimes);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);

	return GameResults;

}

enGameChoice ReadPlayer1Choice() 
{
	short Choice = 1;
	do {
		cout << "\n your Choice : [1]:Stone, [2]:Paper, [3]:Scissor ? ";
		cin >> Choice;
	} while (Choice < 1 || Choice > 3);
	return (enGameChoice)Choice;
}

enGameChoice GetComputerChoice() 
{
	return (enGameChoice)RandomNumber(1, 3);
}

stGameResults PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begains:\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);
        
		if(RoundInfo.Winner == enWinner::Player1)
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
	string Tabs = "";
	for (short i = 0; i < NumberOfTabs; i++)
		Tabs += "\t";
	return Tabs;
}

void ShowGameOverScreen()
{
	cout << Tabs(2) << "__________________________________________________________\n\n";
	cout << Tabs(2) << "                        +++ G a m e O v e r +++\n";
	cout << Tabs(2) << "__________________________________________________________\n\n";

}

void ShowFinalGameResults(stGameResults GameResults)
{
	cout << Tabs(2) << "___________________________[Game Results ]____________________\n\n";
	cout << Tabs(2) << "Round                : " << GameResults.GameRounds << endl;
	cout << Tabs(2) << "Player 1Won Times    : " << GameResults.Player1WinTimes << endl;
	cout << Tabs(2) << "Computer won Times   : " << GameResults.ComputerWinTimes << endl;
	cout << Tabs(2) << "Draw Times           : " << GameResults.DrawTimes << endl;
	cout << Tabs(2) << "Final Winner         : " << GameResults.WinnerName << endl;
	cout << Tabs(2) << "_______________________________________________________________" << endl;

	SetWinnerScreenColor(GameResults.GameWinner);
}

short ReadHowManyRounds() 
{
	short GameRounds = 1;
	do {
		cout << "How Many Rounds 1 to 10 ? \n";
		cin >> GameRounds;

	} while (GameRounds < 1 || GameRounds > 10);
	return GameRounds;
}

void ResetScreen() 
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain = 'Y';
	do {
		ResetScreen();
		stGameResults GameResults = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResults(GameResults);

		cout << endl << Tabs(3) << "Do you want to play again? Y/N?";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();
	return 0;

}