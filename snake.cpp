#include <iostream>
#include <cctype>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <string>
#include <fstream>
#include <Windows.h>
#include <conio.h>

using namespace std;



enum code {
	display,
	snake,
	food,
	head
};

enum AI {

	AImovement,
	AIfood

};

void table(char mat[10][10][5])
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			cout << "[ ";
			if (mat[i][j][food] == 'G')
			{
				SetConsoleTextAttribute(hConsole, 2);
				cout << mat[i][j][display];
				SetConsoleTextAttribute(hConsole, 7);

			}
			else if (mat[i][j][food] == 'R')
			{
				SetConsoleTextAttribute(hConsole, 4);
				cout << mat[i][j][display];
				SetConsoleTextAttribute(hConsole, 7);
			}
			else if (mat[i][j][food] == '(')
			{
				SetConsoleTextAttribute(hConsole, 6);
				cout << mat[i][j][display];
				SetConsoleTextAttribute(hConsole, 7);
			}
			else if (mat[i][j][food] == ')')
			{
				SetConsoleTextAttribute(hConsole, 1);
				cout << mat[i][j][display];
				SetConsoleTextAttribute(hConsole, 7);
			}
			else if (mat[i][j][food] == 'R')
			{
				SetConsoleTextAttribute(hConsole, 4);
				cout << mat[i][j][display];
				SetConsoleTextAttribute(hConsole, 7);
			}
			else
			{
				cout << mat[i][j][display];
			}
			cout << " ]";
		}
		cout << endl;
	}
	cout << endl;
}

void snakelength(char mat[10][10][5], int& Slength, int PX[], int PY[], char movedirection, int gamemode)
{
	int newX = PX[0], newY = PY[0];
	switch (movedirection)
	{
	case 'a': newX--; break;
	case 's': newY++; break;
	case 'w': newY--; break;
	case 'd': newX++; break;
	}

	if (newX < 0) {
		newX = 9;
	}
	else if (newX > 9) {
		newX = 0;
	}
	if (newY < 0) {
		newY = 9;
	}
	else if (newY > 9) {
		newY = 0;
	}

	for (int i = Slength - 1; i > 0; --i)
	{
		PX[i] = PX[i - 1];
		PY[i] = PY[i - 1];
	}

	PX[0] = newX;
	PY[0] = newY;

	if (gamemode == 1)
	{
		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
			{
				mat[i][j][snake] = 'E';
			}
		}
	}
	else
	{
		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
			{
				mat[i][j][snake] = 'E';
			}
		}

		for (int i = 0; i < 10; i++)
		{
			mat[i][0][snake] = 'L';
			mat[i][9][snake] = 'L';
			mat[0][i][snake] = 'L';
			mat[9][i][snake] = 'L';
		}

	}

	for (int i = 0; i < Slength; i++)
	{
		int sx = PX[i], sy = PY[i];
		if (i == 0)
		{
			mat[sy][sx][snake] = 'H';
		}
		else if (i == Slength - 1)
		{
			mat[sy][sx][snake] = 'T';
		}
		else
		{
			mat[sy][sx][snake] = 'B';
		}
	}
}

