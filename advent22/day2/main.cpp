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

int round_score(std::ifstream *file);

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

    std::string player1;
    std::string player2;
    std::getline(iss, player1, ' ');
    std::getline(iss, player2, ' ');


    if(strcmp(player2.c_str(),"X") == 0)
    {
        // if you lose, no points
        if(strcmp(player1.c_str(),"A") == 0)
        {
            roundScore += 3; // lose with scissors
        }
        else if(strcmp(player1.c_str(),"B") == 0)
        {
            roundScore += 1; // lose with rock
        }
        else
        {
            roundScore += 2; // lose with paper
        }
    }
    else if(strcmp(player2.c_str(),"Y") == 0)
    {
        // if you draw, 3 points
        roundScore += 3;
        if(strcmp(player1.c_str(),"A") == 0)
        {
            roundScore += 1; // draw with rock
        }
        else if(strcmp(player1.c_str(),"B") == 0)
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
        if(strcmp(player1.c_str(),"A") == 0)
        {
            roundScore += 2; // win with paper
        }
        else if(strcmp(player1.c_str(),"B") == 0)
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