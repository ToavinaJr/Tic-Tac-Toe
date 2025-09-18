#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cctype>

class TicTacToe {
private:
    std::vector<std::vector<char>> board;
    char currentPlayer;
    bool gameOver;
    char winner;
    
    // Clear input buffer helper function
    void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
public:
    // Constructor
    TicTacToe() : board(3, std::vector<char>(3, ' ')), currentPlayer('X'), 
                  gameOver(false), winner(' ') {}
    
    // Display the game board
    void displayBoard() const {
        std::cout << "\n   0   1   2\n";
        for (int i = 0; i < 3; ++i) {
            std::cout << i << "  " << board[i][0] << " | " 
                     << board[i][1] << " | " << board[i][2] << "\n";
            if (i < 2) {
                std::cout << "  -----------\n";
            }
        }
        std::cout << std::endl;
    }
    
    // Display game instructions
    void displayInstructions() const {
        std::cout << "=================================\n";
        std::cout << "    Welcome to Tic-Tac-Toe!\n";
        std::cout << "=================================\n";
        std::cout << "Players take turns placing X and O on the board.\n";
        std::cout << "Enter row and column numbers (0-2) to make your move.\n";
        std::cout << "Example: Enter '1 2' to place at row 1, column 2\n";
        std::cout << "Type 'quit' at any time to exit the game.\n";
        std::cout << "=================================\n";
    }
    
    // Get and validate player input
    bool getPlayerMove(int& row, int& col) {
        std::string input;
        
        while (true) {
            std::cout << "Player " << currentPlayer 
                     << ", enter your move (row col): ";
            
            std::getline(std::cin, input);
            
            // Check for quit command
            if (input == "quit" || input == "exit" || input == "q") {
                return false;
            }
            
            // Parse input
            size_t spacePos = input.find(' ');
            if (spacePos == std::string::npos) {
                std::cout << "Error: Please enter two numbers separated by a space.\n";
                continue;
            }
            
            try {
                std::string rowStr = input.substr(0, spacePos);
                std::string colStr = input.substr(spacePos + 1);
                
                // Remove extra spaces
                while (!rowStr.empty() && std::isspace(rowStr.back())) rowStr.pop_back();
                while (!colStr.empty() && std::isspace(colStr.front())) colStr.erase(0, 1);
                
                row = std::stoi(rowStr);
                col = std::stoi(colStr);
                
                // Validate range
                if (row < 0 || row > 2 || col < 0 || col > 2) {
                    std::cout << "Error: Row and column must be between 0 and 2.\n";
                    continue;
                }
                
                // Check if position is available
                if (board[row][col] != ' ') {
                    std::cout << "Error: That position is already taken!\n";
                    continue;
                }
                
                return true;
                
            } catch (const std::exception&) {
                std::cout << "Error: Please enter valid numbers.\n";
                continue;
            }
        }
    }
    
    // Make a move on the board
    void makeMove(int row, int col) {
        board[row][col] = currentPlayer;
    }
    
    // Check for winner or tie
    char checkWinner() {
        // Check rows
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == board[i][1] && 
                board[i][1] == board[i][2] && 
                board[i][0] != ' ') {
                return board[i][0];
            }
        }
        
        // Check columns
        for (int j = 0; j < 3; ++j) {
            if (board[0][j] == board[1][j] && 
                board[1][j] == board[2][j] && 
                board[0][j] != ' ') {
                return board[0][j];
            }
        }
        
        // Check main diagonal (top-left to bottom-right)
        if (board[0][0] == board[1][1] && 
            board[1][1] == board[2][2] && 
            board[0][0] != ' ') {
            return board[0][0];
        }
        
        // Check anti-diagonal (top-right to bottom-left)
        if (board[0][2] == board[1][1] && 
            board[1][1] == board[2][0] && 
            board[0][2] != ' ') {
            return board[0][2];
        }
        
        // Check for tie (board full)
        bool boardFull = true;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == ' ') {
                    boardFull = false;
                    break;
                }
            }
            if (!boardFull) break;
        }
        
        if (boardFull) {
            return 'T'; // Tie
        }
        
        return ' '; // No winner yet
    }
    
    // Switch to the other player
    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
    
    // Reset the game for a new round
    void resetGame() {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                board[i][j] = ' ';
            }
        }
        currentPlayer = 'X';
        gameOver = false;
        winner = ' ';
    }
    
    // Get yes/no input from user
    bool getYesNoInput(const std::string& prompt) {
        std::string input;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, input);
            
            // Convert to lowercase for comparison
            for (char& c : input) {
                c = std::tolower(c);
            }
            
            if (input == "y" || input == "yes") {
                return true;
            } else if (input == "n" || input == "no") {
                return false;
            } else {
                std::cout << "Please enter 'y' for yes or 'n' for no.\n";
            }
        }
    }
    
    // Main game loop
    void playGame() {
        displayInstructions();
        
        do {
            resetGame();
            
            while (!gameOver) {
                displayBoard();
                
                int row, col;
                if (!getPlayerMove(row, col)) {
                    std::cout << "\nThanks for playing!\n";
                    return;
                }
                
                makeMove(row, col);
                
                char result = checkWinner();
                if (result != ' ') {
                    displayBoard();
                    
                    if (result == 'T') {
                        std::cout << "It's a tie! Good game!\n";
                    } else {
                        std::cout << "🎉 Congratulations! Player " 
                                 << result << " wins! 🎉\n";
                    }
                    gameOver = true;
                } else {
                    switchPlayer();
                }
            }
            
        } while (getYesNoInput("\nWould you like to play again? (y/n): "));
        
        std::cout << "\nThanks for playing Tic-Tac-Toe!\n";
    }
};

// Main function
int main() {
    try {
        TicTacToe game;
        game.playGame();
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "An unknown error occurred." << std::endl;
        return 1;
    }
    
    return 0;
}
