//#include <windows.h>
//#include <conio.h>
//#include <ctime>
//#include <iostream>
//#include <mmsystem.h>
//#include <string>
//#include <cstdlib>
//using namespace std;
//
//const int Max_Bullet = 50;
//
//// Function to handle enemy ship movement
//void enemyship(int& x, int& y, bool& enemymov) {
//    if (y < 28 && enemymov) {
//        y++;
//    }
//    else {
//        enemymov = false;
//        if (y > 2 && !enemymov) {
//            y--;
//        }
//        else {
//            enemymov = true;
//        }
//    }
//}
//
//// Function to spawn asteroids
//void asteriods(char arr[][30]) {
//    srand(time(NULL));
//    int i = rand() % 20 + 2;
//    int j = rand() % 26 + 2;
//    arr[i][j] = '#';
//}
//
//// Function to move asteroids down
//void movasteroids(char arr[][30]) {
//    for (int x = 38; x >= 2; x--) {
//        for (int y = 2; y < 28; y++) {
//            if (arr[x][y] == '#') {
//                arr[x][y] = ' ';
//                if (x + 1 < 39) {
//                    arr[x + 1][y] = '#';
//                }
//            }
//        }
//    }
//}
//
//// Function to spawn stars
//void stars(char arr[][30]) {
//    int i = rand() % 20 + 2;
//    int j = rand() % 26 + 2;
//    arr[i][j] = '*';
//}
//
//// Function to move stars down and handle scoring
//void movastars(char arr[][30], int& scorestar, int a, int b, int c, int d) {
//    for (int row = 39; row >= 2; row--) {
//        for (int col = 2; col < 28; col++) {
//            if (arr[row][col] == '*') {
//                if (row + 1 == a && col == b) {
//                    scorestar++;
//                    arr[row][col] = ' ';
//                    return;
//                }
//                arr[row][col] = ' ';
//                if (row + 1 < 39) {
//                    arr[row + 1][col] = '*';
//                }
//            }
//        }
//    }
//}
//
//// Function to move bullets upwards
//void bulletsmov(int bullets[Max_Bullet][3], char arr[][30]) {
//    for (int i = 0; i < Max_Bullet; i++) {
//        if (bullets[i][2] == 1) {
//            arr[bullets[i][0]][bullets[i][1]] = ' ';
//            if (bullets[i][0] > 1) {
//                bullets[i][0]--;
//                arr[bullets[i][0]][bullets[i][1]] = '|';
//            }
//            else {
//                bullets[i][2] = 0;
//            }
//        }
//    }
//}
//
//// Function to handle player movement
//void movement(int& a, int& b, int& c, int& d, char ch) {
//    if ((ch == 'a' || ch == 'A' || ch == 75) && c > 1) {
//        c--;
//        d--;
//        b--;
//    }
//    else if ((ch == 'd' || ch == 'D' || ch == 77) && d < 28) {
//        c++;
//        d++;
//        b++;
//    }
//}
//
//// Function to render the game map
//void map(char arr[][30], int& scorestar, int& lives) {
//    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0 });
//    for (int i = 0; i < 40; i++) {
//        for (int j = 0; j < 30; j++) {
//            cout << arr[i][j] << " ";
//        }
//        cout << endl;
//    }
//    cout << "Score : " << scorestar << endl;
//    cout << "Lives : ";
//    for (int i = 0; i < lives; i++) {
//        cout << "\u2665 ";
//    }
//    cout << endl;
//}
//
//// Function to handle collision detection
//void checkCollision(int& a, int& b, char arr[][30], int& lives) {
//    if (arr[a][b] == '#' || arr[a][b] == 'E') {
//        lives--;
//        if (lives <= 0) {
//            cout << "Game Over! Final Score: " << lives << endl;
//            exit(0);
//        }
//    }
//}
//
//int main() {
//    char arr[40][30];
//    for (int i = 0; i < 40; i++) {
//        for (int j = 0; j < 30; j++) {
//            if (i == 0 || i == 39 || j == 0 || j == 29) {
//                arr[i][j] = '#';
//            }
//            else if (i == 30) {
//                arr[i][j] = '-';
//            }
//            else {
//                arr[i][j] = ' ';
//            }
//        }
//    }
//
//    int a = 28, b = 15, c = 14, d = 16;
//    int x = 10, y = 15, scorestar = 0, lives = 3;
//    bool enemymov = true;
//    int moveAsteroidCounter = 0;
//    const int moveAsteroidThreshold = 5;
//    char ch;
//    int bullets[Max_Bullet][3];
//    int movestarCounter = 0;
//    const int movestarThreshold = 50;
//    int asteroidspawn = 0;
//    const int asteroidrate = 10;
//
//    for (int i = 0; i < Max_Bullet; i++) {
//        bullets[i][2] = 0;
//    }
//
//    while (1) {
//        if (_kbhit()) {
//            ch = _getch();
//            arr[a][b] = ' ';
//            arr[a][c] = ' ';
//            arr[a][d] = ' ';
//            movement(a, b, c, d, ch);
//            arr[a][b] = '^';
//            arr[a][c] = '=';
//            arr[a][d] = '=';
//            if (ch == ' ') {
//                for (int i = 0; i < Max_Bullet; i++) {
//                    if (bullets[i][2] == 0) {
//                        bullets[i][0] = a - 1;
//                        bullets[i][1] = b;
//                        bullets[i][2] = 1;
//                        arr[bullets[i][0]][bullets[i][1]] = '|';
//                        break;
//                    }
//                }
//            }
//        }
//
//        arr[x][y] = ' ';
//        enemyship(x, y, enemymov);
//        if (arr[x][y] != '#') {
//            arr[x][y] = 'E';
//        }
//        else {
//            arr[x][y] = '@';
//        }
//
//        bulletsmov(bullets, arr);
//
//        if (movestarCounter >= movestarThreshold) {
//            stars(arr);
//            movestarCounter = 0;
//        }
//        else {
//            movestarCounter++;
//        }
//
//        if (asteroidspawn >= asteroidrate) {
//            asteriods(arr);
//            asteroidspawn = 0;
//        }
//        else {
//            asteroidspawn++;
//        }
//
//        if (moveAsteroidCounter >= moveAsteroidThreshold) {
//            movastars(arr, scorestar, a, b, c, d);
//            movasteroids(arr);
//            moveAsteroidCounter = 0;
//        }
//        else {
//            moveAsteroidCounter++;
//        }
//
//        checkCollision(a, b, arr, lives);
//
//        map(arr, scorestar, lives);
//    }
//
//    return 0;
//}
