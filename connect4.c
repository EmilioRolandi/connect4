#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <time.h>
#include <omp.h>


#define ROWS 6
#define COLS 7
#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define MAX_DEPTH 10

char board[ROWS][COLS];

int ordering[7] = {3,2,4,1,5,0,6};

// Initialize the board
void init_board() {
    for (int i = 0; i < ROWS; ++i)
        for (int j = 0; j < COLS; ++j)
            board[i][j] = EMPTY;
}

// Print the board
void print_board() {
    printf("\n");
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j)
            printf("| %c ", board[i][j]);
        printf("|\n");
    }
    for (int j = 0; j < COLS; ++j)
        printf("  %d ", j);
    printf("\n");
}

// Check for valid move
int is_valid_move(char board[ROWS][COLS],int col) {
    return board[0][col] == EMPTY;
}

// Drop piece in column
int drop_piece(char board[ROWS][COLS],char piece, int col) {
    for (int i = ROWS - 1; i >= 0; --i) {
        if (board[i][col] == EMPTY) {
            board[i][col] = piece;
            return i; // return the row where it was placed
        }
    }
    return -1;
}

// Undo move
void undo_move(char board[ROWS][COLS],int row, int col) {
    board[row][col] = EMPTY;
}

// Check win
int check_win(char board[ROWS][COLS],char piece) {
    // Horizontal
    for (int i = 0; i < ROWS; ++i){
        for (int j = 0; j < COLS - 3; ++j){
            if (board[i][j] == piece && board[i][j+1] == piece &&
                board[i][j+2] == piece && board[i][j+3] == piece){
                return 1;
            }
        }
    }

    // Vertical
    for (int i = 0; i < ROWS - 3; ++i){
        for (int j = 0; j < COLS; ++j){
            if (board[i][j] == piece && board[i+1][j] == piece &&
                board[i+2][j] == piece && board[i+3][j] == piece){
                return 1;
                }
        }
    }
    // Diagonal 
    for (int i = 0; i < ROWS - 3; ++i){
        for (int j = 0; j < COLS - 3; ++j){
            if (board[i][j] == piece && board[i+1][j+1] == piece &&
                board[i+2][j+2] == piece && board[i+3][j+3] == piece){
                return 1;
                }
        }
    }

    // Diagonal /
    for (int i = 3; i < ROWS; ++i){
        for (int j = 0; j < COLS - 3; ++j){
            if (board[i][j] == piece && board[i-1][j+1] == piece &&
                board[i-2][j+2] == piece && board[i-3][j+3] == piece){
                return 1;
                }
            }
    }
    return 0;
}

// Check if board is full
int is_full() {
    for (int j = 0; j < COLS; ++j)
        if (is_valid_move(board,j))
            return 0;
    return 1;
}

int evaluate_window(char *window) {
    int score = 0;
    int ai_count = 0, player_count = 0, empty_count = 0;

    for (int i = 0; i < 4; i++) {
        if (window[i] == AI) {
            ai_count++;
        }
        else if (window[i] == PLAYER){
             player_count++;
        }
        else if (window[i] == EMPTY){
             empty_count++;
        }
    }


    if (ai_count == 4) {
        return 2000;
    }
    else if (ai_count == 3 && empty_count == 1){
        score += 100;
    }
    else if (ai_count == 2 && empty_count == 2){
         score += 10;
    }

    if (player_count == 4){
        return -2000;
    }

    else if (player_count == 3 && empty_count == 1) {
        score -= 100;
    }  // Block opponent
    else if (player_count == 2 && empty_count == 2) {
        score -= 10;
    }

    return score;
}


