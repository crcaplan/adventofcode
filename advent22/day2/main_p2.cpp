// score = sum of
// your pick: rock (X) = 1, paper (Y) = 2, scissors (Z) = 3
// outcome: win = 6, draw = 3, loss = 0
// rock beats scissors (X beats C) (A beats Z)
// scissors beat paper (Z beats B) (C beats Y)
// paper beats rock (Y beats A) (B beats X)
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

enum outcomes
{
    Lose,
    Draw,
    Win
};

int round_score(std::ifstream *file);
outcomes string_to_outcome(std::string game);
options string_to_option(std::string player);

int main()
{
    std::ifstream inputFile;
    inputFile.open("input.txt");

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

    std::string playerString;
    std::string gameString;
    std::getline(iss, playerString, ' ');
    std::getline(iss, gameString, ' ');

    options player = string_to_option(playerString);
    outcomes game = string_to_outcome(gameString);

    if(game == Lose)
    {
        // if you lose, no points
        if(player == Rock)
        {
            roundScore += 3; // lose with scissors
        }
        else if(player == Paper)
        {
            roundScore += 1; // lose with rock
        }
        else
        {
            roundScore += 2; // lose with paper
        }
    }
    else if(game == Draw)
    {
        // if you draw, 3 points
        roundScore += 3;
        if(player == Rock)
        {
            roundScore += 1; // draw with rock
        }
        else if(player == Paper)
        {
            roundScore += 2; // draw with paper
        }
        else
        {
            roundScore += 3; // draw with scissors
        }
    }
    else
    {
        // if you win, 6 points
        roundScore += 6;
        if(player == Rock)
        {
            roundScore += 2; // win with paper
        }
        else if(player == Paper)
        {
            roundScore += 3; // win with scissors
        }
        else
        {
            roundScore += 1; // win with rock
        }
    }

    return roundScore;
}

options string_to_option(std::string player)
{
    if(player[0] == 'A')
    {
        return Rock;
    }
    else if(player[0] == 'B')
    {
        return Paper;
    }
    else
    {
        return Scissors;
    }
}

outcomes string_to_outcome(std::string game)
{
    if(game[0] == 'X')
    {
        return Lose;
    }
    else if(game[0] == 'Y')
    {
        return Draw;
    }
    else
    {
        return Win;
    }
}