// Tento zdrojovy kod jsem vypracoval zcela samostatne bez cizi pomoci 
// Neokopiroval jsem ani neopsal jsem cizi zdrojove kody
//Nikdo me pri vypracovavani neradil 
//Pokud nektery radek porusuje toto pravidlo je oznacek koment NENI MOJE TVORBA
//Poruseni techto pravidel se povazuje za podvod, ktery lze potrestat VYLOUCENIM ZE STUDIA
//Olga Lomova 38601

#include "Header.h"

Map::Map()
{
	size = 10;
}

bool Map::fullMap()
{
	int count = 0;
	for(int i = 1; i < size - 1; i++)
	{
		for (int j = 1; j < size - 1; j++)
			if (mask[j][i] == 1)
				count++;
	}
	if (count == ((size - 2) * (size - 2) - NUMBER_OF_MINES))
		return (true);
	return (false);
}

int Map::openMask(int x, int y)
{
	mask[x][y] = 1;
	if (map[x][y] == MINE)
		return (MINE);
	else if (map[x][y] == EMPTY_CELL)
		return (EMPTY_CELL);
	return (1);
}

bool Map::checkBorder(int x, int y)
{
	if (x < 0 || x >= size)
		return (false);
	if (y < 0 || y >= size)
		return (false);
	if (x <= 0 || x >= size - 1 || y <= 0 || y >= size - 1) 
		return (true);
	return (false);
}

void Map::setRandMines(int numMines)
{
	int i = 0;
	if ((size - 2) * (size - 2) > numMines)
	{
		while (i < numMines)
		{
			int x = 0;
			int y = 0;
			do
			{
				x = rand() % (size - 2) + 1;
				y = rand() % (size - 2) + 1;
			} while (map[x][y] == MINE);
			map[x][y] = MINE;
			i++;
		}
	}
	else
	{
		cout << "Too many mines" << endl;
		return;
	}
}
void Map::setDigits()
{
	int digit = 0;
	for (int i = 1; i < size - 1; i++)
		for (int j = 1; j < size - 1; j++)
		{
			if (map[j][i] == MINE)
				continue;
			if (map[j][i + 1] == MINE)
				digit++;
			if (map[j][i - 1] == MINE)
				digit++;
			if (map[j + 1][i] == MINE)
				digit++;
			if (map[j - 1][i] == MINE)
				digit++;
			if (map[j + 1][i + 1] == MINE)
				digit++;
			if (map[j - 1][i + 1] == MINE)
				digit++;
			if (map[j + 1][i - 1] == MINE)
				digit++;
			if (map[j - 1][i - 1] == MINE)
				digit++;
			map[j][i] = digit;
			digit = 0;
		}
}

void Map::initMap()
{
	for (int i = 0; i < size; i++)
	{
		vector <int> temp;
		for (int j = 0; j < size; j++)
			if (i == 0 || j == 0 || i == size - 1 || j == size - 1)
				temp.push_back(BORDER);
			else
				temp.push_back(EMPTY_CELL);
		map.push_back(temp);
	}
}

void Map::initMask()
{
	for (int i = 0; i < size; i++)
	{
		vector <int> temp;
		for (int j = 0; j < size; j++)
			if (i == 0 || j == 0 || i == size - 1 || j == size - 1)
				temp.push_back(BORDER);
			else
				temp.push_back(EMPTY_CELL);
		mask.push_back(temp);
	}
}

void Map::coutColor(int number)
{
	if (number == 1)
	{
		setColor(BLACK, GREEN);
		cout << number;
		setColor(BLACK, WHITE);
	}
	else if (number == 2)
	{
		setColor(BLACK, BLUE);
		cout << number;
		setColor(BLACK, WHITE);
	}
	else if (number == 3)
	{
		setColor(BLACK, YELLOW);
		cout << number;
		setColor(BLACK, WHITE);
	}
	else if (number == 4)
	{
		setColor(BLACK, MAGENTA);
		cout << number;
		setColor(BLACK, WHITE);
	}
	else if (number == 5)
	{
		setColor(BLACK, DARK_YELLOW);
		cout << number;
		setColor(BLACK, WHITE);
	}
	else if (number == 6)
	{
		setColor(BLACK, DARK_CYAN);
		cout << number;
		setColor(BLACK, WHITE);
	}
	else if (number == 7)
	{
		setColor(BLACK, DARK_BLUE);
		cout << number;
		setColor(BLACK, WHITE);
	}
	else if (number == 8)
	{
		setColor(BLACK, CYAN);
		cout << number;
		setColor(BLACK, WHITE);
	}
}

void Map::show()
{
	gotoxy(0, 0);
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++)
		{
			if (mask[j][i] == EMPTY_CELL)
			{
				cout << '.';
				continue;
			}	
			if (map[j][i] == BORDER)
			{
				setColor(BLACK, WHITE);
				cout << '#';
				setColor(BLACK, WHITE);
			}
			else if (map[j][i] == MINE)
			{
				setColor(BLACK, RED);
				cout << '*';
				setColor(BLACK, WHITE);
			}
			else if (map[j][i] >= 1 && map[j][i] <= 8)
				coutColor(map[j][i]);
			else
				cout << ' ';
		}
		cout << endl;
	}
}

