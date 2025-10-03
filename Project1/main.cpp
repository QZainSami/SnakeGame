#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <cstring>

using namespace std;

int height = 25;
int width = 100;

int counter, counter2;
int gameover, gameover2;
int choice;
short fcount;

int lflag = 0, rflag = 0, uflag = 0, dflag = 0;
int lflag2 = 0, rflag2 = 0, uflag2 = 0, dflag2 = 0;

class SnakeGame {
public:
    struct node {
        int nx, ny;
        node* next;
        node* back;
        node(int x = 0, int y = 0) : nx(x), ny(y), next(nullptr), back(nullptr) {}
    };

    // player positions
    int x, y, fx, fy;
    int x2, y2;

    string playername, playername2;
    node* head;   // player1 body
    node* head2;  // player2 body (only used in multiplayer)

    SnakeGame() : head(nullptr), head2(nullptr) {
        srand((unsigned)time(nullptr));
    }

    // console helpers
    void gotoxy(int x, int y) {
        COORD pos = { (SHORT)x, (SHORT)y };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    }
    void textcolor(int k) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)k);
    }

    void drawBorder() {
        textcolor(10);
        for (int i = 0; i <= width; ++i) {
            gotoxy(i, 0); cout << '*';
            gotoxy(i, height); cout << '*';
        }
        for (int i = 0; i <= height; ++i) {
            gotoxy(0, i); cout << '*';
            gotoxy(width, i); cout << '*';
        }
    }

    void name_and_score() {
        gotoxy(width + 1, 0);
        textcolor(10);
        cout << "SCORE: " << counter * 100;
        if (choice == 2) {
            gotoxy(width + 1, 2);
            cout << "P2 SCORE: " << counter2 * 100;
            gotoxy(width + 1, 4);
            cout << "FRUITS LEFT: " << fcount;
        }
    }

    void clearAt(int gx, int gy) { gotoxy(gx, gy); cout << ' '; }

    // generate fruit (not on border)
    void generateFruit() {
        do { fx = rand() % width; } while (fx == 0 || fx == width);
        do { fy = rand() % height; } while (fy == 0 || fy == height);
    }

    void setupSingle() {
        counter = 0;
        gameover = 0;
        x = width / 2;
        y = height / 2;

        // create head node
        freeList(head);
        head = new node(x, y);

        generateFruit();
        resetFlags();
        drawBorder();
        name_and_score();
    }

    void setupMulti() {
        counter = counter2 = 0;
        gameover = gameover2 = 0;
        fcount = 25;

        x = width / 2;
        y = height / 2;
        x2 = width / 2 + 5;
        y2 = height / 2 + 5;

        freeList(head);
        freeList(head2);
        head = new node(x, y);
        head2 = new node(x2, y2);

        generateFruit();
        resetFlags();
        resetFlags2();
        drawBorder();
        name_and_score();
    }

    void freeList(node*& h) {
        while (h) {
            node* t = h->next;
            delete h;
            h = t;
        }
    }

    void drawList(node* h, int color, char ch) {
        textcolor(color);
        for (node* p = h; p != nullptr; p = p->next) {
            gotoxy(p->nx, p->ny);
            cout << ch;
        }
    }

    void eraseList(node* h) {
        for (node* p = h; p != nullptr; p = p->next) {
            gotoxy(p->nx, p->ny);
            cout << ' ';
        }
    }

    void drawAll() {
        drawList(head, 2, '@');
        if (choice == 2) drawList(head2, 5, '@');
        gotoxy(fx, fy);
        textcolor(10);
        cout << '*';
        Sleep(120);
        // after sleep we will erase previous positions before drawing updated ones
        eraseList(head);
        if (choice == 2) eraseList(head2);
        gotoxy(fx, fy);
        cout << '*';
    }

    void resetFlags() { uflag = dflag = lflag = rflag = 0; }
    void resetFlags2() { uflag2 = dflag2 = lflag2 = rflag2 = 0; }

    // input handling using kbhit/getch
    void handleInput() {
        if (!_kbhit()) return;
        int ch = _getch();
        if (ch == 0 || ch == 224) { // arrow and special keys prefix
            int c2 = _getch();
            switch (c2) {
            case 72: // up
                if (!dflag) { resetFlags(); uflag = 1; }
                break;
            case 80: // down
                if (!uflag) { resetFlags(); dflag = 1; }
                break;
            case 75: // left
                if (!rflag) { resetFlags(); lflag = 1; }
                break;
            case 77: // right
                if (!lflag) { resetFlags(); rflag = 1; }
                break;
            default: break;
            }
        }
        else { // normal keys
            switch (ch) {
            case 'w':
            case 'W':
                if (!dflag2) { resetFlags2(); uflag2 = 1; }
                break;
            case 's':
            case 'S':
                if (!uflag2) { resetFlags2(); dflag2 = 1; }
                break;
            case 'a':
            case 'A':
                if (!rflag2) { resetFlags2(); lflag2 = 1; }
                break;
            case 'd':
            case 'D':
                if (!lflag2) { resetFlags2(); rflag2 = 1; }
                break;
            default:
                break;
            }
        }
    }

    // move head positions based on flags
    void moveHeads() {
        if (uflag) y--;
        else if (dflag) y++;
        else if (lflag) x--;
        else if (rflag) x++;

        if (choice == 2) {
            if (uflag2) y2--;
            else if (dflag2) y2++;
            else if (lflag2) x2--;
            else if (rflag2) x2++;
        }
    }

    // append new node to tail (grows snake by 1)
    void appendNode(node*& h, int newx, int newy) {
        node* t = new node(newx, newy);
        if (!h) { h = t; return; }
        node* p = h;
        while (p->next) p = p->next;
        p->next = t;
        t->back = p;
    }

    // update body positions: shift positions (simulate movement)
    void updateBody(node* h, int newHeadX, int newHeadY) {
        if (!h) return;
        node* tail = h;
        while (tail->next) tail = tail->next;

        // move each node to previous node's position
        node* p = tail;
        while (p->back) {
            p->nx = p->back->nx;
            p->ny = p->back->ny;
            p = p->back;
        }
        // now set head coords
        h->nx = newHeadX;
        h->ny = newHeadY;
    }

    // check collisions for single-player (walls and self)
    void checkCollisionsSingle() {
        // walls ends game (original behaviour)
        if (x == 0 || x == width || y == 0 || y == height) {
            gameover = 1;
            return;
        }

        // self-collision
        node* p = head->next;
        while (p) {
            if (x == p->nx && y == p->ny) { gameover = 1; break; }
            p = p->next;
        }

        // fruit collision
        if (x == fx && y == fy) {
            appendNode(head, fx, fy); // grow
            generateFruit();
            counter++;
            name_and_score();
        }
    }

    // multiplayer collision logic
    void checkCollisionsMulti() {
        // wrap around instead of instant death (keeps game playable)
        /*if (x == width) x = 1;
        if (x == 0) x = width - 1;
        if (y == 0) y = height - 1;
        if (y == height) y = 1;

        if (x2 == width) x2 = 1;
        if (x2 == 0) x2 = width - 1;
        if (y2 == 0) y2 = height - 1;
        if (y2 == height) y2 = 1;*/

		// walls ends game (original behaviour)
		if (x == 0 || x == width || y == 0 || y == height) gameover = 1;
		if (x2 == 0 || x2 == width || y2 == 0 || y2 == height) gameover2 = 1;

        // check self collisions P1
        node* p = head->next;
        while (p) {
            if (x == p->nx && y == p->ny) { gameover = 1; break; }
            p = p->next;
        }
        // check self collisions P2
        p = head2->next;
        while (p) {
            if (x2 == p->nx && y2 == p->ny) { gameover2 = 1; break; }
            p = p->next;
        }

        // check inter-snake collision (head vs any node of other)
        node* q = head2;
        while (q) {
            if (x == q->nx && y == q->ny) { gameover = 1; break; }
            q = q->next;
        }
        q = head;
        while (q) {
            if (x2 == q->nx && y2 == q->ny) { gameover2 = 1; break; }
            q = q->next;
        }

        // fruit collisions
        if (x == fx && y == fy) {
            appendNode(head, fx, fy);
            counter++;
            if (--fcount <= 0) { gameover = gameover2 = 1; }
            generateFruit();
            name_and_score();
        }
        else if (x2 == fx && y2 == fy) {
            appendNode(head2, fx, fy);
            counter2++;
            if (--fcount <= 0) { gameover = gameover2 = 1; }
            generateFruit();
            name_and_score();
        }
    }

    // main game loops
    void gameSingleLoop() {
        welcomeSingle();
        char ch;
        do {
            system("cls");
            setupSingle();
            drawBorder();
            while (!gameover) {
                drawAll();
                handleInput();
                moveHeads();
                updateBody(head, x, y);
                checkCollisionsSingle();
            }
            ch = gameOverScreen();
        } while (ch == 'y' || ch == 'Y');
    }

    void gameMultiLoop() {
        welcomeMulti();
        char ch;
        do {
            system("cls");
            setupMulti();
            drawBorder();
            while (!gameover && !gameover2) {
                drawAll();
                handleInput();
                moveHeads();
                updateBody(head, x, y);
                updateBody(head2, x2, y2);
                checkCollisionsMulti();
            }
            ch = gameOverScreen();
        } while (ch == 'y' || ch == 'Y');
    }

    // UI / welcome / end screens
    void welcome() {
        textcolor(10);
        gotoxy(width / 2 - 16, height / 2 - 3);
        cout << "WELCOME TO SNAKE GAME";
        gotoxy(width / 2 - 16, height / 2 - 1);
        cout << "PRESS 1 FOR SINGLE PLAYER";
        gotoxy(width / 2 - 16, height / 2);
        cout << "PRESS 2 FOR MULTIPLAYER";
        gotoxy(width / 2 - 16, height / 2 + 2);
        cin >> choice;
        system("cls");
    }

    void welcomeSingle() {
        textcolor(10);
        gotoxy(width / 2 - 13, height / 2);
        cout << "Enter Your Name : ";
        cin >> playername;
    }

    void welcomeMulti() {
        textcolor(10);
        gotoxy(width / 2 - 18, height / 2 - 3);
        cout << "MULTIPLAYER MODE (P1: Arrow keys, P2: WASD)";
        gotoxy(width / 2 - 13, height / 2);
        cout << "PLAYER 1 NAME: ";
        cin >> playername;
        gotoxy(width / 2 - 13, height / 2 + 2);
        cout << "PLAYER 2 NAME: ";
        cin >> playername2;
    }

    char gameOverScreen() {
        char c;
        system("cls");
        textcolor(10);
        gotoxy(width / 2 - 5, height / 2 - 4);
        cout << "GAME OVER\n";
        gotoxy(width / 2 - 15, height / 2 - 2);
        cout << playername << " Scored: " << counter * 100;
        if (choice == 2) {
            gotoxy(width / 2 - 15, height / 2);
            cout << playername2 << " Scored: " << counter2 * 100;
            gotoxy(width / 2 - 15, height / 2 + 2);
            if (gameover && !gameover2) cout << playername << " has lost!";
            else if (!gameover && gameover2) cout << playername2 << " has lost!";
            else {
                // both ended or fcount ran out
                if (counter > counter2) cout << playername << " has WON!";
                else if (counter2 > counter) cout << playername2 << " has WON!";
                else cout << "It's a TIE!";
            }
        }
        gotoxy(width / 2 - 15, height / 2 + 4);
        cout << "Want To Play Again ? (Y/N) : ";
        cin >> c;
        return c;
    }

    ~SnakeGame() {
        freeList(head);
        freeList(head2);
    }
};

int main() {
    SnakeGame s;
    s.welcome();
    if (choice == 1) {
        s.gameSingleLoop();
    }
    else if (choice == 2) {
        s.gameMultiLoop();
    }
    else {
        cout << "Invalid choice\n";
    }
    return 0;
}
