#include <iostream>
#include <vector>
using namespace std;

/*
* Red tiles are represented by 1
* Blue tiles are reprsented by -1
* Empty tiles are represented by 0
*

Example board 

0 0 0 0 0 0 0
0 0 0 0 0 0 0
0 0 0 0 0 0 0
0 0 1 0 0 0 0
0 0 0 0 0 0 0
0 0 1 0 0 0 0


*/

class Board
{
	public:
		vector<vector<int>> state; 
		int topTile[7]={0,0,0,0,0,0,0}; // Stores the indexes of the topmost layer

		    Board(vector<vector<int>> state){ // If user provides a stat
			this->state=state;

			for (int row=0; row<6; row++){
				for (int col=0; col<7; col++){
					if (state[row][col] != 0){
						topTile[col]=row;
					}
				}
			}
		};

		Board(){
			this->state=vector<vector<int>>(6, vector<int>(7, 0));
			for (int k=0;k<7;k++){topTile[k]=0;}
		}

		void print(){
			for (int i=5;i>=0;i--){
				for (int j=0; j<7; j++){cout << this->state[i][j] << " ";}
				cout << endl;
			}
			cout<<endl;
		}

		bool isValidMove(int column) const {
			if (column < 0 || column > 6) return false;
			return state[5][column] == 0;
		}

		bool makeMove(int column, int player){
			if (!isValidMove(column)) return false;
			
			for (int row = 0; row < 6; row++) {
				if (state[row][column] == 0) {
					state[row][column] = player;
					topTile[column] = row;
					return true;
				}
			}
			return false;
		}

		bool isActionValid(vector<vector<int>> currentState, int action){
			if (currentState[5][action] == 0){return true;}
			return false;
		}
		vector<vector<int>> nextState(vector<vector<int>> currentState, int action, int player){
			if (isActionValid(currentState, action)){
				int k=5;
				while (k>=0){
					if (currentState[k][action]!=0){
						break;
					}
					k--;
				}

				currentState[k+1][action]=player;
			}
			return currentState;
		}

		int getWinner(){
			// Horizontal check
			for (int row=0; row<6; row++)
				for (int col=0; col<4; col++)
					if (state[row][col] != 0 && state[row][col] == state[row][col+1] && state[row][col] == state[row][col+2] && state[row][col] == state[row][col+3])
						return state[row][col];
			// Vertical check
			for (int row=0; row<3; row++)
				for (int col=0; col<7; col++)
					if (state[row][col] != 0 && state[row][col] == state[row+1][col] && state[row][col] == state[row+2][col] && state[row][col] == state[row+3][col])
						return state[row][col];
			// Diagonal check (down-right)
			for (int row=0; row<3; row++)
				for (int col=0; col<4; col++)
					if (state[row][col] != 0 && state[row][col] == state[row+1][col+1] && state[row][col] == state[row+2][col+2] && state[row][col] == state[row+3][col+3])
						return state[row][col];
			// Diagonal check (up-right)
			for (int row=3; row<6; row++)
				for (int col=0; col<4; col++)
					if (state[row][col] != 0 && state[row][col] == state[row-1][col+1] && state[row][col] == state[row-2][col+2] && state[row][col] == state[row-3][col+3])
						return state[row][col];
			return 0;
		}

		bool isFull(){
			for(int i=0; i<6; i++){
				for(int j=0; j<7; j++){
					if (state[i][j] == 0){return false;}
				}
			}
			return true;
		}
};
