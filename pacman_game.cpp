#include <iostream>
#include <conio.h>
#include <ctime>
#include <vector>
#include <map>
#include <fstream>
#include <windows.h>
#include <string>
#include <algorithm>
using namespace std;

struct Player {
    string name;
    string username;
    string password;
    int score;
};

vector<Player> users;
map<string, int> scoreMap;

// Original Pac-Man Style Maze (simple and classic)
vector<string> maze = {
"###############################################################################",
"#                                                                             #",
"#                                                                             #",
"# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . #",
"# . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### .   #",
"# . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . #",
"# . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### .   #",
"# . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . #",
"# . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### .   #",
"# . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . #",
"# . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### .   #",
"# . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # . #   # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # . # .   #",
"# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . #",
"# . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### . ##### .   #",
"#                                                                             #",
"#                                                                             #",
"#                                                                             #",
"###############################################################################"
};

int HEIGHT = maze.size();
int WIDTH = maze[0].size();
int pacmanX = 1, pacmanY = 1;
int scoreGlobal = 0;
int highScore = 0;
string highScoreName = "";
vector<pair<int, int>> ghosts;
string pacmanName = "Pac-Man";
Player currentUser = {"Guest", "guest", "", 0};

// For optimized drawing - store previous positions
int lastPacmanX = -1, lastPacmanY = -1;
vector<pair<int, int>> lastGhosts;

void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void setCursorPosition(int x, int y) {
    COORD coord = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

// ---------------- File IO ----------------
void loadUsers() {
    users.clear();
    scoreMap.clear();
    ifstream fin("users.txt");
    if (!fin.is_open()) return;
    Player p;
    while (fin >> p.name >> p.username >> p.password >> p.score) {
        users.push_back(p);
        scoreMap[p.username] = p.score;
    }
    fin.close();
}

void saveUsers() {
    ofstream fout("users.txt");
    if (!fout.is_open()) return;
    for (auto &u : users) {
        fout << u.name << " " << u.username << " " << u.password << " " << u.score << '\n';
    }
    fout.close();
}

void loadHighScore() {
    ifstream fin("highscore.txt");
    if (!fin.is_open()) return;
    fin >> highScore;
    fin.ignore();
    getline(fin, highScoreName);
    fin.close();
}

void saveHighScore() {
    if (scoreGlobal > highScore) {
        highScore = scoreGlobal;
        highScoreName = pacmanName;
        ofstream fout("highscore.txt");
        if (!fout.is_open()) return;
        fout << scoreGlobal << '\n' << pacmanName << '\n';
        fout.close();
    }
}

// ---------------- Menu Helpers ----------------
Player makeBackMarker() {
    return {"BACK", "back", "", 0};
}

bool isBackMarker(const Player &p) {
    return p.name == "BACK" && p.username == "back";
}

Player signUp() {
    while (true) {
        system("cls");
        cout << "----- SIGN UP -----\n";
        Player p;
        cout << "Enter your display name: ";
        cin >> p.name;
        cout << "Choose a username: ";
        cin >> p.username;

        bool taken = false;
        for (auto &u : users) if (u.username == p.username) { taken = true; break; }

        if (taken) {
            cout << "Username already taken.\n1) Retry\n2) Back\nChoose: ";
            int opt; cin >> opt;
            if (opt == 1) continue;
            else return makeBackMarker();
        }

        cout << "Choose a password: ";
        cin >> p.password;
        p.score = 0;
        users.push_back(p);
        scoreMap[p.username] = 0;
        saveUsers();
        cout << "Sign up successful!\n";
        Sleep(700);
        return p;
    }
}

Player login() {
    while (true) {
        system("cls");
        cout << "----- LOGIN -----\n";
        string uname, pass;
        cout << "Username: "; cin >> uname;
        cout << "Password: "; cin >> pass;

        for (auto &u : users) {
            if (u.username == uname && u.password == pass) {
                cout << "Welcome back, " << u.name << "!\n";
                Sleep(700);
                return u;
            }
        }

        cout << "Wrong credentials.\n1) Retry\n2) Back\nChoose: ";
        int opt; cin >> opt;
        if (opt == 1) continue;
        else return makeBackMarker();
    }
}

Player userMenu() {
    loadUsers();
    loadHighScore();
    while (true) {
        system("cls");
        setColor(5);
       cout << "\n\n\n\n\n\n";
    cout << "___________    ____   _____ _____    ____      _________    _____   ____  " << endl;
    cout << "\\____ \\__  \\ _/ ___\\ /     \\\\__  \\  /    \\    / ___\\__  \\  /     \\_/ __ \\ " << endl;
    cout << "|  |_> > __ \\\\  \\___|  Y Y  \\/ __ \\|   |  \\  / /_/  > __ \\|  Y Y  \\  ___/ " << endl;
    cout << "|   __(____  /\\___  >__|_|  (____  /___|  /  \\___  (____  /__|_|  /\\___  >" << endl;
    cout << "|__|       \\/     \\/      \\/     \\/     \\/  /_____/     \\/      \\/     \\/ " << endl;
    cout << "\n\n";
        setColor(11);
        cout << "1. Login\n2. Sign Up\n3. Play as Guest\n4. Exit\nChoose: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                Player p = login();
                if (!isBackMarker(p)) return p;
                break;
            }
            case 2: {
                Player p = signUp();
                if (!isBackMarker(p)) return p;
                break;
            }
            case 3: return {"Guest", "guest", "", 0};
            case 4: return {"EXIT", "exit", "", 0};
        }
    }
}

