#include <vector>
#include <iostream>
#include <string>
#ifndef GAMESTATE_H
#define GAMESTATE_H

class GameState
{
public:
	bool turn;
	std::vector<int> pieces[2];
	
	void build();
	GameState humanPlay();
	bool finished();
	int evaluate(int player);
	bool isValid(int pieceIdx, int move);
	void makeMove(int pieceIdx, int move);
	void handleNewPositionEffects(int newPiecePosition);
};
#endif
