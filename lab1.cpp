#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

const int GRID_SIZE = 10;
const int MAX_LEVEL = 10; 

struct Point {
    int r, c; 
    bool operator==(const Point& other) const {
        return r == other.r && c == other.c;
    }
};

class Game {
private:
    Point frodo;
    Point exitPoint;
    vector<Point> riders;
    int level;
    bool ringUsedThisLevel;
    int ringActiveMoves; 

public:
    Game() {
        srand(time(0));
        level = 1;
        initLevel();
    }

    void initLevel() {
        frodo = {0, 0}; 
        exitPoint = {GRID_SIZE - 1, GRID_SIZE - 1}; 
        ringUsedThisLevel = false;
        ringActiveMoves = 0;
        riders.clear();

        int numRiders = 3 * level;
        for (int i = 0; i < numRiders; i++) {
            Point r;
            bool overlap;
            do {
                overlap = false;
                r.r = rand() % GRID_SIZE;
                r.c = rand() % GRID_SIZE;
                
                if ((r == frodo) || (r == exitPoint) || (max(abs(r.r - frodo.r), abs(r.c - frodo.c)) <= 1)) {
                    overlap = true;
                }
                
                for (const auto& existing_rider : riders) {
                    if (r == existing_rider) {
                        overlap = true;
                        break;
                    }
                }
            } while (overlap); 
            
            riders.push_back(r);
        }
    }

    void drawBoard() {
        #ifdef _WIN32
            system("cls"); 
        #else
            system("clear"); 
        #endif

        cout << "==================================================\n";
        cout << "FRODO & THE LORD OF THE RINGS GAME\n";
        cout << "==================================================\n";
        cout << "Controls:\n";
        cout << "7 8 9\n";
        cout << "4   6 -> Use Numpad to move\n";
        cout << "1 2 3\n";
        cout << "Press '5' to use The Ring (once per level)\n";
        cout << "==================================================\n";
        cout << "Level " << level << " | Enemies: " << (3 * level) << " | Ring: ";
        if (ringActiveMoves > 0) {
            cout << "Active (" << ringActiveMoves << " moves left)\n";
        } else if (ringUsedThisLevel) {
            cout << "Used\n";
        } else {
            cout << "Ready [5]\n";
        }
        cout << "==================================================\n";

        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                Point current = {i, j};
                if (current == frodo) {
                    cout << "[F]";
                } else if (current == exitPoint) {
                    cout << "[E]";
                } else {
                    bool isRider = false;
                    for (const auto& r : riders) {
                        if (current == r) {
                            isRider = true;
                            break;
                        }
                    }
                    if (isRider) cout << "[R]";
                    else cout << "[ ]";
                }
            }
            cout << "\n";
        }
        cout << "--------------------------------------------------\n";
        cout << "Enter move (1-9): ";
    }

    bool moveFrodo(int choice) {
        int dr = 0, dc = 0;
        switch (choice) {
            case 7: dr = -1; dc = -1; break; 
            case 8: dr = -1; dc = 0;  break; 
            case 9: dr = -1; dc = 1;  break; 
            case 4: dr = 0;  dc = -1; break; 
            case 6: dr = 0;  dc = 1;  break; 
            case 1: dr = 1;  dc = -1; break; 
            case 2: dr = 1;  dc = 0;  break; 
            case 3: dr = 1;  dc = 1;  break; 
            case 5: 
                if (!ringUsedThisLevel) {
                    ringUsedThisLevel = true;
                    ringActiveMoves = 3;
                    cout << "\n Frodo is wearing the ring! Riders will be frozen for the next 3 steps.\n";
                    cout << "Press Enter to continue playing...";
                    cin.ignore(10000, '\n'); cin.get();
                } else {
                    cout << "\n You've already used the ring at this level!\n";
                    cout << "Press Enter to continue playing...";
                    cin.ignore(10000, '\n'); cin.get();
                }
                return false; 
            default:
                return false; 
        }

        int newR = frodo.r + dr;
        int newC = frodo.c + dc;

        if (newR >= 0 && newR < GRID_SIZE && newC >= 0 && newC < GRID_SIZE) {
            frodo.r = newR;
            frodo.c = newC;
            if (ringActiveMoves > 0) {
                ringActiveMoves--; 
            }
            return true; 
        } else {
            cout << "\n We've hit a forest wall! We can't go that far.\n";
            cout << "Press Enter to continue playing...";
            cin.ignore(10000, '\n'); cin.get();
            return false;
        }
    }

    void moveRiders() {
        if (ringActiveMoves > 0) return; 

        int dr_opts[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dc_opts[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for (auto& r : riders) {
            if (abs(frodo.r - r.r) <= 1 && abs(frodo.c - r.c) <= 1) {
                r.r = frodo.r;
                r.c = frodo.c;
            } else {
                int start_idx = rand() % 8;
                for (int i = 0; i < 8; i++) {
                    int idx = (start_idx + i) % 8;
                    int newR = r.r + dr_opts[idx];
                    int newC = r.c + dc_opts[idx];
                    if (newR >= 0 && newR < GRID_SIZE && newC >= 0 && newC < GRID_SIZE) {
                        r.r = newR;
                        r.c = newC;
                        break;
                    }
                }
            }
        }
    }

    bool checkGameOver() {
        for (const auto& r : riders) {
            if (frodo == r) return true;
        }
        return false;
    }

    void run() {
        while (level <= MAX_LEVEL) {
            drawBoard();
            int choice;
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            bool moved = moveFrodo(choice);
            
            if (checkGameOver()) {
                drawBoard();
                cout << "\n GAME OVER! Frodo has been captured by the Dark Riders...\n";
                cout << "==================================================\n";
                cout << "Would you like to try again? (y/n): ";
                
                cin.ignore(10000, '\n'); 
                char reply;
                cin >> reply;
                if (reply == 'y' || reply == 'Y') {
                    initLevel(); 
                    continue;
                } else {
                    cout << "\nThanks for playing! Goodbye.\n";
                    return; 
                }
            }

            if (moved) {
                moveRiders();
                if (checkGameOver()) {
                    drawBoard();
                    cout << "\n GAME OVER! Frodo has been captured by the Dark Riders...\n";
                    cout << "==================================================\n";
                    cout << "Would you like to try again? (y/n): ";
                    
                    cin.ignore(10000, '\n'); 
                    char reply;
                    cin >> reply;
                    if (reply == 'y' || reply == 'yes' || reply == 'Y' || reply == 'Yes') {
                        initLevel();
                        continue;
                    } else {
                        cout << "\nThanks for playing! Goodbye.\n";
                        return;
                    }
                }
            }

            if (frodo == exitPoint) {
                drawBoard();
                cout << "\n Frodo successfully escaped to the exit of Level " << level << "!\n";
                level++;
                if (level <= MAX_LEVEL) {
                    cout << "Press Enter to advance to Level " << level << "...";
                    cin.ignore(10000, '\n'); 
                    cin.get();              
                    initLevel();
                }
            }
        }
        cout << "\n Congratulations! You have successfully helped Frodo escape the Dark Forest through all " << MAX_LEVEL << " levels!\n";
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}