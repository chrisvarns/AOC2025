#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

using int64 = long long int;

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

void day2part1(ifstream& inputFile)
{
	int64 sumInvalidIds = 0;

	string line;
	while (getline(inputFile, line, ','))
	{
		const string beginStr = line.substr(0, line.find('-'));
		const string endStr = line.substr(line.find('-') + 1);

		const int64 begin = _atoi64(beginStr.c_str());
		const int64 end = _atoi64(endStr.c_str());

		cout << "range = " << begin << " - " << end << endl;

		for (int64 i = begin; i <= end; i++)
		{
			int64 value = i;
			vector<int> units;
			while (value)
			{
				units.push_back(value % 10);
				value /= 10;
			}

			if (units.size() % 2) continue;

			bool isValid = false;
			for (int j = 0; j < units.size() / 2; j++)
			{
				isValid |= units[j] != units[j + units.size() / 2];
			}

			if (isValid) continue;
			
			cout << "\t" << i << endl;

			const int64 oldSum = sumInvalidIds;
			sumInvalidIds += i;
			assert(oldSum < sumInvalidIds);
		}
	}
	
	cout << "sumInvalidIds = " << sumInvalidIds << endl;
}

void day2part2(ifstream& inputFile)
{
	int64 sumInvalidIds = 0;

	string line;
	while (getline(inputFile, line, ','))
	{
		const string beginStr = line.substr(0, line.find('-'));
		const string endStr = line.substr(line.find('-') + 1);

		const int64 begin = _atoi64(beginStr.c_str());
		const int64 end = _atoi64(endStr.c_str());

		cout << "range = " << begin << " - " << end << endl;

		for (int64 i = begin; i <= end; i++)
		{
			int64 value = i;
			vector<int> units;
			while (value)
			{
				units.push_back(value % 10);
				value /= 10;
			}

			bool isValid = true;
			for (int intervalLength = 1;
				intervalLength <= (units.size() / 2) && isValid;
				intervalLength++)
			{
				if (intervalLength > 1 && units.size() % intervalLength) continue;

				bool intervalIsValid = false;
				for (int intervalStartPos = 0; intervalStartPos < intervalLength && !intervalIsValid; intervalStartPos++)
				{
					for (int intervalComparisonPos = intervalStartPos + intervalLength;
						intervalComparisonPos < units.size() && !intervalIsValid;
						intervalComparisonPos += intervalLength)
					{
						if (units[intervalStartPos] != units[intervalComparisonPos]) intervalIsValid = true;
					}
				}
				isValid &= intervalIsValid;
			}

			if (isValid) continue;

			cout << "\t" << i << endl;

			const int64 oldSum = sumInvalidIds;
			sumInvalidIds += i;
			assert(oldSum < sumInvalidIds);
		}
	}

	cout << "sumInvalidIds = " << sumInvalidIds << endl;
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

	day2part2(inputFile);

	return 0;
}