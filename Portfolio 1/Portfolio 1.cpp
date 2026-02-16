// Portfolio 1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <limits>
using namespace std;

// Declaring constants
const int ENEMY_HP = 20;
const int ENEMY_ATK = 7;
const int ENEMY_DEF = 3;

const int POT_HP = 10;
const int POT_ATK = 2;
const int POT_DEF = 2;



// Code for Input Validation And Reading Directions.
int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        int x;
        if (cin >> x) return x;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number.\n";
    }
}

int readIntInRange(const string& prompt, int lo, int hi) {
    while (true) {
        int x = readInt(prompt);
        if (x >= lo && x <= hi) return x;
        cout << "Invalid input. Enter a number from " << lo << " to " << hi << ".\n";
    }
}

string toLowerStr(string s) {
    for (char& ch : s) ch = (char)tolower((unsigned char)ch);
    return s;
}

// Directions required by rubric: Left/L Right/R Up/U Down/D
bool readDirection(int& dr, int& dc) {
    while (true) {
        cout << "Enter move (Left/L, Right/R, Up/U, Down/D): ";
        string s;
        cin >> s;
        s = toLowerStr(s);

        if (s == "left" || s == "l") { dr = 0;  dc = -1; return true; }
        if (s == "right" || s == "r") { dr = 0;  dc = 1;  return true; }
        if (s == "up" || s == "u") { dr = -1; dc = 0;  return true; }
        if (s == "down" || s == "d") { dr = 1;  dc = 0;  return true; }

        cout << "Invalid move. Try Left/L, Right/R, Up/U, Down/D.\n";
    }
}

// Player class to hold player stats and position
class Player {
public:
    int hp, atk, def, keys;
    int r, c;

    Player() : hp(30), atk(8), def(4), keys(0), r(0), c(0) {}
};

// Dungeon class to hold the grid and related functions
class Dungeon {
public:
    string name;
    vector<string> grid;

    Dungeon() {}
    Dungeon(const string& n, const vector<string>& g) : name(n), grid(g) {}

    int rows() const { return (int)grid.size(); }
    int cols() const { return rows() ? (int)grid[0].size() : 0; }

    void print(const Player& p) const {
        cout << "\n=== " << name << " ===\n";
        cout << "HP: " << p.hp << "  STR: " << p.atk << "  DEF: " << p.def
            << "  Keys: " << p.keys << "\n\n";

        // print board
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < cols(); j++) {
                if (i == p.r && j == p.c) cout << '@';
                else {
                    char ch = grid[i][j];
                    // Start should behave like floor during play
                    if (ch == 'S') cout << '.';
                    else cout << ch;
                }
            }
            cout << "\n";
        }
        cout << "\n";
    }

    bool findStart(Player& p) {
        for (int i = 0; i < rows(); i++) {
            for (int j = 0; j < cols(); j++) {
                if (grid[i][j] == 'S') {
                    p.r = i;
                    p.c = j;
                    return true;
                }
            }
        }
        return false;
    }

    // deterministic battle 
    bool fight(Player& p, string& msg) {
        int playerToEnemy = p.atk - ENEMY_DEF;
        int enemyToPlayer = ENEMY_ATK - p.def;

        if (playerToEnemy <= 0) {
            msg = "Battle: You cannot damage the enemy (your STR is too low).";
            p.hp = 0;
            return false;
        }

        // hits needed for player to defeat enemy
        int hits = (ENEMY_HP + playerToEnemy - 1) / playerToEnemy;

        // enemy hits back hits-1 times (player attacks first and last hit ends battle)
        int perHit = (enemyToPlayer > 0 ? enemyToPlayer : 0);
        int totalDmg = (hits - 1) * perHit;

        p.hp -= totalDmg;

        if (p.hp <= 0) {
            p.hp = 0;
            msg = "Battle: You were defeated and took " + to_string(totalDmg) + " damage.";
            return false;
        }

        msg = "Battle: You defeated the enemy and took " + to_string(totalDmg) + " damage.";
        return true;
    }

    void play() {
        Player p;
        if (!findStart(p)) {
            cout << "This dungeon has no Start (S). Returning to main menu.\n";
            return;
        }

        while (true) {
            print(p);

            int dr = 0, dc = 0;
            readDirection(dr, dc);

            int nr = p.r + dr;
            int nc = p.c + dc;

            // bounds check
            if (nr < 0 || nr >= rows() || nc < 0 || nc >= cols()) {
                cout << "Move failed: out of bounds.\n";
                continue;
            }

            char tile = grid[nr][nc];

            // wall
            if (tile == '#') {
                cout << "Move failed: wall.\n";
                continue;
            }

            // door
            if (tile == 'D') {
                if (p.keys <= 0) {
                    cout << "Move failed: locked door (you need a key).\n";
                    continue;
                }
                p.keys--;
                grid[nr][nc] = '.';
                cout << "You used 1 key to open the door. Keys left: " << p.keys << "\n";
                p.r = nr; p.c = nc;
                continue;
            }

            // key
            if (tile == 'K') {
                p.keys++;
                grid[nr][nc] = '.';
                cout << "You picked up a key. Keys: " << p.keys << "\n";
                p.r = nr; p.c = nc;
                continue;
            }

            // potions
            if (tile == 'H') {
                p.hp += POT_HP;
                grid[nr][nc] = '.';
                cout << "You drank a health potion. HP +" << POT_HP << ".\n";
                p.r = nr; p.c = nc;
                continue;
            }
            if (tile == 'A') {
                p.atk += POT_ATK;
                grid[nr][nc] = '.';
                cout << "You drank a strength potion. STR +" << POT_ATK << ".\n";
                p.r = nr; p.c = nc;
                continue;
            }
            if (tile == 'F') {
                p.def += POT_DEF;
                grid[nr][nc] = '.';
                cout << "You drank a defense potion. DEF +" << POT_DEF << ".\n";
                p.r = nr; p.c = nc;
                continue;
            }

            // enemy
            if (tile == 'E') {
                string battleMsg;
                bool won = fight(p, battleMsg);
                cout << battleMsg << "\n";

                if (!won) {
                    cout << "GAME OVER. Returning to main menu.\n";
                    return;
                }

                // remove enemy + move in
                grid[nr][nc] = '.';
                p.r = nr; p.c = nc;
                continue;
            }

            // goal
            if (tile == 'G') {
                cout << "You reached the goal! VICTORY. Returning to main menu.\n";
                return;
            }

            // empty or start
            cout << "You moved.\n";
            p.r = nr; p.c = nc;
        }
    }
};

