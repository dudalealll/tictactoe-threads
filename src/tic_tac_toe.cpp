#include <iostream>
#include <random>
#include <thread>
#include <array>
#include <mutex>
#include <chrono>
#include <ctime>

std::mutex mtx;

// Classe TicTacToe
class TicTacToe {
private:
    std::array<std::array<char, 3>, 3> board;
    char current_player;
    bool game_over;
    char winner;

public:
    TicTacToe() {

        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                board[i][j] = ' ';
            }
        }

        winner = '-';
        game_over = false;

        // sorteia jogador inicial
        static std::mt19937 sorteiaJogador(static_cast<unsigned int>(time(0)));
        static std::uniform_int_distribution<int> distr(0, 1);

        current_player = distr(sorteiaJogador) == 0 ? 'X' : 'O';
    }

    void display_board() {

        std::system("clear");

        for(int i = 0; i < 3; i++){

            std::cout << board[i][0] << "|" << board[i][1] << "|" << board[i][2] << std::endl;

            if(i != 2){
                std::cout << "-----" << std::endl;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    bool make_move(char player, int row, int col) {

        std::lock_guard<std::mutex> lock(mtx);

        if(game_over)
            return true;

        // garante alternância de turno
        if(player != current_player)
            return false;

        if(board[row][col] == ' ') {

            board[row][col] = player;

            display_board();

            if(check_win(player)){

                winner = player;
                game_over = true;

            }
            else if(check_draw()){

                winner = 'D';
                game_over = true;

            }
            else{

                current_player = (player == 'X') ? 'O' : 'X';

            }

            return true;
        }

        return false;
    }

    bool check_win(char player) {

        // linhas
        for(int i = 0; i < 3; i++){

            if(player == board[i][0] &&
               player == board[i][1] &&
               player == board[i][2]){

                return true;
            }
        }

        // colunas
        for(int i = 0; i < 3; i++){

            if(player == board[0][i] &&
               player == board[1][i] &&
               player == board[2][i]){

                return true;
            }
        }

        // diagonais

        if(player == board[0][0] &&
           player == board[1][1] &&
           player == board[2][2]){

            return true;
        }

        if(player == board[0][2] &&
           player == board[1][1] &&
           player == board[2][0]){

            return true;
        }

        return false;
    }

    bool check_draw() {

        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){

                if(board[i][j] == ' '){
                    return false;
                }
            }
        }

        return true;
    }

    char get_winner(){

        return winner;
    }
};

// Classe Player

class Player {

private:

    TicTacToe& game;
    char symbol;
    std::string strategy;

public:

    Player(TicTacToe& g, char s, std::string strat)
        : game(g), symbol(s), strategy(strat) {}

    void play() {

        while(game.get_winner() == '-'){

            std::this_thread::sleep_for(std::chrono::milliseconds(200));

            if(strategy == "sequential"){

                play_sequential();

            }
            else{

                play_random();

            }
        }
    }

private:

    void play_sequential() {

        for(int i = 0; i < 3; i++){

            for(int j = 0; j < 3; j++){

                if(game.make_move(symbol, i, j)){

                    return;
                }
            }
        }
    }

    void play_random() {

        int l;
        int c;

        bool fim = false;

        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<> distr(0, 2);

        while(!fim){

            l = distr(gen);
            c = distr(gen);

            fim = game.make_move(symbol, l, c);
        }
    }
};


// main

int main(){

    TicTacToe tabuleiro;

    tabuleiro.display_board();

    Player X(tabuleiro, 'X', "sequential");

    Player O(tabuleiro, 'O', "random");

    std::thread Jogador1(&Player::play, &X);

    std::thread Jogador2(&Player::play, &O);

    Jogador1.join();

    Jogador2.join();

    char vencedor = tabuleiro.get_winner();

    if(vencedor == 'D'){

        std::cout << "\nEmpate!\n";

    }
    else{

        std::cout << "\nVencedor: " << vencedor << "\n";

    }

    return 0;
}