// Evaluate board score for AI
int evaluate_board(char board[ROWS][COLS]) {
    int score = 0;
    int temp = 0;
    char window[4];

    // Horizontal
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            for (int i = 0; i < 4; i++) window[i] = board[r][c + i];
                temp = evaluate_window(window);
                if (temp == 2000 || temp == -2000){
                    return temp;
                }
                score += temp;
        }
    }

    // Vertical
    for (int c = 0; c < COLS; c++) {
        for (int r = 0; r < ROWS - 3; r++) {
            for (int i = 0; i < 4; i++) window[i] = board[r + i][c];
                temp = evaluate_window(window);
                if (temp == 2000 || temp == -2000){
                    return temp;
                }
                score += temp;
        }
    }

    // Diagonal (positive slope)
    for (int r = 0; r < ROWS - 3; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            for (int i = 0; i < 4; i++) window[i] = board[r + i][c + i];
                temp = evaluate_window(window);
                if (temp == 2000 || temp == -2000){

                    return temp;
                }
                score += temp;
        }
    }

    // Diagonal (negative slope)
    for (int r = 3; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            for (int i = 0; i < 4; i++) window[i] = board[r - i][c + i];
                temp = evaluate_window(window);
                if (temp == 2000 || temp == -2000){
                    return temp;
                }
                score += temp;
        }
    }

    return score;
}


// Minimax algorithm
int minimax(char board[ROWS][COLS], int depth, int alpha, int beta, int maximizingPlayer) {
    int score = evaluate_board(board);
    if (depth == 0 || score ==2000 || score ==-2000 || is_full()){
        if (score == 2000){
            return score + depth;
        }
        if (score == -2000){
            return score-depth;
        }
        return score;
    }

    if (maximizingPlayer) {
        int maxEval = INT_MIN;

        for (int idx = 0; idx < COLS; ++idx) {
            int col = ordering[idx];
            if (is_valid_move(board,col)) {

                int row = drop_piece(board,AI, col);
                int eval = minimax(board,depth - 1, alpha, beta, 0);
                undo_move(board,row, col);
                if (eval > maxEval) maxEval = eval;
                if (eval > alpha) alpha = eval;
                if (beta <= alpha) break;  // beta cut-off
            }
        }
        return maxEval;
    } else {

        int minEval = INT_MAX;

            for (int idx = 0; idx < COLS; ++idx) {
                int col = ordering[idx];
                int row = drop_piece(board,PLAYER, col);
                int eval = minimax(board,depth - 1, alpha, beta, 1);
                undo_move(board,row, col);
                if (eval < minEval) minEval = eval;
                if (eval < beta) beta = eval;
                if (beta <= alpha) break;  // alpha cut-off
            }
        
        if (minEval==INT_MAX){
            printf("error");
        }
        return minEval;
    }
}



// Get best move for AI
int best_move(char board[ROWS][COLS]) {
    int bestCol = -1;
    int bestVal = INT_MIN;

    for (int idx = 0; idx < COLS; ++idx) {
                int col = ordering[idx];
                
                if (is_valid_move(board, col)) {

                            int row = drop_piece(board, AI, col);
                            int score = minimax(board, MAX_DEPTH, INT_MIN, INT_MAX, 0);

                            undo_move(board, row, col);


                                if (score > bestVal) {
                                    bestVal = score;
                                    bestCol = col;
                                }
                            
                        }
                    
                }


    return bestCol;
}


// Main game loop
int main() {
    init_board();
    int turn = 1;
    int ai_moves = 0;
    double total_ai_time = 0.0;
    //test_correctness();

    //test_speed();

    print_board();

    while (1) {
        if (turn % 2 == 0) {
            int move = 0;
            printf("Your move (0-6): ");
            if (scanf("%d", &move) != 1) {  // Check if scanf succeeded
                printf("Invalid input! Please enter a number.\n");
                while (getchar() != '\n');  // Clear the input buffer
                continue;
            }
            if (move < 0 || move >= COLS || !is_valid_move(board, move)) {
                printf("Invalid move! Try again.\n");
                continue;
            }
            drop_piece(board,PLAYER, move);
        } else {
            clock_t start = clock();
            int move = best_move(board);
            clock_t end = clock();

            double duration = (double)(end - start) / CLOCKS_PER_SEC;
            total_ai_time += duration;
            ai_moves++;

            printf("AI plays: %d (%.3f seconds)\n", move, duration);
            drop_piece(board,AI, move);
        }

        print_board();

        if (check_win(board,PLAYER)) {
            printf("You win!\n");
            break;
        }
        if (check_win(board,AI)) {
            printf("AI wins!\n");
            break;
        }
        if (is_full()) {
            printf("It's a tie!\n");
            break;
        }
        turn++;
    }

    if (ai_moves > 0) {
        printf("Average AI move time: %.3f seconds\n", total_ai_time / ai_moves);
    }

    return 0;
}