// // Level editor functions
void printEditorGrid(const vector<string>& g) {
    int R = (int)g.size();
    int C = R ? (int)g[0].size() : 0;

    cout << "\n   ";
    for (int c = 1; c <= C; c++) cout << c % 10 << " ";
    cout << "\n";

    for (int r = 0; r < R; r++) {
        cout << (r + 1);
        if (r + 1 < 10) cout << "  ";
        else cout << " ";

        for (int c = 0; c < C; c++) {
            cout << g[r][c] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

char objectFromChoice(const string& choiceRaw, bool& ok) {
    ok = true;
    string s = toLowerStr(choiceRaw);

    // by number (1..10)
    if (s.size() == 1 && isdigit((unsigned char)s[0])) {
        int n = s[0] - '0';
        switch (n) {
        case 1: return '.';
        case 2: return '#';
        case 3: return 'S';
        case 4: return 'G';
        case 5: return 'K';
        case 6: return 'D';
        case 7: return 'E';
        case 8: return 'H';
        case 9: return 'A';
        case 0: /* could be 10 if typed "0" - not allowed */ break;
        }
    }
    if (s == "10") return 'F';

    // by name
    if (s == "empty" || s == "emptyspace" || s == "space") return '.';
    if (s == "wall" || s == "walls") return '#';
    if (s == "player" || s == "start" || s == "playerstart") return 'S';
    if (s == "goal") return 'G';
    if (s == "key" || s == "keys") return 'K';
    if (s == "door" || s == "lockeddoor") return 'D';
    if (s == "enemy" || s == "enemies") return 'E';
    if (s == "healthpotion" || s == "hp" || s == "health") return 'H';
    if (s == "strengthpotion" || s == "strength" || s == "atk" || s == "attack") return 'A';
    if (s == "defensepotion" || s == "defense" || s == "def") return 'F';

    ok = false;
    return '?';
}

Dungeon levelEditor() {
    int R = readIntInRange("Enter number of rows: ", 1, 50);
    int C = readIntInRange("Enter number of cols: ", 1, 50);

    vector<string> g(R, string(C, '.'));

    while (true) {
        printEditorGrid(g);
        cout << "Editor actions:\n";
        cout << "1) Add an object\n";
        cout << "2) Save dungeon\n";
        int action = readIntInRange("Choose: ", 1, 2);

        if (action == 2) break;

        cout << "\nObjects (type number OR name):\n";
        cout << "1) Empty Space\n";
        cout << "2) Walls\n";
        cout << "3) The Player (Start)\n";
        cout << "4) The Goal\n";
        cout << "5) Keys\n";
        cout << "6) Locked doors\n";
        cout << "7) Enemies\n";
        cout << "8) Health Potions\n";
        cout << "9) Strength Potions\n";
        cout << "10) Defense Potions\n";

        while (true) {
            cout << "Object choice: ";
            string choice;
            cin >> choice;

            bool ok;
            char sym = objectFromChoice(choice, ok);
            if (!ok) {
                cout << "Invalid object. Try number 1-10 or a valid name.\n";
                continue;
            }

            int rr = readIntInRange("Row (1..rows): ", 1, R) - 1;
            int cc = readIntInRange("Col (1..cols): ", 1, C) - 1;

            g[rr][cc] = sym;
            cout << "Placed.\n";
            break;
        }
    }

    cout << "Enter a name for this dungeon: ";
    string nm;
    cin >> nm;

    return Dungeon(nm, g);
}

// Main Menu
int main() {
    vector<Dungeon> dungeons;

    // Preloaded dungeon 1 
    dungeons.push_back(Dungeon("dungeon 1", {
        "########",
        "#S..K..#",
        "#..E.DG#",
        "########"
        }));

    // Preloaded dungeon 2 
    dungeons.push_back(Dungeon("dungeon 2", {
        "###########",
        "#S..E..K..#",
        "#..H..D..G#",
        "#..F..A...#",
        "###########"
        }));

    while (true) {
        cout << "\nWelcome to Magic Tower: Revenge of the Warlock Part VII\n\n";
        cout << "1) Enter a dungeon\n";
        cout << "2) Design a dungeon\n";
        cout << "3) Exit\n";

        int choice = readIntInRange("Select: ", 1, 3);

        if (choice == 3) {
            cout << "Goodbye!\n";
            return 0;
        }

        if (choice == 1) {
            cout << "\nDungeons:\n";
            for (int i = 0; i < (int)dungeons.size(); i++) {
                cout << (i + 1) << ") " << dungeons[i].name << "\n";
            }
            int pick = readIntInRange("Choose a dungeon number: ", 1, (int)dungeons.size());
            dungeons[pick - 1].play();
        }

        if (choice == 2) {
            Dungeon created = levelEditor();
            dungeons.push_back(created);
            cout << "Dungeon saved! It is now playable from the main menu.\n";
        }
    }
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
