#include <windows.h>
#include <conio.h>
#include <ctime>
#include <iostream>
#include<string>
#include <cstdlib>
#include<fstream>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
const WCHAR* explosion = L"1.wav";
const WCHAR* bullets = L"3.wav";
const WCHAR* over  = L"4.wav";
const WCHAR* start = L"6.wav";
int main();
void speed(char arr[][50],int&a,int&b,int&c,int&d,char&ch) {
	for (int i = 26; i < 35; i++) {
		arr[33][i] = '+';
		if ((a==33 && i == b) || (a == 33 && i == c) || (a == 33 && i == d)) {
		 if ((ch == 'a' || ch == 'A' || ch == 75) && c > 1) {
			c-=2;
			d-=2;
			b-=2;
		}
		 else if ((ch == 'd' || ch == 'D' || ch == 77) && c < 48) {
			 c+=2;
			 d+=2;
			 b+=2;
		 }
		}
	}
}
void PlaySingleSound( const WCHAR* soundFile) {
	PlaySound(NULL, NULL, 0);
	PlaySound(soundFile, NULL, SND_FILENAME | SND_ASYNC);
}
 
void Boss();
void Bossmov(int& x, int& y, bool& enemymov, int& w, int& z);
bool bosslevel = false;
using namespace std;
const int mainrow = 40;
const int maincol = 50;
const int Max_Bullet = 50;
const int EnemyBullets = 10;
bool level = false;
int movestarThreshold = 20;
int  asteroidrate = 10;
int enemyBulletThreshold = 20;
int  cratethresh = 30;
void setColor(int color) {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void reset() {
	bosslevel = false;
	level = false;
	movestarThreshold = 20;
	asteroidrate = 10;
	enemyBulletThreshold = 20;
	cratethresh = 30;
}
void cratesgenerate(char arr[][maincol]) {
	srand(time(NULL));
	int i, j;
	i = rand() % 3 + 2;
	j = rand() % 48 + 2;
	arr[i][j] = '$';
}
void movcrates(char arr[][maincol]) {
	// Move crates down by 1 row
	for (int x = mainrow - 2; x >= 2; x--) {
		for (int y = 2; y < maincol - 1; y++) {
			if (arr[x][y] == '$') {
				// Clear the current position of the crate
				arr[x][y] = ' ';

				// Move the crate one row down and overwrite whatever is in the new position
				if (x + 1 < mainrow-1) {
					arr[x + 1][y] = '$';
				}
			}
		}
	}
}
	void enemyBulletMovement(int enemyBullets[EnemyBullets][3], char arr[][maincol], int& lives, int a, int b,int c,int d) {
		for (int i = 0; i < EnemyBullets; i++) {
			if (enemyBullets[i][2] == 1) { // Active bullet
				int row = enemyBullets[i][0] + 1;
				int col = enemyBullets[i][1];

				// Clear the old position
				arr[enemyBullets[i][0]][enemyBullets[i][1]] = ' ';

				if (row < 39) {
					if (row == a && col == b|| row == a && col == c|| row == a && col == d) { // Collision with player
						lives--;
						enemyBullets[i][2] = 0; // Deactivate bullet
					}
					else if (arr[row][col] == '|') {
						enemyBullets[i][2] = 0;
						arr[row][col] = 0;
					}
					else {
						enemyBullets[i][0] = row; // Move bullet down
						arr[row][col] = '|';
					}
				}
				else {
					enemyBullets[i][2] = 0; // Deactivate if out of bounds
				}
			}
		}
	}


	void enemyship(int& x, int& y, bool& enemymov) {

		if (y < maincol-2 && enemymov) {
			y++;
		}
		else {
			enemymov = false;
			if (y > 2 && enemymov == false) {
				y--;
			}
			else
				enemymov = true;
		}
	}
	void asteriods(char arr[][maincol]) {
		srand(time(NULL));
		int i, j;
		i = rand() % 20 + 2;
		j = rand() % 48 + 2;
		arr[i][j] = '#';
	}

	void movasteroids(char arr[][maincol]) {
		for (int x = 38; x >= 2; x--) {
			for (int y = 2; y < 28; y++) {
				if (arr[x][y] == '#') {
					arr[x][y] = ' ';
					if (x + 1 < 38) {
						arr[x + 1][y] = '#';
					}
				}
			}
		}
	}

	void stars(char arr[][maincol]) {
		int i, j;
		i = rand() % 20 + 2;
		j = rand() % (maincol -2) + 2;
		arr[i][j] = '*';
	}

	void movastars(char arr[][maincol], int& scorestar, int a, int b, int c, int d) {
		for (int row = mainrow-1; row >= 2; row--) {
			for (int col = 2; col < maincol-2; col++) {
				if (arr[row][col] == '*') {
					if (row + 1 == a && col == b || row + 1 == a && col == c || row + 1 == a && col == d) {
						scorestar+=10;
						arr[row][col] = ' ';
						return;
					}
					arr[row][col] = ' ';

					if (row + 1 < 38) {
						arr[row + 1][col] = '*';
					}
				}
			}
		}
	}

	void bulletsmov(int bullets[Max_Bullet][3], char arr[][maincol], int& enemyhealth, bool& enemydestroy, int& enemyshipcount,int &scorestar,int & lives,int&x) {
		for (int i = 0; i < Max_Bullet; i++) {
			if (bullets[i][2] == 1) {
				int row = bullets[i][0] - 1;
				int col = bullets[i][1];
				//if (arr[bullets[i][0]][bullets[i][1]] == '|') {
				arr[bullets[i][0]][bullets[i][1]] = ' ';
				//}
				if (row > 0) {
					if (arr[row][col] == '#') {
						bullets[i][2] = 0;
						arr[row][col] = ' ';
					}
					else if (arr[row][col] == '*') {
						bullets[i][2] = 0;
						scorestar += 10;
						arr[row][col] = ' ';
					}
					else  if (arr[row][col] == '$') {
						bullets[i][2] = 0;
						lives++;
						arr[row][col] = ' ';
					}
					else if (arr[row][col] == 'E' || arr[row][col] == 'B' || arr[row][col] == '=') {
						bullets[i][2] = 0; // Deactivate bullet
						enemyhealth--; // Decrease enemy health
						if (enemyhealth <= 0) {
							PlaySingleSound(L"1.wav");
							scorestar += 50;
							Sleep(500);
							arr[row][col] = ' ';
							enemydestroy = true;
							enemyshipcount++;
							enemyhealth = 3;
							if (!bosslevel) {
								x = rand() % 20 + 2;
							}
						}
					}
						else {
							bullets[i][0]--;
							arr[bullets[i][0]][bullets[i][1]] = '|';
						}
					}
					else {
						bullets[i][2] = 0;
					}
				}
			}
		}
	

	void movement(int& a, int& b, int& c, int& d, char ch) {
		 if ((ch == 'w' || ch == 'W' || ch == 72) && a > 28) {
			 a--;
		 }
		 else if ((ch == 'J' || ch == 'j')&&a>28) {
			 a = a - 2;
		 }
		else if ((ch == 'a' || ch == 'A' || ch == 75) && c > 1) {
			c--;
			d--;
			b--;
		}
		else if ((ch == 'd' || ch == 'D' || ch == 77) && d < 48) {
			c++;
			d++;
			b++;
		}
		else if ((ch == 's' || ch == 'S' || ch == 80) && a < 38) {
			a++;
		}
	}

	void map(char arr[][maincol], int& scorestar, int& lives,int & enemyshipcount,int & distance,string & name) {
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0 });
		setColor(4);
		cout << "Distance : " << distance << "m ";
		cout << "EnemyShip Destroy : " << enemyshipcount << ' ';
		cout << "Score : " << scorestar;
		cout << " Lives : " << lives << endl;
		for (int i = 0; i < mainrow; i++) {
			for (int j = 0; j < maincol; j++) {
				if (arr[i][j] == '^') setColor(10); // Bright Green for player ship body
				else if (arr[i][j] == '=') setColor(11); // Bright Blue for player ship wings
				else if (arr[i][j] == '|') setColor(14); // Bright Yellow for bullets
				else if (arr[i][j] == '$') setColor(11); // Cyan for crates
				else if (arr[i][j] == '*') setColor(15); // Bright White for stars
				else if (arr[i][j] == '#') setColor(8); // Dark Gray for asteroids
				else if (arr[i][j] == 'E') setColor(12); // Bright Red for enemy ships
				else setColor(1); // Dark Blue for borders
				cout << arr[i][j] ;
			}
			cout << endl;
		}
		if (distance >= 3000 || enemyshipcount >= 3&&!level&&!bosslevel) {
			
			system("cls");
			cout << "Level 1 completed \n";
			cout << "Get Ready For Level 2\n";
			PlaySingleSound(bullets);
			Sleep(2000);
			level = true;
			distance = 0;
			lives = 3;
			enemyshipcount = 0;
			 movestarThreshold = 20;
			  asteroidrate = 5;
			 enemyBulletThreshold = 3;
			  cratethresh = 20;

		}
		if (level&&!bosslevel) {
			
			if (distance >= 5000 || enemyshipcount >= 5) {
				system("cls");
				PlaySingleSound(bullets);
				cout << "You Win Ready For Boss \n";
				Sleep(2000);
				distance = 0;
				lives = 5;
				enemyshipcount = 0;
				enemyBulletThreshold = 2;
				cratethresh = 15;
				level = false;
				bosslevel = true;
				Boss();
			}
		}
		if (bosslevel) {
			if (distance >= 5000 || enemyshipcount >= 15) {
				system("cls");
				PlaySingleSound(L"7.wav");
				cout << "Congratulations! You destroy All Alien Ships\n";
				Sleep(2000);
				system("pause");
				exit(0);
			}
		
		}
		 if (lives <= 0) {
			ofstream outfile("Game.txt", ios::app);
			outfile << name << ' ' << scorestar << endl;
			outfile.close();
			system("cls");
			PlaySingleSound(L"4.wav");
			cout << "\t\t\t\tGame Over! " << endl;
			cout << "\t\t\t\tMoye Moye"<<endl<<endl;
			cout << "Press any key to Main Menu";
			_getch();
			reset();
			main();
		}
	}
	void Collision(int& a, int& b, char arr[][maincol], int& lives, int c, int d) {
		if (arr[a][b] == '#') {
			lives--;
			arr[a][b] = ' ';
		}
		else if (arr[a][c] == '#') {
			lives--;
			arr[a][c] = ' ';
		}
		else if (arr[a][d] == '#') {
			lives--;
			arr[a][d] = ' ';
		}
		else if (arr[a][b] == '$') {
			lives++;
			arr[a][b] = ' ';
		}
		else if (arr[a][c] == '$') {
			lives++;
			arr[a][c] = ' ';
		}
		else if (arr[a][d] == '$') {
			lives++;
			arr[a][d] = ' ';
		}

	}
	void Boss() {
		string name;
		system("cls");
		char arr[mainrow][maincol];
		for (int i = 0; i < mainrow; i++) {
			for (int j = 0; j < maincol; j++) {
				if (i == 0 || i == mainrow - 1 || j == 0 || j == maincol - 1) {
					arr[i][j] = '#';
				}

				else {
					arr[i][j] = ' ';
				}
			}
		}

		int distance = 0;
		time_t lastupdate = time(0);
		int a = 28, b = 15, c = 14, d = 16;
		int x = 10, y = 15,z=16,w=14, scorestar = 0, lives = 3;
		bool enemydestroy = true;
		int enemyhealth = 3, enemyshipcount = 0;
		bool enemymov = true, bulletmov = false;
		char ch;
		int bullets[Max_Bullet][3];

		int enemyBullets[EnemyBullets][3];
		int enemyBulletCounter = 0;

		int cratemov = 0;

		for (int i = 0; i < EnemyBullets; i++) {
			enemyBullets[i][2] = 0;
		}
		for (int i = 0; i < Max_Bullet; i++) {
			bullets[i][2] = 0;
		}

		while (1) {
			if (_kbhit()) {
				ch = _getch();
				arr[a][b] = ' ';
				arr[a][c] = ' ';
				arr[a][d] = ' ';
				speed(arr, a, b, c, d, ch);
				movement(a, b, c, d, ch);

				arr[a][b] = '^';
				arr[a][c] = '=';
				arr[a][d] = '=';
				if (ch == ' ') {
				
					for (int i = 0; i < Max_Bullet; i++) {
						if (bullets[i][2] == 0) {
							bullets[i][0] = a - 1;
							bullets[i][1] = b;
							bullets[i][2] = 1;
							arr[bullets[i][0]][bullets[i][1]] = '|';
							bulletmov = true;
							break;
						}
					}
				}
				else if (ch == 'B' || ch == 'b') {
					for (int i = 0; i < Max_Bullet; i++) {
						if (bullets[i][2] == 0) {
							bullets[i][0] = a - 1;
							bullets[i][1] = b;
							bullets[i][2] = 1;
							arr[bullets[i][0]][bullets[i][1]] = '|';
							break;
						}
					}
				}
			}
			time_t currentime = time(0);
			if (currentime - lastupdate >= 1) {
				distance += 16;
				lastupdate = currentime;
			}
			if (cratemov >= cratethresh) {
				cratesgenerate(arr);
				cratemov = 0;
			}
			else {
				cratemov++;
			}
			movcrates(arr);
			if (enemyBulletCounter >= enemyBulletThreshold) {
				for (int i = 0; i < EnemyBullets; i++) {
					if (enemyBullets[i][2] == 0) {
						enemyBullets[i][0] = x + 1;
						enemyBullets[i][1] = y;
						enemyBullets[i][2] = 1;
						arr[x + 1][y] = '|';
						break;
					}
				}
				arr[x][y] = ' ';
				arr[x][z] = ' ';
				arr[x][w] = ' ';
				if (enemydestroy) {
					Bossmov(x, y, enemymov,w,z);
					arr[x][w] = '=';
					arr[x][y] = 'B';
					arr[x][z] = '=';
				}
				enemyBulletCounter = 0;
			}
			else {
				enemyBulletCounter++;
				if (enemydestroy) {
					enemyBulletMovement(enemyBullets, arr, lives, a, b, c, d);
				}
			}



			static int bulletMoveCounter = 0;
			const int bulletMoveThreshold = 1;
			if (bulletmov) {
				if (bulletMoveCounter >= bulletMoveThreshold) {
					bulletsmov(bullets, arr, enemyhealth, enemydestroy, enemyshipcount, scorestar, lives,x);
					bulletMoveCounter = 0;
				}
				else {
					bulletMoveCounter++;
					bulletsmov(bullets, arr, enemyhealth, enemydestroy, enemyshipcount, scorestar, lives,x);
				}
			}
			Collision(a, b, arr, lives, c, d);
			map(arr, scorestar, lives, enemyshipcount, distance,name);
		}
	}
	void Bossmov(int& x, int& y, bool& enemymov,int&w,int&z) {

		if (z < maincol - 2 && enemymov) {
			y++;
			w++;
			z++;
		}
		else {
			enemymov = false;
			if (y > 2 && enemymov == false) {
				y--;
				z--;
				w--;
			}
			else
				enemymov = true;
		}
	}
	void newgame() {
		PlaySingleSound(L"9.wav");
		string name;
		cout << "\t\t\t\tEnter Your Name : ";
		cin >> name;
		cout << "\t\t\t\t\t\tLevel 1";
		PlaySingleSound(L"a.wav");
		Sleep(1000);
		system("cls");
			char arr[mainrow][maincol];
			for (int i = 0; i < mainrow; i++) {
				for (int j = 0; j < maincol; j++) {
					if (i == 0 || i == mainrow - 1 || j == 0 || j == maincol - 1) {
						arr[i][j] = '#';
					}

					else {
						arr[i][j] = ' ';
					}
				}
			}
			int distance = 0;
			time_t lastupdate = time(0);
			int a = 28, b = 15, c = 14, d = 16;
			int x = 10, y = 15, scorestar = 0, lives = 3;
			bool enemydestroy = true;
			int enemyhealth = 3, enemyshipcount = 0;
			bool enemymov = true, bulletmov = false;
			int moveAsteroidCounter = 0;
			 int moveAsteroidThreshold = 5;
			char ch;
			int bullets[Max_Bullet][3];
			int movestarCounter = 0;
			 
			int asteroidspawn = 0;
		
			int enemyBullets[EnemyBullets][3];
			 int enemyBulletCounter = 0;
			 
			int cratemov = 0;
		
			for (int i = 0; i < EnemyBullets; i++) {
				enemyBullets[i][2] = 0;
			}
			for (int i = 0; i < Max_Bullet; i++) {
				bullets[i][2] = 0;
			}

			while (1) {
				if (_kbhit()) {
					ch = _getch();
					arr[a][b] = ' ';
					arr[a][c] = ' ';
					arr[a][d] = ' ';
					speed(arr, a, b, c, d, ch);
					movement(a, b, c, d, ch);

					arr[a][b] = '^';
					arr[a][c] = '=';
					arr[a][d] = '=';
					if (ch == ' ') {
						for (int i = 0; i < Max_Bullet; i++) {
							if (bullets[i][2] == 0) {
								bullets[i][0] = a - 1;
								bullets[i][1] = b;
								bullets[i][2] = 1;
								arr[bullets[i][0]][bullets[i][1]] = '|';
								bulletmov = true;
								break;
							}
						}
					}
					else if (ch == 'B' || ch == 'b') {
						for (int i = 0; i < Max_Bullet; i++) {
							if (bullets[i][2] == 0) {
								bullets[i][0] = a - 1;
								bullets[i][1] = b;
								bullets[i][2] = 1;
								arr[bullets[i][0]][bullets[i][1]] = '|';
								break;
							}
						}
					}
				}
				time_t currentime = time(0);
				if (currentime - lastupdate >= 1) {
					distance += 16;
					lastupdate = currentime;
				}
				if (cratemov >= cratethresh) {
					cratesgenerate(arr);
					cratemov = 0;
				}
				else {
					cratemov++;
				}
				movcrates(arr);
				if (enemyBulletCounter >= enemyBulletThreshold) {
					for (int i = 0; i < EnemyBullets; i++) {
						if (enemyBullets[i][2] == 0) {
							enemyBullets[i][0] = x + 1;
							enemyBullets[i][1] = y;
							enemyBullets[i][2] = 1;
							arr[x + 1][y] = '|';
							break;
						}
					}
					arr[x][y] = ' ';
					if (enemydestroy) {
						enemyship(x, y, enemymov);
						arr[x][y] = 'E';
					}
					enemyBulletCounter = 0;
				}
				else {
					enemyBulletCounter++;
					if (enemydestroy) {
						enemyBulletMovement(enemyBullets, arr, lives, a, b, c, d);
					}
				}


				static int bulletMoveCounter = 0;
				const int bulletMoveThreshold = 1;
				if (bulletmov) {
					if (bulletMoveCounter >= bulletMoveThreshold) {
						bulletsmov(bullets, arr, enemyhealth, enemydestroy, enemyshipcount,scorestar,lives,x);
						bulletMoveCounter = 0;
					}
					else {
						bulletMoveCounter++;
						bulletsmov(bullets, arr, enemyhealth, enemydestroy, enemyshipcount,scorestar,lives,x);
					}
				}
				/* bulletsmov(bullets, arr);*/
				if (movestarCounter >= movestarThreshold) {
					stars(arr);
					movestarCounter = 0;
				}
				else {
					movestarCounter++;
				}
				if (asteroidspawn >= asteroidrate) {
					asteriods(arr);
					asteroidspawn = 0;
				}
				else {
					asteroidspawn++;
				}

				if (moveAsteroidCounter >= moveAsteroidThreshold) {
					movastars(arr, scorestar, a, b, c, d);
					movasteroids(arr);
					moveAsteroidCounter = 0;
				}
				else {
					moveAsteroidCounter++;
				}
				Collision(a, b, arr, lives, c, d);
				map(arr, scorestar, lives, enemyshipcount, distance,name);
			}
		
	}
	void instruction() {
		cout << "\t\t\t\t========================================================\n";
		cout << "\t\t\t\t\t\t\tINSTRUCTIONS\n";
		cout << "\t\t\t\t========================================================\n";
		cout << "\t\t\t\t\t1.Use Arrow to Move Spaceship\n";
		cout << "\t\t\t\t\t2.Press Spacebar To shoot Lasers\n";
		cout << "\t\t\t\t\t3.Press J to jump over Ostacles\n";
		cout << "\t\t\t\t\t4.Press B to boost the speed of Lasers\n";
		cout << "\t\t\t\t\t5.Avoid Asteroids and EnemyShips to Survive\n";
		cout << "\t\t\t\t\t6.Collect Stars and Crates for Points and Powerups\n";
		cout<<"\n\n\n";
		cout << "\t\t\t\t\t\t Press any key to main Menu\n";
	}
	void Highscores() {
		string name;
		int scorestar;
		int count = 0;
		ifstream infile("Game.txt");
		cout << "\t\t\t\t========================================================\n";
		cout << "\t\t\t\t\t\t\tHIGHSCORES\n";
		cout << "\t\t\t\t========================================================\n";
		for (int i = 0; i < 10; i++) {
			while (infile >> name >> scorestar) {
				cout << "\t\t\t\t\t" << name << "   " << scorestar << endl;
			}
		}
	}

int main() {
	PlaySingleSound(start);
	while (1) {
		system("cls");
		cout << "\t\t\t\t+++++++++++++++" << " ALIEN WARE GAME " << "+++++++++++++++\n";
		cout << "\t\t\t\t1.Start Game If You Have Stamina To Survive\n";
		cout << "\t\t\t\t2.Instructions\n";
		cout << "\t\t\t\t3.Highscores\n";
		cout << "\t\t\t\t4.Exit\n";

		int choice;
		cin >> choice;
		switch (choice) {
		case 1:
			system("cls");
			newgame();
			break;
		case 2:
			system("cls");
			instruction();
			_getch();
			break;
		case 3:
			system("cls");
			Highscores();
			_getch();
			break;
		case 4:
			exit(0);
			break;
		}
	
	}
	return 0;
}