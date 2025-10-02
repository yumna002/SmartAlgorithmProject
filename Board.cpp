#include "Board.h"

std::vector< std::vector<int> > Board::firstRoad;
std::vector< std::vector<int> > Board::secondRoad;
std::vector<bool> Board::safe;
std::vector<int> Board::moves;
std::vector<std::string> Board::names;
std::vector<bool> Board::khal;
std::vector<bool> Board::playAgain;
std::vector<double> Board::probability;
double Board::upProbability;
double Board::downProbability;
void Board::build() {
	
	firstRoad.resize(85);
	secondRoad.resize(85);
	safe.resize(85, false);
	int pos[] = { 10,23,27,40,44,57,61,74 };
	for (auto idx : pos)
		safe[idx] = 1;
	names.resize(7);
	moves.resize(7);
	playAgain.resize(7);
	khal.resize(7);
	probability.resize(7);
	upProbability = 0.6;
	downProbability = 0.4;
	// شكة
	names[0] = "shekkeh";
	moves[0] = 6;
	probability[0] = pow(upProbability, 6) * 1;
	khal[0] = 0;
	playAgain[0] = 1;

	// دست
	names[1] = "dest";
	moves[1] = 10;
	probability[1] = pow(upProbability, 5) * downProbability * 6;
	khal[1] = 1;
	playAgain[1] = 1;

	// دواق
	names[2] = "dwaq";
	moves[2] = 2;
	probability[2] = pow(upProbability, 4) * pow(downProbability, 2) * 15;
	khal[2] = 0;
	playAgain[2] = 0;

	// تلاتة
	names[3] = "three";
	moves[3] = 3;
	probability[3] = pow(upProbability, 3) * pow(downProbability, 3) * 20;
	khal[3] = 0;
	playAgain[3] = 0;

	// اربعة
	names[4] = "four";
	moves[4] = 4;
	probability[4] = pow(upProbability, 2) * pow(downProbability, 4) * 15;
	khal[4] = 0;
	playAgain[4] = 0;

	// البنج
	names[5] = "benj";
	moves[5] = 24;
	probability[5] = upProbability * pow(downProbability, 5) * 6;
	khal[5] = 1;
	playAgain[5] = 1;

	// بارة
	names[6] = "para";
	moves[6] = 12;
	probability[6] = pow(downProbability, 6) * 1;
	khal[6] = 0;
	playAgain[6] = 1;
}
bool Board::isOnBoarder(int idx)
{
	return (idx >= 8 && idx <= 76);
}
int Board::oponnentIdx(int idx)
{
	if (!isOnBoarder(idx))return -1;
	return ((idx + 34 <= 76) ? idx + 34 : idx - 34);
}
int Board::Go() // thrwoing seashells and getting value
{
	std::vector<double> cumulativeProbabilities;
	double sum = 0;
	for (auto prob : probability) {
		sum += prob;
		cumulativeProbabilities.push_back(sum);
	}
	double randomNum = ((double)rand() / RAND_MAX);

	for (int i = 0; i < 7; i++)
	{
		if (randomNum <= cumulativeProbabilities[i])
			return i;
	}
	return -1;
}

void printLine()
{
	for (int i = 0; i < 8; i++)
		std::cout << "       ";
}