// ---------------- Game Logic ----------------
bool isValidMove(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] != '#';
}

void initializeGhosts(int n) {
    ghosts.clear();
    srand((unsigned)time(nullptr));
    for (int i = 0; i < n; ++i) {
        int gx, gy;
        do {
            gx = rand() % (WIDTH - 2) + 1;
            gy = rand() % (HEIGHT - 2) + 1;
        } while (!isValidMove(gx, gy) || (gx == pacmanX && gy == pacmanY));
        ghosts.push_back({gx, gy});
    }
    lastGhosts = ghosts;
}

void moveGhosts() {
    for (auto &g : ghosts) {
        int dir = rand() % 4;
        int dx = (dir == 2) ? -1 : (dir == 3) ? 1 : 0;
        int dy = (dir == 0) ? -1 : (dir == 1) ? 1 : 0;

        int nx = g.first + dx, ny = g.second + dy;
        if (isValidMove(nx, ny)) {
            g.first = nx;
            g.second = ny;
        }
    }
}

bool checkCollision() {
    for (auto &g : ghosts)
        if (g.first == pacmanX && g.second == pacmanY)
            return true;
    return false;
}

void updatePacmanPosition(int dx, int dy) {
    int nx = pacmanX + dx, ny = pacmanY + dy;
    if (isValidMove(nx, ny)) {
        if (maze[ny][nx] == ' ') {
            scoreGlobal += 10;
            maze[ny][nx] = '.'; // Mark as collected
        }
        pacmanX = nx;
        pacmanY = ny;
    }
}

// ---------------- Optimized Drawing (No Blink) ----------------
void drawInitialMaze() {
    system("cls");

    // Draw header
    setColor(11);

    cout << "=== Welcome to PAC-MAN GAME ===\n";
    setColor(7);
    cout << "Score: " << scoreGlobal << " | High Score: " << highScore << "\n";
    cout << "Player: " << pacmanName << "\n\n";

    // Draw complete maze first time
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (maze[i][j] == '#') {
                setColor(9); // Blue walls
                cout << '#';
            } else if (maze[i][j] == ' ') {
                setColor(2); // Green dots
                cout << '.';
            } else {
                setColor(7); // White for collected
                cout << ' ';
            }
        }
        cout << '\n';
    }

    // Draw initial characters
    setColor(6);
    setCursorPosition(pacmanX, pacmanY + 4); // +4 for header offset
    cout << 'C';

    setColor(12);
    for (auto &g : ghosts) {
        setCursorPosition(g.first, g.second + 4);
        cout << 'G';
    }

    // Draw controls
    setCursorPosition(0, HEIGHT + 5);
    setColor(7);
    cout << "Controls: Arrow Keys | Q: Quit | B: Menu\n";

    lastPacmanX = pacmanX;
    lastPacmanY = pacmanY;
    lastGhosts = ghosts;
}

void updateDisplay() {
    // Clear only the changed positions (No system("cls") - this prevents blinking)

    // Clear old Pac-Man position
    if (lastPacmanX != -1 && lastPacmanY != -1) {
        setCursorPosition(lastPacmanX, lastPacmanY + 4);
        if (maze[lastPacmanY][lastPacmanX] == '#') {
            setColor(9);
            cout << '#';
        } else if (maze[lastPacmanY][lastPacmanX] == ' ') {
            setColor(2);
            cout << '.';
        } else {
            setColor(7);
            cout << ' ';
        }
    }

    // Clear old ghost positions
    for (auto &g : lastGhosts) {
        setCursorPosition(g.first, g.second + 4);
        if (maze[g.second][g.first] == '#') {
            setColor(9);
            cout << '#';
        } else if (maze[g.second][g.first] == ' ') {
            setColor(2);
            cout << '.';
        } else {
            setColor(7);
            cout << ' ';
        }
    }

    // Draw new Pac-Man
    setColor(14);
    setCursorPosition(pacmanX, pacmanY + 4);
    cout << 'C';

    // Draw new ghosts
    setColor(12);
    for (auto &g : ghosts) {
        setCursorPosition(g.first, g.second + 4);
        cout << 'G';
    }

    // Update score without moving cursor too much
    setCursorPosition(7, 1);
    setColor(7);
    cout << scoreGlobal << "        "; // Clear previous score

    // Save current positions
    lastPacmanX = pacmanX;
    lastPacmanY = pacmanY;
    lastGhosts = ghosts;
}

