#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>

void sumCals(std::ifstream *file, std::vector<uint32_t> *sumVector);

int main()
{
    std::vector<uint32_t> elfCals;
    
    std::ifstream inputFile;
    inputFile.open("input.txt");

    while(!inputFile.eof())
    {
        sumCals(&inputFile, &elfCals);
    }

    uint32_t maxCals = 0;
    
    std::sort(elfCals.begin(), elfCals.end());

    uint32_t topThreeCals = elfCals[elfCals.size()-1] + elfCals[elfCals.size()-2] + elfCals[elfCals.size()-3];

    std::cout << "Total calorie count is " << topThreeCals << std::endl;

}

void sumCals(std::ifstream *file, std::vector<uint32_t> *sumVector)
{
    std::string line;
    uint32_t sum = 0;
    do
    {
        std::getline(*file, line);
        if(line.length() > 1)
        {
            sum += std::stoi(line);
        }

    }while(line.length() > 1);

    sumVector->push_back(sum);
}