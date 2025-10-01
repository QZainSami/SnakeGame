//#include <iostream>
//#include <conio.h>
//#include <windows.h>
//#include <cstdlib>
//#include <ctime>
//
//using namespace std;
//
//// Game constants
//const int WIDTH = 40;
//const int HEIGHT = 20;
//const int MAX_SNAKE_LENGTH = WIDTH * HEIGHT;
//
//// Direction enumeration
//enum Direction {
//    STOP = 0,
//    LEFT = 1,
//    RIGHT = 2,
//    UP = 3,
//    DOWN = 4
//};
//
//// Snake segment structure (using linked list concept)
//struct SnakeSegment {
//    int x, y;
//    SnakeSegment* next;
//
//    SnakeSegment(int posX, int posY) : x(posX), y(posY), next(nullptr) {}
//};
//
//// Game class
//class SnakeGame {
//private:
//    // Snake implementation using linked list
//    SnakeSegment* head;
//    SnakeSegment* tail;
//    int snakeLength;
//
//    // Game state
//    int fruitX, fruitY;
//    int score;
//    Direction dir;
//    bool gameOver;
//
//    // Game board (using 2D array instead of vector)
//    char board[HEIGHT][WIDTH];
//
//public:
//    // Constructor
//    SnakeGame() {
//        gameOver = false;
//        dir = STOP;
//        score = 0;
//        snakeLength = 1;
//
//        // Initialize snake head in center
//        head = new SnakeSegment(WIDTH / 2, HEIGHT / 2);
//        tail = head;
//
//        // Initialize random seed
//        srand(time(0));
//
//        // Generate first fruit
//        generateFruit();
//
//        // Initialize board
//        initializeBoard();
//    }
//
//    // Destructor to clean up linked list
//    ~SnakeGame() {
//        clearSnake();
//    }
//
//    // Initialize empty board
//    void initializeBoard() {
//        for (int i = 0; i < HEIGHT; i++) {
//            for (int j = 0; j < WIDTH; j++) {
//                if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
//                    board[i][j] = '#'; // Border
//                }
//                else {
//                    board[i][j] = ' '; // Empty space
//                }
//            }
//        }
//    }
//
//    // Generate fruit at random position
//    void generateFruit() {
//        do {
//            fruitX = rand() % (WIDTH - 2) + 1;
//            fruitY = rand() % (HEIGHT - 2) + 1;
//        } while (isSnakePosition(fruitX, fruitY));
//    }
//
//    // Check if position is occupied by snake
//    bool isSnakePosition(int x, int y) {
//        SnakeSegment* current = head;
//        while (current != nullptr) {
//            if (current->x == x && current->y == y) {
//                return true;
//            }
//            current = current->next;
//        }
//        return false;
//    }
//
//    // Clear snake linked list
//    void clearSnake() {
//        while (head != nullptr) {
//            SnakeSegment* temp = head;
//            head = head->next;
//            delete temp;
//        }
//        tail = nullptr;
//        snakeLength = 0;
//    }
//
//    // Add new segment to snake head
//    void addSegment(int x, int y) {
//        SnakeSegment* newSegment = new SnakeSegment(x, y);
//        newSegment->next = head;
//        head = newSegment;
//        snakeLength++;
//    }
//
//    // Remove tail segment
//    void removeTail() {
//        if (snakeLength <= 1) return;
//
//        SnakeSegment* current = head;
//        while (current->next != tail) {
//            current = current->next;
//        }
//        delete tail;
//        tail = current;
//        tail->next = nullptr;
//        snakeLength--;
//    }
//
//    // Handle user input
//    void input() {
//        if (_kbhit()) {
//            char key = _getch();
//            switch (key) {
//            case 'a':
//            case 'A':
//                if (dir != RIGHT) dir = LEFT;
//                break;
//            case 'd':
//            case 'D':
//                if (dir != LEFT) dir = RIGHT;
//                break;
//            case 'w':
//            case 'W':
//                if (dir != DOWN) dir = UP;
//                break;
//            case 's':
//            case 'S':
//                if (dir != UP) dir = DOWN;
//                break;
//            case 'x':
//            case 'X':
//                gameOver = true;
//                break;
//            }
//        }
//    }
//
//    // Game logic
//    void logic() {
//        // Calculate new head position
//        int newX = head->x;
//        int newY = head->y;
//
//        switch (dir) {
//        case LEFT:
//            newX--;
//            break;
//        case RIGHT:
//            newX++;
//            break;
//        case UP:
//            newY--;
//            break;
//        case DOWN:
//            newY++;
//            break;
//        default:
//            return; // No movement if STOP
//        }
//
//        // Check wall collision
//        if (newX <= 0 || newX >= WIDTH - 1 || newY <= 0 || newY >= HEIGHT - 1) {
//            gameOver = true;
//            return;
//        }
//
//        // Check self collision
//        if (isSnakePosition(newX, newY)) {
//            gameOver = true;
//            return;
//        }
//
//        // Add new head
//        addSegment(newX, newY);
//
//        // Check if fruit eaten
//        if (newX == fruitX && newY == fruitY) {
//            score += 10;
//            generateFruit();
//        }
//        else {
//            // Remove tail if no fruit eaten
//            removeTail();
//        }
//    }
//
//    // Update board with current game state
//    void updateBoard() {
//        // Clear previous snake positions
//        for (int i = 1; i < HEIGHT - 1; i++) {
//            for (int j = 1; j < WIDTH - 1; j++) {
//                board[i][j] = ' ';
//            }
//        }
//
//        // Place fruit
//        board[fruitY][fruitX] = 'F';
//
//        // Place snake
//        SnakeSegment* current = head;
//        bool isHead = true;
//        while (current != nullptr) {
//            if (isHead) {
//                board[current->y][current->x] = 'O'; // Head
//                isHead = false;
//            }
//            else {
//                board[current->y][current->x] = 'o'; // Body
//            }
//            current = current->next;
//        }
//    }
//
//    // Display game
//    void display() {
//        // Clear screen
//        system("cls");
//
//        // Update board
//        updateBoard();
//
//        // Display board
//        for (int i = 0; i < HEIGHT; i++) {
//            for (int j = 0; j < WIDTH; j++) {
//                cout << board[i][j];
//            }
//            cout << endl;
//        }
//
//        // Display score and length
//        cout << "Score: " << score << endl;
//        cout << "Snake Length: " << snakeLength << endl;
//        cout << "Controls: WASD to move, X to quit" << endl;
//    }
//
//    // Check if game is over
//    bool isGameOver() {
//        return gameOver;
//    }
//
//    // Get final score
//    int getFinalScore() {
//        return score;
//    }
//};
//
//// Main function
//int main() {
//    cout << "Welcome to Snake Game!" << endl;
//    cout << "Use WASD keys to control the snake" << endl;
//    cout << "Eat the fruit (F) to grow and gain points" << endl;
//    cout << "Avoid hitting walls and yourself!" << endl;
//    cout << "Press any key to start..." << endl;
//    _getch();
//
//    SnakeGame game;
//
//    // Game loop
//    while (!game.isGameOver()) {
//        game.display();
//        game.input();
//        game.logic();
//        Sleep(150); // Control game speed
//    }
//
//    // Game over screen
//    system("cls");
//    cout << "==================" << endl;
//    cout << "   GAME OVER!" << endl;
//    cout << "==================" << endl;
//    cout << "Final Score: " << game.getFinalScore() << endl;
//    cout << "Thanks for playing!" << endl;
//    cout << "Press any key to exit..." << endl;
//    _getch();
//
//    return 0;
//}