void foodspawn(char mat[10][10][5], int& timer)
{

	int BPX, BPY, OPX, OPY, portalcount = 0;
	bool checkuse = false;

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			if ((mat[i][j][food] == ')' || mat[i][j][food] == '(') && (mat[i][j][snake] == 'H' || mat[i][j][snake] == 'T' || mat[i][j][snake] == 'B'))
			{
				checkuse = true;
			}
		}
	}

	if (timer >= 50 && checkuse == false)
	{
		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
			{
				if (mat[i][j][food] == ')' || mat[i][j][food] == '(')
				{
					mat[i][j][food] = 'E';
				}
			}
		}
	}


	while (true)
	{
		int foodtype = rand() % 100;
		int RNGx = rand() % 10;
		int RNGy = rand() % 10;

		if (foodtype <= 50)
		{
			if (mat[RNGy][RNGx][snake] == 'E' && mat[RNGy][RNGx][food] == 'E') // normal food
			{
				mat[RNGy][RNGx][food] = 'F';
			}
		}
		else if (foodtype > 50 && foodtype < 80)
		{
			if (mat[RNGy][RNGx][snake] == 'E' && mat[RNGy][RNGx][food] == 'E') // enhanced food
			{
				mat[RNGy][RNGx][food] = 'G';
			}
		}
		else
		{
			if (mat[RNGy][RNGx][snake] == 'E' && mat[RNGy][RNGx][food] == 'E') // speed food
			{
				mat[RNGy][RNGx][food] = 'R';
			}
		}

		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
			{
				if (mat[i][j][food] == '(')
				{
					portalcount++;
				}
			}
		}

		if (foodtype <= 15 && portalcount < 1)
		{

			bool check = false;

			while (true)
			{

				BPX = rand() % 10;
				BPY = rand() % 10;
				OPX = rand() % 10;
				OPY = rand() % 10;

				if (!check)
				{
					if (mat[BPY][BPX][snake] == 'E' && mat[BPY][BPX][food] == 'E') // normal food
					{
						timer = 0;
						mat[BPY][BPX][food] = ')';
						check = true;
					}
				}
				else
				{

					if (mat[OPY][OPX][snake] == 'E' && mat[OPY][OPX][food] == 'E') // normal food
					{
						mat[OPY][OPX][food] = '(';
						break;
					}
				}
			}
		}
		else
		{
			break;
		}


	}
}

void eating(char mat[10][10][5], int& Slength, bool& gamespeed, int PY[], int PX[], int& score)
{

	int BPX = 0, BPY = 0, OPX = 0, OPY = 0;

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			if (mat[i][j][food] == ')')
			{
				BPX = i;
				BPY = j;
			}

			if (mat[i][j][food] == '(')
			{
				OPX = i;
				OPY = j;
			}
		}
	}

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			if (mat[i][j][food] == 'F' && mat[i][j][snake] == 'H')
			{
				mat[i][j][food] = 'E';
				Slength++;
				score = score + 5;
			}
			else if (mat[i][j][food] == 'G' && mat[i][j][snake] == 'H')
			{
				mat[i][j][food] = 'E';
				Slength = Slength + 2;
				score = score + 10;
			}
			else if (mat[i][j][food] == 'R' && mat[i][j][snake] == 'H')
			{
				mat[i][j][food] = 'E';
				Slength++;
				gamespeed = true;
				score = score + 5;
			}
			else if (mat[i][j][food] == '(' && mat[i][j][snake] == 'H')
			{
				PX[0] = BPX;
				PY[0] = BPY;
				score = score + (Slength);
			}
			else if (mat[i][j][food] == ')' && mat[i][j][snake] == 'H')
			{
				PX[0] = OPX;
				PY[0] = OPY;
				score = score + (Slength);
			}

		}
	}
}

char checkgameresult(char mat[10][10][5], int PX[], int PY[], int Slength)
{
	for (int i = 1; i < Slength; i++)
	{
		if (PX[i] == PX[0] && PY[i] == PY[0])
		{
			return 'L';
		}
	}

	int count = 0;
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			if (mat[i][j][snake] != 'E')
			{
				count++;
			}
		}
	}

	if (count > 97)
	{
		return 'W';
	}

	return 'C';
}



