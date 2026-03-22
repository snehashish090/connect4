#include <array>
#include <iostream>
#include "Board.h"
#include <unordered_map>
#include <string>
#include <cmath>
#include <cstdlib>  // for rand(), srand()
#include <ctime>    // for time() — needed to seed rand()
#include <fstream>  // ✅ for ofstream and ifstream
#include "json.hpp"
using json = nlohmann::json;

using namespace std;




class Model{
	public:
		double alpha;
		double gamma;
		double epsilon;

		unordered_map<string, array<double, 7>> qTable; // state key: action array
		// Basically given a state key, which column you chose to act will have a different
		// array value
		// eg : "state_JHGJSDGH: [0.2, 0.3, 0.1, 0.5, 0.9, 0.1, 0.99]"
		// If I wanna know given the state, if I put a coin in 4th columns the 
		// q value will be array[4-1] = array[3] = 0.5

		// action is basically column number

		string encodeState(const vector<vector<int>>& state, int player) {
		    string key(42, '0');
		    int idx = 0;
		    for (int row = 0; row < 6; row++)
		        for (int col = 0; col < 7; col++) {
		            int normalizedCell = state[row][col] * player;
		            key[idx++] = (char)(normalizedCell + 1 + '0');
		        }
		    return key;
		}
		Model(){alpha=0.1; gamma=0.9; epsilon=1.0;}

		double getReward(Board& board, int player, int action){

			vector<vector<int>> next_state = board.nextState(
				board.state, action, player
				);
			Board nextBoard(next_state);

			int winner = nextBoard.getWinner();

			if(winner == player){return 1.0;}
			if(winner == -player){return -1.0;}

			if (nextBoard.isFull()){
				return 0.5;
			}
			return 0.0;
		}

		double maxNextQValue(Board& board, int player, int action){
			vector<vector<int>> next_st = board.nextState(board.state, action, player);
			string next_state_normalized = encodeState(next_st, -player);

			if (qTable.count(next_state_normalized) == 0){
				return 0.0;
			} else {
				array<double, 7>& q_values = qTable[next_state_normalized];
				Board nextBoardObj(next_st);
				double maxVal = -1e18;
				bool hasValidMove = false;
				for (int i=0; i<7; i++){
					if (nextBoardObj.isValidMove(i)) {
						if (q_values[i] > maxVal){
							maxVal = q_values[i];
							hasValidMove = true;
						}
					}
				}
				return hasValidMove ? maxVal : 0.0;
			}
		}

		void updateQValue(Board& board, int player, int action){
			string state_normalized = encodeState(board.state, player);
			if (qTable.count(state_normalized) == 0){
				qTable[state_normalized] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
			}

			double immediate_reward = getReward(board, player, action);
			double next_estimate = 0;
			
			// If the game isn't over, look at the next state
			Board nextBoard(board.nextState(board.state, action, player));
			if (nextBoard.getWinner() == 0 && !nextBoard.isFull()) {
				// The value for me is the negation of the best value for my opponent
				next_estimate = -gamma * maxNextQValue(board, player, action);
			}

			double q_value = qTable[state_normalized][action];
			double new_value = q_value + alpha * (immediate_reward + next_estimate - q_value);
			qTable[state_normalized][action] = new_value;
		}

		int chooseAction(Board& board, int player, double currentEpsilon) {
		    vector<int> validActions;
		    for (int col = 0; col < 7; col++)
		        if (board.isValidMove(col))
		            validActions.push_back(col);

		    if (validActions.empty()) return -1;

		    if ((rand() / (double)RAND_MAX) < currentEpsilon)
		        return validActions[rand() % validActions.size()];

		    string state_normalized = encodeState(board.state, player);
		    if (qTable.count(state_normalized) == 0) {
		        return validActions[rand() % validActions.size()];
		    }

		    auto& qValues = qTable[state_normalized];
		    double bestVal = -1e18;
		    vector<int> bestActions;
		    for (int col : validActions) {
		        if (qValues[col] > bestVal + 1e-9) {
		            bestVal = qValues[col];
		            bestActions.clear();
		            bestActions.push_back(col);
		        } else if (abs(qValues[col] - bestVal) < 1e-9) {
		            bestActions.push_back(col);
		        }
		    }
		    return bestActions[rand() % bestActions.size()];
		}

