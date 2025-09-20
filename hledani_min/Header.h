// Tento zdrojovy kod jsem vypracoval zcela samostatne bez cizi pomoci 
// Neokopiroval jsem ani neopsal jsem cizi zdrojove kody
//Nikdo me pri vypracovavani neradil 
//Pokud nektery radek porusuje toto pravidlo je oznacek koment NENI MOJE TVORBA
//Poruseni techto pravidel se povazuje za podvod, ktery lze potrestat VYLOUCENIM ZE STUDIA
//Olga Lomova 38601

#pragma once

#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <Windows.h>
#include <vector>
#include <stack>
#include <conio.h>
#include <ctime>

using namespace std;

enum consoleColor
{
	BLACK = 0,
	DARK_BLUE = 1,
	DARK_CYAN = 3,
	DARK_YELLOW = 6,
	DARK_GRAY = 8,
	BLUE = 9,
	CYAN = 11,
	GREEN = 10,
	RED = 12,
	MAGENTA = 13,
	YELLOW = 14,
	WHITE = 15
};

const int BORDER = 100;
const int MINE = 10;
const int EMPTY_CELL = 0;
const int NUMBER_OF_MINES = 10;

void setColor(int background, int text);
void gotoxy(int x, int y);

class Map
{
private:
	int size;
	vector <vector<int>> map;
	vector <vector<int>> mask;
public:
	Map();
	bool fullMap();
	void fill(int px, int py);
	int openMask(int x, int y);
	bool checkBorder(int x, int y);
	void show();
	void coutColor(int number);
	void initMap();
	void initMask();
	void setRandMines(int numMines);
	void setDigits();
};

class Game
{
private:
	void showLogo();
public:
	void gameOver();
	void gameWin();
	void run();
};

class Keyboard
{
private:
	int ch;
public:
	Keyboard();
	void waitKey();
	int getKey();
};

class Cursor
{
private:
	int x;
	int y;
	int temp_x;
	int temp_y;
public:
	Cursor();
	void save();
	void undo();
	void incX();
	void decX();
	void incY();
	void decY();
	void move();
	int getX();
	int getY();
};

#endif