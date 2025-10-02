#include "Visualizer.h"
#include "GameState.h"
void Visualizer::visualize() {
	GameState state;
	state.build();
	while (true)
	{
		int player = state.turn;
		player++;
		std::cout << "Player " << player << " Turn : ..\n";
		state = state.humanPlay();
		if (state.finished())
			break;
		state.turn ^= 1;
	}
	int player = state.turn;
	player++;
	std::cout << "Player " << player << " Won The Game ..\n";
	return;
}