#include "Visualizer.h"
#include <time.h>
#include <xstring>
#include "Board.h"
int main() {
	srand(time(0));
	Board::build();
	Visualizer visualizer;
	visualizer.visualize();
	
}
