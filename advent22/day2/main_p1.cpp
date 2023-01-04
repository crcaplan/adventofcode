// score = sum of
// your pick: rock (X) = 1, paper (Y) = 2, scissors (Z) = 3
// outcome: win = 6, draw = 3, loss = 0
// rock beats scissors (X beats C)
// scissors beat paper (Z beats B)
// paper beats rock (Y beats A)
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <sstream>

enum options
{
    Rock,
    Paper,
    Scissors
};

int round_score(std::ifstream *file);
options string_to_option(std::string player);
bool is_draw(options move1, options move2);
bool is_win(options move1, options move2);

int main()
{
    std::ifstream inputFile;
    inputFile.open("test.txt");

    int totalScore = 0;

    while(!inputFile.eof())
    {
        totalScore += round_score(&inputFile);
    }

    std::cout << "Total score is " << totalScore << std::endl;
}

int round_score(std::ifstream *file)
{
    int roundScore = 0;
    std::string line;
    std::getline(*file, line);
    std::istringstream iss(line);

    std::string player1;
    std::string player2;
    std::getline(iss, player1, ' ');
    std::getline(iss, player2, ' ');
    
    options move1 = string_to_option(player1);
    options move2 = string_to_option(player2);

    // enum of moves is equal to scores for player 2 move
    roundScore += (int)move2 + 1;

    if(is_draw(move1, move2))
    {
        roundScore += 3;
    }
    else if(is_win(move1, move2))
    {
        roundScore += 6;
    }

    std::cout << "Round score is " << roundScore << std::endl;

    return roundScore;
}

options string_to_option(std::string player)
{
    if(player[0] == 'A' || player[0] == 'X')
    {
        return Rock;
    }
    else if(player[0] == 'B' || player[0] == 'Y')
    {
        return Paper;
    }
    else
    {
        return Scissors;
    }
}

bool is_draw(options move1, options move2)
{
    return (move1 == move2);
}

bool is_win(options move1, options move2)
{
    if (move1 < move2)
    {
        return true;
    }
    else if(move1 == Scissors && move2 == Rock)
    {
        return true;
    }
    return false;
}