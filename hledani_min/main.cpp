// Tento zdrojovy kod jsem vypracoval zcela samostatne bez cizi pomoci 
// Neokopiroval jsem ani neopsal jsem cizi zdrojove kody
//Nikdo me pri vypracovavani neradil 
//Pokud nektery radek porusuje toto pravidlo je oznacek koment NENI MOJE TVORBA
//Poruseni techto pravidel se povazuje za podvod, ktery lze potrestat VYLOUCENIM ZE STUDIA
//Olga Lomova 38601

#include "Header.h"

void gotoxy(int x, int y)
{
	COORD p = { x, y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), p);
}

void setColor(int background, int text)
{
	HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hStdOut, (WORD)((background << 4) | text));
}

int main()
{
	srand(time(0));
	Game game;
	game.run();
}