void mapping_Algorithm(char AImat[10][10][2], char mat[10][10][5])
{

	int savex, savey;
	bool isfoodfound = false;

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{

			if (mat[i][j][snake] == 'H')
			{
				savex = i;
				savey = j;
			}
		}
	}

	foodfound:

	AImat[savex][savey][AIfood] = '0';

	for (int i = 1; i < 10; i++)
	{

		for (int j = 1; j < 10; j++)
		{

			if (savex + i < 10)
				AImat[savex + i][savey][AIfood] = (i + '0');

			if (savex - i >= 0)
				AImat[savex - i][savey][AIfood] = (i + '0');

			if (savey + j < 10)
				AImat[savex][savey + j][AIfood] = (j + '0');

			if (savey - j >= 0)
				AImat[savex][savey - j][AIfood] = (j + '0');

		}
	}



	for (int i = 1; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{

			if ((savey - i) >= 0)
			{
				AImat[j][savey - i][AIfood] = (i + '0');
			}

			if ((savey + i) < 10)
			{
				AImat[j][savey + i][AIfood] = (i + '0');
			}

			if ((savex - i) >= 0)
			{
				AImat[savex - i][j][AIfood] = (i + '0');
			}

			if ((savex + i) < 10)
			{
				AImat[savex + i][j][AIfood] = (i + '0');
			}

		}

	}

	if (!isfoodfound)
	{
		for (int Nfood = 1; Nfood < 10; Nfood++)
		{
			for (int i = 1; i < 10; i++)
			{
				for (int j = 0; j < 10; j++)
				{

					if (mat[i][j][display] == '*' && AImat[i][j][AIfood] == (Nfood + '0'))
					{
						savex = i;
						savey = j;
						isfoodfound = true;
						goto foodfound;
					}

				}
			}
		}
	}
}

char AImove(char AImat[10][10][2], char mat[10][10][5], char movedirection)
{

	int headx, heady, smallestvalue, movementID;
	int move[4];

	for (int i = 0; i < 10; i++)
	{

		for (int j = 0; j < 10; j++)
		{

			if (mat[i][j][display] == 'o' || mat[i][j][snake] == 'L')
			{
				AImat[i][j][AImovement] = (9 + '0');
			}
			else
			{
				AImat[i][j][AImovement] = AImat[i][j][AIfood];
			}

			if (mat[i][j][snake] == 'H')
			{
				headx = i;
				heady = j;
			}

		}
	}



	move[0] = AImat[headx + 1][heady][AImovement];
	move[1] = AImat[headx - 1][heady][AImovement];
	move[2] = AImat[headx][heady + 1][AImovement];
	move[3] = AImat[headx][heady - 1][AImovement];

	smallestvalue = move[0];
	movementID = 0;

	for (int i = 1; i < 4; i++)
	{

		if (smallestvalue > move[i])
		{
			smallestvalue = move[i];
			movementID = i;
		}

	}

	switch (movementID)
	{
	case 0: return 's'; break;
	case 1: return 'w'; break;
	case 2: return 'd'; break;
	case 3: return 'a'; break;
	}

	return 0;

}

