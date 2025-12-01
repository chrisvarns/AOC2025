#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void day1part1(ifstream& inputFile)
{
	int numZeroes = 0;
	int position = 50;

	string line;
	while (getline(inputFile, line))
	{
		int direction = line[0] == 'R' ? 1 : -1;
		int value = atoi(line.c_str()+1);
		position += value * direction;
		position %= 100;
		numZeroes += position ? 0 : 1;
	}

	cout << "numZeroes = " << numZeroes;
}

void day1part2(ifstream& inputFile)
{
	int numZeroes = 0;
	int position = 50;

	string line;
	while (getline(inputFile, line))
	{
		int direction = line[0] == 'R' ? 1 : -1;
		int value = atoi(line.c_str()+1);
		while (value--)
		{
			position += direction;
			if (position < 0) position += 100;
			position %= 100;
			numZeroes += position == 0;
		}
	}

	cout << "numZeroes = " << numZeroes;
}

int main()
{
	ifstream inputFile;
	inputFile.open("C:\\Users\\chris.varnsverry\\Downloads\\input.txt");
	if (!inputFile.is_open())
	{
		cout << "no input file";
		return 255;
	}

	day1part2(inputFile);

	return 0;
}