// ---------------- Screens ----------------
void showWelcomeTitle() {
    system("cls");
    setColor(5);
    cout << "\n\n\n\n\n\n";
    cout << "___________    ____   _____ _____    ____      _________    _____   ____  " << endl;
    cout << "\\____ \\__  \\ _/ ___\\ /     \\\\__  \\  /    \\    / ___\\__  \\  /     \\_/ __ \\ " << endl;
    cout << "|  |_> > __ \\\\  \\___|  Y Y  \\/ __ \\|   |  \\  / /_/  > __ \\|  Y Y  \\  ___/ " << endl;
    cout << "|   __(____  /\\___  >__|_|  (____  /___|  /  \\___  (____  /__|_|  /\\___  >" << endl;
    cout << "|__|       \\/     \\/      \\/     \\/     \\/  /_____/     \\/      \\/     \\/ " << endl;
    cout << "\n\n";
    setColor(11);
    cout << "      Press any key to continue or B to go back\n\n";
    setColor(7);
}

bool displayInstructions() {
    system("cls");
    setColor(11);
    cout << "\n=============== INSTRUCTIONS ===============\n\n";
    setColor(7);
    cout << "ARROW KEYS:\n";
    cout << "  (Up Arrow)    - Move Up\n";
    cout << "  (Down Arrow)  - Move Down\n";
    cout << "  (Left Arrow)  - Move Left\n";
    cout << "  (Right Arrow) - Move Right\n\n";
    cout << "OTHER CONTROLS:\n";
    cout << "  Q - Quit Game\n";
    cout << "  B - Back to Menu\n\n";
    cout << "GAME RULES:\n";
    cout << "- Collect dots (.) for 10 points each\n";
    cout << "- Avoid ghosts (G)\n";
    cout << "- Try to collect all dots!\n\n";
    setColor(11);
    cout << "Press any key to start... \n";
    int ch = _getch();
    return (ch != 'b' && ch != 'B');
}

bool gameOverScreen() {
    system("cls");
    setColor(5);
    cout << "\n\n    #########################################\n";
    cout << "    #              GAME OVER               #\n";
    cout << "    #########################################\n\n";
    setColor(11);
    cout << "Final Score: " << scoreGlobal << "\n";
    cout << "High Score: " << highScore << " by " << highScoreName << "\n\n";

    if (scoreGlobal > highScore) {
        setColor(11);
        cout << " NEW HIGH SCORE! CONGRATULATIONS! \n\n";
        setColor(7);
    }

    cout << "1. Play Again\n";
    cout << "2. Back to Menu\n";
    cout << "Choose: ";

    int choice;
    while (true) {
        if (cin >> choice) {
            if (choice == 1) {
                return true; // Play again
            } else if (choice == 2) {
                return false; // Back to menu
            } else {
                cout << "Invalid choice. Try again: ";
                continue;
            }
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

// ---------------- Main Game ----------------
bool playGame() {
    pacmanX = 1; pacmanY = 1;
    scoreGlobal = 0;

    // Reset maze dots
    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            if (maze[i][j] == '.') maze[i][j] = ' ';

    initializeGhosts(4);
    drawInitialMaze();

    bool running = true;
    while (running) {
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                ch = _getch();
                switch (ch) {
                    case 72: updatePacmanPosition(0, -1); break; // up
                    case 80: updatePacmanPosition(0, 1); break;  // down
                    case 75: updatePacmanPosition(-1, 0); break; // left
                    case 77: updatePacmanPosition(1, 0); break;  // right
                }
            } else {
                if (ch == 'q' || ch == 'Q') {
                    running = false;
                    return false; // Quit to menu
                }
                if (ch == 'b' || ch == 'B') {
                    return false; // Back to menu
                }
            }

            moveGhosts();
            updateDisplay(); // Optimized update - no full screen redraw

            if (checkCollision()) {
                return gameOverScreen(); // Returns true if play again, false if back to menu
            }
        }
        Sleep(100);
    }
    return false;
}

// ---------------- Main ----------------
int main() {
    hideCursor();
    system("mode con: cols=80 lines=40"); // Proper size for large maze

    while (true) {
        Player user = userMenu();
        if (user.username == "exit") {
            cout << "Goodbye!\n";
            break;
        }
        if (isBackMarker(user)) continue;

        currentUser = user;
        pacmanName = currentUser.name;
        loadHighScore();

        showWelcomeTitle();
        int ch = _getch();
        if (ch == 'b' || ch == 'B') continue;

        if (!displayInstructions()) continue;

        bool playAgain = true;
        while (playAgain) {
            playAgain = playGame();

            // Save scores after each game
            if (currentUser.username != "guest") {
                if (scoreGlobal > scoreMap[currentUser.username]) {
                    scoreMap[currentUser.username] = scoreGlobal;
                    for (auto &u : users) {
                        if (u.username == currentUser.username) {
                            u.score = scoreGlobal;
                            break;
                        }
                    }
                    saveUsers();
                }
            }
            saveHighScore();
        }
    }

    return 0;
}