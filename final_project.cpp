#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Structure for storing questions
struct Question {
    int points;
    string question;
    string answer;
    bool used;

    Question() {
        points = 0;
        used = false;
    }

    Question(int p, string q, string a) {
        points = p;
        question = q;
        answer = a;
        used = false;
    }
};

// Function to make answers easier to compare
string normalize(string text) {

    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = tolower((unsigned char)text[i]);
    }

    while (!text.empty() && text[0] == ' ') {
        text.erase(0, 1);
    }

    while (!text.empty() && text[text.length() - 1] == ' ') {
        text.erase(text.length() - 1, 1);
    }

    return text;
}

int main() {

    // Create the game board
    vector<vector<Question> > board(5, vector<Question>(5));

    // Category 1: Variables and Data Types
    board[0][0] = Question(100, "What keyword is used to declare an integer?", "int");
    board[0][1] = Question(200, "What data type stores decimal numbers?", "double");
    board[0][2] = Question(300, "What data type stores a single character?", "char");
    board[0][3] = Question(400, "What data type stores true or false?", "bool");
    board[0][4] = Question(500, "What symbol is used to assign a value to a variable?", "=");

    // Category 2: Input and Output
    board[1][0] = Question(100, "What statement displays output on the screen?", "cout");
    board[1][1] = Question(200, "What statement receives user input?", "cin");
    board[1][2] = Question(300, "What symbol is used with cout to display output?", "<<");
    board[1][3] = Question(400, "What symbol is used with cin to receive input?", ">>");
    board[1][4] = Question(500, "What library is commonly included for cin and cout?", "iostream");

    // Category 3: Conditional Statements
    board[2][0] = Question(100, "What keyword begins a conditional statement?", "if");
    board[2][1] = Question(200, "What keyword runs when an if condition is false?", "else");
    board[2][2] = Question(300, "What operator checks if two values are equal?", "==");
    board[2][3] = Question(400, "What operator means NOT equal?", "!=");
    board[2][4] = Question(500, "What keyword checks another condition after if?", "else if");

    // Category 4: Loops
    board[3][0] = Question(100, "What loop is commonly used when you know how many times to repeat?", "for");
    board[3][1] = Question(200, "What loop continues while a condition is true?", "while");
    board[3][2] = Question(300, "What statement immediately exits a loop?", "break");
    board[3][3] = Question(400, "What statement skips the current loop iteration?", "continue");
    board[3][4] = Question(500, "What type of loop always executes at least once?", "do while");

    // Category 5: Functions and Syntax
    board[4][0] = Question(100, "What keyword is used to return a value from a function?", "return");
    board[4][1] = Question(200, "What is the main function called in C++?", "main");
    board[4][2] = Question(300, "What symbol ends most C++ statements?", ";");
    board[4][3] = Question(400, "What are the values passed into a function called?", "arguments");
    board[4][4] = Question(500, "What is finding and fixing errors in code called?", "debugging");

    // Category names
    string categories[5] = {
        "Variables and Data Types",
        "Input and Output",
        "Conditional Statements",
        "Loops",
        "Functions and Syntax"
    };

    int numberOfPlayers;

    cout << "====================================\n";
    cout << "       COMPUTER SCIENCE JEOPARDY\n";
    cout << "====================================\n\n";

    // Get number of players
    cout << "How many players? (1-4): ";
    cin >> numberOfPlayers;

    if (cin.fail() || numberOfPlayers < 1 || numberOfPlayers > 4) {
        cout << "Invalid number of players.\n";
        return 0;
    }

    cin.ignore(10000, '\n');

    // Create player names and scores
    vector<string> players(numberOfPlayers);
    vector<int> scores(numberOfPlayers, 0);

    for (int i = 0; i < numberOfPlayers; i++) {
        cout << "Enter Player " << i + 1 << "'s name: ";
        getline(cin, players[i]);

        if (players[i].empty()) {
            players[i] = "Player";
        }
    }

    int currentPlayer = 0;
    int questionsRemaining = 25;

    // Main game loop
    while (questionsRemaining > 0) {

        cout << "\n====================================\n";
        cout << "              GAME BOARD\n";
        cout << "====================================\n\n";

        // Display game board
        for (int i = 0; i < 5; i++) {

            cout << i + 1 << ". " << categories[i] << "\n";

            for (int j = 0; j < 5; j++) {

                if (board[i][j].used) {
                    cout << "[ TAKEN ] ";
                }
                else {
                    cout << "[ " << board[i][j].points << " ] ";
                }
            }

            cout << "\n\n";
        }

        // Display scoreboard
        cout << "SCOREBOARD:\n";

        for (int i = 0; i < numberOfPlayers; i++) {
            cout << players[i] << ": $" << scores[i] << "\n";
        }

        cout << "\nCurrent Turn: " << players[currentPlayer] << "\n";

        int categoryChoice;
        int pointChoice;

        // Select category
        cout << "\nChoose a category (1-5): ";
        cin >> categoryChoice;

        if (cin.fail() || categoryChoice < 1 || categoryChoice > 5) {
            cout << "Invalid category. Try again.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        // Select point value
        cout << "Choose points (100, 200, 300, 400, 500): ";
        cin >> pointChoice;

        if (cin.fail() || pointChoice < 100 ||
            pointChoice > 500 || pointChoice % 100 != 0) {

            cout << "Invalid point value. Try again.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cin.ignore(10000, '\n');

        int row = categoryChoice - 1;
        int column = pointChoice / 100 - 1;

        // Check if question was already used
        if (board[row][column].used) {
            cout << "That question has already been selected!\n";
            continue;
        }

        // Select question
        board[row][column].used = true;
        questionsRemaining--;

        cout << "\n------------------------------------\n";
        cout << categories[row] << " - $" << board[row][column].points << "\n";
        cout << "------------------------------------\n";

        cout << board[row][column].question << "\n";

        string userAnswer;

        cout << "\nYour answer: ";
        getline(cin, userAnswer);

        // Check answer
        if (normalize(userAnswer) == normalize(board[row][column].answer)) {

            cout << "\nCORRECT! You earned $"
                 << board[row][column].points << "!\n";

            scores[currentPlayer] += board[row][column].points;
        }
        else {

            cout << "\nINCORRECT!\n";

            cout << "Correct answer: "
                 << board[row][column].answer << "\n";

            scores[currentPlayer] -= board[row][column].points;
        }

        cout << "\n" << players[currentPlayer]
             << "'s score: $" << scores[currentPlayer] << "\n";

        // Move to next player
        currentPlayer = (currentPlayer + 1) % numberOfPlayers;
    }

    // Game over
    cout << "\n====================================\n";
    cout << "              GAME OVER!\n";
    cout << "====================================\n";

    cout << "\nFINAL SCORES:\n";

    int highestScore = scores[0];

    for (int i = 0; i < numberOfPlayers; i++) {

        cout << players[i] << ": $" << scores[i] << "\n";

        if (scores[i] > highestScore) {
            highestScore = scores[i];
        }
    }

    // Announce winner
    cout << "\nWINNER(S): ";

    bool firstWinner = true;

    for (int i = 0; i < numberOfPlayers; i++) {

        if (scores[i] == highestScore) {

            if (!firstWinner) {
                cout << " and ";
            }

            cout << players[i];
            firstWinner = false;
        }
    }

    cout << "\nCongratulations!\n";
    cout << "Thanks for playing Computer Science Jeopardy!\n";

    return 0;
}