int main()
{
	srand(time(0));
	char mat[10][10][5], AImat[10][10][2];
	char input = '1', movedirection = 's', gamestate = 'C';
	int Slength = 2, counter = 0, timer = 0, SaveSLength = Slength;
	int spawnpercentage, foodcount = 0, score = 0;
	bool start = false, gamespeed = false;
	int PX[200] = { 0 };
	int PY[200] = { 0 };
	int gamemode;

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			mat[i][j][snake] = 'E';
			mat[i][j][display] = ' ';
			mat[i][j][food] = 'E';
			mat[i][j][head] = 'E';
		}
	}

	PX[0] = 1; PY[0] = 2;
	PX[1] = 0; PY[1] = 2;
	mat[PY[0]][PX[0]][snake] = 'H';
	mat[PY[1]][PX[1]][snake] = 'T';

	cout << "enter 1 to start:" << endl << "enter 2 for the AI to start:\n";
	cin >> gamemode;


	cout << "press to start {A S W D}" << endl;

	while (gamestate == 'C')
	{
		foodcount = 0;
		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
			{
				mat[i][j][head] = 'E';

				if (mat[i][j][food] == 'F' || mat[i][j][food] == 'G' || mat[i][j][food] == 'R')
				{
					foodcount++;
				}

				if (mat[i][j][snake] == 'H')
				{
					mat[i][j][head] = 'H';
				}

			}

		}


		if (gamemode == 1)
		{
			if (_kbhit())
			{
				input = _getch();
				switch (input)
				{
				case 'a': movedirection = 'a'; break;
				case 's': movedirection = 's'; break;
				case 'w': movedirection = 'w'; break;
				case 'd': movedirection = 'd'; break;
				}
				if (input == 'a' || input == 's' || input == 'w' || input == 'd')
				{
					if (!start)
					{
						PX[0] = 1; PY[0] = 1;
						PX[1] = 0;  PY[1] = 1;
						for (int i = 0; i < 10; i++)
						{
							for (int j = 0; j < 10; j++)
							{
								mat[i][j][snake] = 'E';
							}

						}
						mat[PY[0]][PX[0]][snake] = 'H';
						mat[PY[1]][PX[1]][snake] = 'T';
					}
					start = true;
				}
			}
		}
		else
		{

			if (Slength == 2)
			{
				mapping_Algorithm(AImat, mat);
			}

			if (SaveSLength != Slength || counter % 10 == 0)
			{
				mapping_Algorithm(AImat, mat);
				SaveSLength = Slength;
			}

			input = AImove(AImat, mat, movedirection);

			switch (input)
			{
			case 'a': movedirection = 'a'; break;
			case 's': movedirection = 's'; break;
			case 'w': movedirection = 'w'; break;
			case 'd': movedirection = 'd'; break;
			}
			if (input == 'a' || input == 's' || input == 'w' || input == 'd')
			{
				if (!start)
				{
					PX[0] = 1; PY[0] = 1;
					PX[1] = 0;  PY[1] = 1;
					for (int i = 0; i < 10; i++)
					{
						for (int j = 0; j < 10; j++)
						{
							mat[i][j][snake] = 'E';
						}

					}
					mat[PY[0]][PX[0]][snake] = 'H';
					mat[PY[1]][PX[1]][snake] = 'T';
				}
				start = true;
			}
		}



		if (start)
		{

			snakelength(mat, Slength, PX, PY, movedirection, gamemode);
			eating(mat, Slength, gamespeed, PX, PY, score);

			spawnpercentage = 1 + rand() % 100;
			if (spawnpercentage < 20 && foodcount < 5) //food settings
			{
				foodspawn(mat, timer);
			}

			for (int i = 0; i < 10; i++)
			{
				for (int j = 0; j < 10; j++)
				{
					if (mat[i][j][snake] == 'H')
					{
						mat[i][j][display] = '@';
					}
					else if (mat[i][j][snake] == 'T' || mat[i][j][snake] == 'B')
					{
						mat[i][j][display] = 'o';
					}
					else if (mat[i][j][food] == 'F')
					{
						mat[i][j][display] = '*';
					}
					else if (mat[i][j][food] == 'G')
					{
						mat[i][j][display] = '*';
					}
					else if (mat[i][j][food] == 'R')
					{
						mat[i][j][display] = '*';
					}
					else if (mat[i][j][food] == '(')
					{
						mat[i][j][display] = 'O';
					}
					else if (mat[i][j][food] == ')')
					{
						mat[i][j][display] = 'O';
					}
					else if (mat[i][j][snake] == 'L')
					{
						mat[i][j][display] = 220;
					}
					else
					{
						mat[i][j][display] = ' ';
					}
				}
			}

			table(mat);

			if (gamemode == 2) {
				cout << endl;
				for (int i = 0; i < 10; i++)
				{

					for (int j = 0; j < 10; j++)
					{
						cout << "[ " << AImat[i][j][AImovement] << " ]";
					}
					cout << endl;
				}
			}


			cout << endl << "move around with {A S W D}" << endl;

			cout << "score: " << score << endl;

			gamestate = checkgameresult(mat, PX, PY, Slength);


			if (gamespeed && counter < 20)
			{
				Sleep(250);
				counter++;
				timer++;
			}
			else
			{
				Sleep(400);
				gamespeed = false;
				counter = 0;
				timer++;
			}
			system("cls");
		}
	}

	table(mat);

	if (gamestate == 'L')
	{
		cout << "you lost";
	}
	else if (gamestate == 'W')
	{
		cout << "you win";
	}

	cout << "\nyour win score was: " << score;

}