void Map::fill(int px, int py)
{
	stack <int> stk;
	stk.push(px);
	stk.push(py);
	int x = 0;
	int y = 0;
	while (true)
	{
		y = stk.top();
		stk.pop();
		x = stk.top();
		stk.pop();
		if (map[x][y + 1] == EMPTY_CELL && mask[x][y + 1] == 0)
		{
			stk.push(x);
			stk.push(y + 1);
		}
		mask[x][y + 1] = 1;
		if (map[x][y - 1] == EMPTY_CELL && mask[x][y - 1] == 0)
		{
			stk.push(x);
			stk.push(y - 1);
		}
		mask[x][y - 1] = 1;
		if (map[x + 1][y] == EMPTY_CELL && mask[x + 1][y] == 0)
		{
			stk.push(x + 1);
			stk.push(y);
		}
		mask[x + 1][y] = 1;
		if (map[x - 1][y] == EMPTY_CELL && mask[x - 1][y] == 0)
		{
			stk.push(x - 1);
			stk.push(y);
		}
		mask[x - 1][y] = 1;
		if (map[x + 1][y + 1] == EMPTY_CELL && mask[x + 1][y + 1] == 0)
		{
			stk.push(x + 1);
			stk.push(y + 1);
		}
		mask[x + 1][y + 1] = 1;
		if (map[x - 1][y + 1] == EMPTY_CELL && mask[x - 1][y + 1] == 0)
		{
			stk.push(x - 1);
			stk.push(y + 1);
		}
		mask[x - 1][y + 1] = 1;
		if (map[x - 1][y - 1] == EMPTY_CELL && mask[x - 1][y - 1] == 0)
		{
			stk.push(x - 1);
			stk.push(y - 1);
		}
		mask[x - 1][y - 1] = 1;
		if (map[x + 1][y - 1] == EMPTY_CELL && mask[x + 1][y - 1] == 0)
		{
			stk.push(x + 1);
			stk.push(y - 1);
		}
		mask[x + 1][y - 1] = 1;
		if (stk.empty())
			break;
	}
	show();
}

Keyboard::Keyboard()
{
	ch = 0;
}
void Keyboard::waitKey()
{
	ch = _getch();
}
int Keyboard::getKey()
{
	return ch;
}

Cursor::Cursor()
{
	x = 1;
	y = 1;
	temp_x = 1;
	temp_y = 1;
}

void Cursor::save()
{
	temp_x = x;
	temp_y = y;
}

void Cursor::undo()
{
	x = temp_x;
	y = temp_y;
}

void Cursor::incX()
{
	x++;
}

void Cursor::decX()
{
	x--;
}

void Cursor::incY()
{
	y++;
}

void Cursor::decY()
{
	y--;
}

int Cursor::getX()
{
	return (x);
}

int Cursor::getY()
{
	return (y);
}

void Cursor::move()
{
	gotoxy(x, y);
}

void Game::showLogo()
{
	gotoxy(40, 11);
	setColor(BLACK, DARK_GRAY);
	cout << "Minesweeper" << endl;
	setColor(BLACK, WHITE);
	Sleep(2000);
	system("cls");
}

void Game::gameOver()
{
	gotoxy(40, 11);
	setColor(BLACK, RED);
	cout << "Game over" << endl;
	setColor(BLACK, WHITE);
	Sleep(2000);
	gotoxy(0, 15);
	system("pause");
}

void Game::gameWin()
{
	gotoxy(40, 11);
	setColor(BLACK, MAGENTA);
	cout << "YOU WON!!!" << endl;
	setColor(BLACK, WHITE);
	Sleep(2000);
	gotoxy(0, 15);
	system("pause");
}

void Game::run()
{
	showLogo();
	Map map;
	map.initMap();
	map.initMask();
	map.setRandMines(NUMBER_OF_MINES);
	map.setDigits();
	map.show();
	Keyboard kb;
	Cursor c;
	c.move();
	bool i = true;
	while (i)
	{
		kb.waitKey();
		c.save();
		switch (kb.getKey())
		{
		//nahoru
		case 72:
			c.decY();
			break;
		//vlevo
		case 75:
			c.decX();
			break;
		//vpravo
		case 77:
			c.incX();
			break;
		//dolu
		case 80:
			c.incY();
			break;
		case 13:
			int res = map.openMask(c.getX(), c.getY());
			if (res == MINE)
			{
				i = false;
				map.show();
				gameOver();
			}
			else if (res == EMPTY_CELL)
			{
				map.fill(c.getX(), c.getY());
				map.show();
			}
			map.show();
			break;
		}
		if (map.checkBorder(c.getX(), c.getY()))
			c.undo();
		if (map.fullMap())
			gameWin();
		c.move();
	}
}