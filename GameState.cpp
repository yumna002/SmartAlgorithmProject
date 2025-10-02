#include "GameState.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <ctime> 
#include "Board.h"

void GameState::build()
{
	pieces[0].resize(4);
	pieces[1].resize(4);

	turn = 0;
}
GameState GameState::humanPlay() {
	GameState state = *this;
	auto v = Board::throwing();
	while (true)
	{
		std::vector<std::pair<int, int> > options;
		GameState newState = state;
		for (int i = 0; i < 4; i++)
			for (auto j : v)
			{
				if (newState.isValid(i, j))
					options.push_back({ i, j });

			}
				
		if (options.empty())
			break; 
		std::cout << "Choose from 0 to " << options.size() - 1 << " : \n";
		for (int i = 0; i < options.size(); i++)
		{
			std::cout << i << "- " << "move the piece number " << options[i].first << " ( " << options[i].second << " ) moves \n";
		}
		int op;
		std::cin >> op;
		if (op < 0 || op >= options.size()) {
			std::cout<<"wrong input \n";
			continue;
		}
		newState.makeMove(options[op].first, options[op].second);
		auto it = std::remove(v.begin(), v.end(), options[op].second);
		v.erase(it);
		Board::print(newState);
		state = newState;
		
	}
	return state;
	
	
}
bool GameState::finished()
{
	bool ok = 1;
	for (int i = 0; i < 4; i++)
		ok &= (pieces[turn][i] == 84);
	return ok;
}

int GameState::evaluate(int player)
{
	int ret = 0;
	for (int i = 0; i < 4; i++)
		ret -= 84 - pieces[player][i];
	for (auto s : Board::safe)
	{
		for (int i = 0; i < 4; i++)
			if (pieces[player][i] == s)
				ret += 5;
	}
	/*
	* (in future)
	* add the effect of capturing pieces and subtract enemy capturing 
	*/
	return ret;
}
bool GameState::isValid(int pieceIdx, int move) {
	int curPos = pieces[turn][pieceIdx];
	int newPos = curPos + move;

	if (newPos >= Board::firstRoad.size()) { //updated
		return false;
	}
	if (curPos == 0) { // updated
		if (move == 1)return true;
		return false;
	}
	if (Board::safe[newPos]) {

		for (auto piece : pieces[!turn])
		{
			if (turn) {
				if (piece == newPos - 34)
					return false;
			}
			else
			{
				if (piece == newPos + 34)
					return false;
			}

		}
	}
	return true; //updated
	
}

void GameState::makeMove(int pieceIdx, int move) {
	pieces[turn][pieceIdx] += move;
	handleNewPositionEffects(pieces[turn][pieceIdx]);
}

void GameState::handleNewPositionEffects(int newPiecePosition) {
	//updated
	for (auto& piece : pieces[!turn])
	{
		if (piece == newPiecePosition - 34)
		{
			piece = 0;
			std::cout << "Opponent's piece was destroyed." << "\n";
		}
		else if (piece == newPiecePosition + 34)
			{
				piece = 0;
				std::cout << "Opponent's piece was destroyed." << "\n";
			}
	}
	if (newPiecePosition == 84) {

		std::cout << "One of the your pieces reached kitchen !" << "\n";
	}

}
