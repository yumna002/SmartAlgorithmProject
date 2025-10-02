#include <iostream>
#include<vector>
#include "GameState.h"
#ifndef BOARD_H
#define BOARD_H

class Board
{
	public:
		static std::vector< std::vector<int> > firstRoad, secondRoad; // firstRoad[i],secondRoad[i] is how many pieces for the first/second oponent in the ith cell
		static std::vector<bool>  safe; // Safe is whether the ith cell x safe or not
		static std::vector<int> moves; // moves[i] : how many moves you will make if you had the ith throw type
		static std::vector<std::string> names;
		static std::vector<bool> khal, playAgain; // does the ith type had khal  or  give another throw
		static std::vector<double> probability; // probability of getting the ith type
		static double upProbability , downProbability; // probability of throwing one seaShell  p:اعلى
		static void build();
		static void print(GameState state);
		static bool isOnBoarder(int idx);
		static int oponnentIdx(int idx);
		static int Go();
		static std::vector<int> throwing ();
};
#endif
