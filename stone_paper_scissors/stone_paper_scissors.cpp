#include <iostream>

#include <cstdlib>

using namespace std;

enum enoptions { ston = 1, paper = 2, scissor = 3 };

enum enwiner { playar = 1, computer = 2, draw = 2 };

short ReadHowManyTimes()
{
	short Number = 0;
	do
	{
		cout << "how many round do you wont play ?" << endl;
		cin >> Number;
	} while (Number < 0 && Number >11);
	return Number;
}

struct stRoundResult
{
	short round = 0;
	enoptions playarchois ;
	enoptions computerchois;
	enwiner winer;
	string winername = "";

};

struct stGameresult
{
	short rpundgame = 0;
	short playarwintim = 0;
	short computerwintim = 0;
	short drwotime = 0;
	enwiner winer;
	string winername = "";
};

enoptions randomNum(int from, int to)
{
	short randnum = 0;
	randnum = rand() % (to - from + 1) + from;
	return enoptions(randnum);
}

string tap(short num)
{
	string space = "";
	for (int i = 0; i < num; i++)
	{
		space += "\t";
	}
	return space;
}

enoptions ReadPlayarCoise()
{
	short playarchoise =1;
	do
	{
		cout << "chois number one of these : ston = 1, paper = 2, scissor = 3" << endl;
		cin >> playarchoise;
	} while (playarchoise < 1 || playarchoise>3);
	return enoptions(playarchoise);
}

enoptions  GetComputerCHOIS()
{
	return enoptions(randomNum(1, 3));
}

enwiner WhOWonRound(stRoundResult roundresult)
{
	if (roundresult.playarchois == roundresult.computerchois)
	{
		return enwiner::draw;
	}
	switch (roundresult.playarchois)
	{
	case enoptions::scissor:
			if (roundresult.computerchois == enoptions::ston )
				return enwiner::computer;
			break;
	case enoptions::paper:
			if (roundresult.computerchois == enoptions::scissor )
				return enwiner::computer;
			break;
	case enoptions::ston:
			if (roundresult.computerchois == enoptions::paper)
				return enwiner::computer;
			break;
	}

	return enwiner::playar;
}

string WinerName(enwiner winer)
{
	string arr[3] = { "playar","computer","No winner" };
	return arr[winer - 1];
}

string ChousName(enoptions chois)
{
	string	ArrNameCois[3] = { "ston","paper","scissor" };
	return ArrNameCois[chois - 1];
}

void SetScrenColor(enwiner winer)
{
	switch (winer)
	{
	case enwiner::playar:
		system("color 2F");
		break;
	case enwiner::computer:
		system("color 4F");
		cout << "\a";
		break;
	default:
		system("color 6F");
		break;

	}
}

void PrintRoundResult(stRoundResult roundresult)
{
	cout << "\n-------------- ROUND[" << roundresult.round << "]--------------\n" << endl;
	cout << "player chois   : " << ChousName(roundresult.playarchois)<<endl;
	cout << "computer chois : " << ChousName(roundresult.computerchois)<<endl;
	cout << "Round winer      : " << roundresult.winername<<endl;
	cout << "-------------------------------------" << endl;
	SetScrenColor(roundresult.winer);
}

enwiner  WhoWonGame(short  playarwintim, short computerwintime)
{
	if (playarwintim > computerwintime)
		return enwiner::playar;
	else if (computerwintime > playarwintim)
		return enwiner::computer;
	else
		return enwiner::draw;
}

string GameWineName(enwiner name)
{

	string arrname[3] = { "playar","computer","drwo" };
	return arrname[name - 1];
} 

stGameresult FillGameResult(short num, short  playarwintim, short computerwintime, short drwotime)
{
	stGameresult GameRsult;
	GameRsult.rpundgame = num;
	GameRsult.computerwintim = computerwintime;
	GameRsult.playarwintim = playarwintim;
	GameRsult.drwotime = drwotime;
	GameRsult.winer = WhoWonGame(playarwintim, computerwintime);
	GameRsult.winername = GameWineName(GameRsult.winer);

	return GameRsult;
}

stGameresult PlayGame(short whoManyRounds)
{
	stRoundResult roundresult;
	short playarwintim = 0, computerwintime = 0, drwotime = 0;
	for (int i = 1; i <= whoManyRounds; i++)
	{
		cout << "\nROUND [" << i << "]\n";
		roundresult.round = i;

		roundresult.playarchois = ReadPlayarCoise();

		roundresult.computerchois = GetComputerCHOIS();

		roundresult.winer = WhOWonRound(roundresult);

		roundresult.winername = WinerName(roundresult.winer);

		//Increase win/Draw counters
		if (roundresult.winer == enwiner::playar)
			playarwintim++;
		else if (roundresult.winer == enwiner::computer)
			computerwintime++;
		else
			drwotime++;
		PrintRoundResult(roundresult);
	}
	return FillGameResult(whoManyRounds, playarwintim, computerwintime, drwotime);
	
}

void ShwoGameResult(stGameresult GameResult)
{
	cout << tap(2) << "-------------------====**GAME RESULT**=====---------------------" << endl;
	cout << tap(2) << "game rounds       : " << GameResult.rpundgame << endl;
	cout << tap(2) << "playar win tims   : " << GameResult.playarwintim << endl;
	cout << tap(2) << "computer win tims : " << GameResult.computerwintim << endl;
	cout << tap(2) << "drwo tims         : " << GameResult.drwotime << endl;
	cout << tap(2) << "the winer         : " << GameResult.winername << endl;
	cout << tap(2) << "================================================================" << endl;

}

void ShwoGameOver()
{
	cout << "\n\n\n";
	cout << tap(2) << "----------------------------------------------------------------" << endl;
	cout << tap(2) << "------------------------- GAME OVER ----------------------------" << endl;
	cout << tap(2) << "----------------------------------------------------------------" << endl;
}

void RstSecren()
{
	system("cls");

	system("color 0F");
}

void StartGame()
{
	char x = 'Y';
	do
	{
		RstSecren();
		stGameresult GameResult = PlayGame(ReadHowManyTimes());
		ShwoGameOver();
		ShwoGameResult(GameResult);

		cout << "do you wont play again ? (Y/N) ";
		cin >> x;

	}while(x == 'y' || x == 'Y');
}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();
}