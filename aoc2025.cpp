#include <iostream>
#include <fstream>
#include <string>

int main()
{
	using namespace std;

	ifstream inputFile;
	inputFile.open("C:\\Users\\chris.varnsverry\\Downloads\\input.txt");
	if (!inputFile.is_open())
	{
		cout << "no input file";
		return 255;
	}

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

	return 0;
}