		void train(int episodes) {
		    double currentEpsilon = this->epsilon;
		    double epsilonDecay = 0.99999; 
		    double epsilonMin = 0.01;

		    for (int ep = 0; ep < episodes; ep++) {
		        Board board;
		        int currentPlayer = 1;

		        if (ep % (episodes/10) == 0) {
		            cout << "Progress: " << (ep*100/episodes) << "% | Epsilon: " << currentEpsilon << " | QTable: " << qTable.size() << endl;
		            if (ep > 0) saveQTable("qtable.json");
		        }

		        while (board.getWinner() == 0 && !board.isFull()) {
		            int action = chooseAction(board, currentPlayer, currentEpsilon);
		            if (action == -1) break;

		            updateQValue(board, currentPlayer, action);
		            board.makeMove(action, currentPlayer);
		            currentPlayer = -currentPlayer;
		        }

		        if (currentEpsilon > epsilonMin) {
		            currentEpsilon *= epsilonDecay;
		        }
		    }
		    cout << "Training complete. Exploring " << qTable.size() << " states." << endl;
		}

		void saveQTable(const string& filename) {
		    json j;
		    for (auto& [key, actions] : qTable) {
		        j[key] = vector<double>(actions.begin(), actions.end());
		    }
		    ofstream file(filename);
		    file << j.dump();  // No indentation = smaller file size
		    cout << "QTable saved to " << filename << endl;
		}

		void loadQTable(const string& filename) {
		    cout << "Opening QTable " << filename << "..." << endl;
		    ifstream file(filename);
		    if (!file.is_open()) {
		        cout << "No saved QTable found, starting fresh." << endl;
		        return;
		    }
		    cout << "Parsing JSON (this may take a minute for large files)..." << endl;
		    try {
		        json j;
		        file >> j;
		        for (auto& [key, actions] : j.items()) {
		            array<double, 7> arr;
		            int i = 0;
		            for (double val : actions) {
		                if (i < 7) arr[i++] = val;
		            }
		            qTable[key] = arr;
		        }
		        cout << "QTable loaded from " << filename << " (" << qTable.size() << " states)" << endl;
		    } catch (...) {
		        cout << "Error loading QTable. Starting fresh." << endl;
		    }
		}

		void play() {
		    Board board;
		    int humanPlayer = 1;    // Human is Red (1)
		    int aiPlayer = -1;      // AI is Blue (-1)
		    int currentPlayer = 1;  // Human goes first

		    cout << "\n=== Connect 4 ===\n";
		    cout << "You are Red (1), AI is Blue (-1)\n";
		    cout << "Columns are numbered 0-6\n\n";

		    while (board.getWinner() == 0 && !board.isFull()) {
		        board.print();

		        int action = -1;

		        if (currentPlayer == humanPlayer) {
		            cout << "Your move (0-6): ";
		            if (!(cin >> action)) {
		                cout << "\nTerminating game.\n";
		                return;
		            }

		            while (action < 0 || action > 6 || !board.isValidMove(action)) {
		                if (cin.fail()) {
		                    cin.clear();
		                    cin.ignore(1000, '\n');
		                }
		                cout << "Invalid move. Try again (0-6): ";
		                if (!(cin >> action)) return;
		            }
		        } else {
		            action = chooseAction(board, aiPlayer, 0.0);
		            cout << "AI plays column: " << action << "\n";
		        }

		        board.makeMove(action, currentPlayer);
		        currentPlayer = -currentPlayer;
		    }

		    // Final board
		    board.print();

		    int winner = board.getWinner();
		    if (winner == humanPlayer)     cout << "🎉 You win!\n";
		    else if (winner == aiPlayer)   cout << "🤖 AI wins!\n";
		    else                           cout << "🤝 It's a draw!\n";
		}
			};

int main() {
    srand(time(0));

    Model model;
    cout << "Loading saved QTable..." << endl;
    model.loadQTable("qtable.json");

    cout << "Starting Training (500,000 episodes)..." << endl;
    model.train(500000);
    model.saveQTable("qtable.json");

    char again = 'y';
    while (true) {
        model.play();
        cout << "Play again? (y/n): ";
        if (!(cin >> again)) break;
        if (again != 'y' && again != 'Y') break;
        cin.ignore(1000, '\n'); 
    }

    return 0;
}