void Board::print(GameState state) {

	char firstPlayer = 'X', secondPlayer = 'O';

	for (int i = 0; i < 4 ; i++)
		firstRoad[state.pieces[0][i]].push_back(i);

	for (int i = 0; i < 4; i++)
		secondRoad[state.pieces[1][i]].push_back(i);

	for (int i = 0; i < 8; i++)
	{
		printLine();
		
		if (!firstRoad[i + 43].empty()) {
			int z = firstRoad[i+43].size();
			for (int j = 0; j < (7 - z+1)/2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[i + 43])std::cout << x;

			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
			 
		else if (!secondRoad[i + 9].empty()) {
			int z = secondRoad[i+9].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[i + 9])std::cout << x;
			for (int j = 0; j < ( 7 - z ) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";

		if (i == 0 && !firstRoad[42].empty()) {
			int z = firstRoad[42].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[42])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else if (!secondRoad[i + 76].empty() || !secondRoad[8 - i].empty())
		{
			int z = secondRoad[i+76].size()+secondRoad[8-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[i + 76])std::cout << x;
			for (auto x : secondRoad[8-i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";

		if (!firstRoad[41-i].empty()) {
			int z = firstRoad[41-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[41-i])std::cout << x;

			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[75-i].empty()) {
			int z = secondRoad[75-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[75-i])std::cout << x;
			for (int j = 0; j < (7 - z ) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";

		printLine();

		std::cout << '\n';
	}
	for (int i = 0; i < 8; i++)
	{

		if (!firstRoad[58 - i].empty()) {
			int z = firstRoad[58-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[58 - i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[24 - i].empty()) {
			int z = secondRoad[24-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[24 - i])std::cout << x;
			for (int j = 0; j < (7 - z ) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";
	}
	std::cout << "   ###############   ";
	for (int i = 0; i < 8; i++)
	{
		if (!firstRoad[33 - i].empty()) {
			int z = firstRoad[33-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[33 - i])std::cout << x;
			for (int j = 0; j < (7 - z ) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[76 - i].empty()) {
			int z = secondRoad[76-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[76 - i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";
		
	}
	std::cout << '\n';

	{
		if (!firstRoad[59].empty()) {
			int z = firstRoad[59].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[59])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[25].empty()) {
			int z = secondRoad[25].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[25])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";
		for (int i = 0; i < 119; i++)
			std::cout << "#";

		if (!firstRoad[25].empty()) {
			int z = firstRoad[25].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[25])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[59].empty()) {
			int z = secondRoad[59].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[59])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";

		std::cout << '\n';
	}
	for (int i = 0; i < 8; i++)
	{
		if (!firstRoad[60+ i].empty()) {
			int z = firstRoad[60+i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[60+i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[26 + i].empty()) {
			int z = secondRoad[26+i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[26+ i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";
	}
	std::cout << "   ###############   ";
	for (int i = 0; i < 8; i++)
	{
		if (!firstRoad[17 + i].empty()) {
			int z = firstRoad[17+i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[17+ i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[51 +  i].empty()) {
			int z = secondRoad[51+i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[51 + i])std::cout << x;
			for (int j = 0; j < (7 - z ) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";
	}
	std::cout << '\n';
	for (int i = 0; i < 8; i++)
	{

		printLine();


		if (!firstRoad[68+ i].empty()) {
			int z = firstRoad[68+i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[68 + i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[34 + i].empty()) {
			int z = secondRoad[34+i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[34 + i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";

		if (i == 7 && !secondRoad[42].empty()) {
			int z = secondRoad[42].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[42])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else if (!firstRoad[83-i].empty() || !firstRoad[i+1].empty())
		{
			int z = firstRoad[83-i].size()+firstRoad[i+1].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[83-i])std::cout << x;
			for (auto x : firstRoad[i+1])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";

		if (!firstRoad[16 - i].empty()) {
			int z = firstRoad[16-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << firstPlayer;
			for (auto x : firstRoad[16 - i])std::cout << x;
			for (int j = 0; j < (7 - z) / 2; j++)
				std::cout << ' ';
		}

		else if (!secondRoad[50 - i].empty()) {
			int z = secondRoad[50-i].size();
			for (int j = 0; j < (7 - z + 1) / 2; j++)
				std::cout << ' ';
			std::cout << secondPlayer;
			for (auto x : secondRoad[50 - i])std::cout << x;
			for (int j = 0; j < (7 - z ) / 2; j++)
				std::cout << ' ';
		}
		else std::cout << "   .   ";

		printLine();

		std::cout << '\n';

	}
	for (int i = 0; i < 4; i++)
		firstRoad[state.pieces[0][i]].pop_back();

	for (int i = 0; i < 4; i++)
		secondRoad[state.pieces[1][i]].pop_back();

}

std::vector<int> Board::throwing()
{
	int maxTurns = 0;
	std::vector<int>totalMoves;
	while (maxTurns < 10)
	{
		int idx = Go();
		std::cout << names[idx] << '\n';
		if(khal[idx])
			totalMoves.push_back(khal[idx]);

		totalMoves.push_back(moves[idx]);
		maxTurns++;
		if (!playAgain[idx])break;
	}

	return totalMoves;
}
