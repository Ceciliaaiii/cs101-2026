#include <iostream>
#include <string>
#include <limits>
using namespace std;

class TicTacToe {
private:
    char board[9];      // 格子內容：'1'~'9' 表示空格，'X' / 'O' 表示已下
    int  currentPlayer; // 1 或 2
    int  moves;         // 已下步數

    char symbol() const { return currentPlayer == 1 ? 'X' : 'O'; }

    void clearScreen() const { cout << "\033[2J\033[H"; }

    void draw(const string &msg = "") const {
        clearScreen();
        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X)  -  Player 2 (O)" << endl << endl;
        for (int r = 0; r < 3; r++) {
            cout << "  " << board[r * 3] << " │ " << board[r * 3 + 1]
                 << " │ " << board[r * 3 + 2] << endl;
            if (r < 2) cout << " ───┼───┼───" << endl;
        }
        cout << endl;
        if (!msg.empty()) cout << msg << endl;
    }

    bool checkWin() const {
        static const int lines[8][3] = {
            {0,1,2},{3,4,5},{6,7,8},   // 橫
            {0,3,6},{1,4,7},{2,5,8},   // 直
            {0,4,8},{2,4,6}            // 斜
        };
        for (auto &l : lines)
            if (board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]])
                return true;
        return false;
    }

    bool isFull() const { return moves == 9; }

public:
    TicTacToe() { reset(); }

    void reset() {
        for (int i = 0; i < 9; i++) board[i] = '1' + i;
        currentPlayer = 1;
        moves = 0;
    }

    void play() {
        string msg;
        while (true) {
            draw(msg);
            msg.clear();
            cout << "Player " << currentPlayer << ", 請輸入『1~9』 的數字：";

            int pos;
            if (!(cin >> pos)) {
                if (cin.eof()) return;          // 輸入結束，離開
                cin.clear();                    // 非數字輸入
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                msg = "請重新輸入下一步";
                continue;
            }
            if (pos < 1 || pos > 9 || board[pos - 1] == 'X' || board[pos - 1] == 'O') {
                msg = "請重新輸入下一步";
                continue;
            }

            board[pos - 1] = symbol();
            moves++;

            if (checkWin()) {
                draw();
                cout << "==>Player " << currentPlayer << " win" << endl;
                return;
            }
            if (isFull()) {
                draw();
                cout << "==>Game draw" << endl;
                return;
            }
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
