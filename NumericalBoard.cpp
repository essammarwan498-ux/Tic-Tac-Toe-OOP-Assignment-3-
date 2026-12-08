#include "NumericalBoard.h"
#include <algorithm>
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard(): bgf::Board<int>(3, 3, BLANK) {
	used.fill(false);
}

bool NumericalBoard::update_board(const bgf::Move<int>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	int num = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
	if (num < 1 || num > 9 || used[num]) return false;
	if ((n_moves % 2 == 0 && num % 2 == 0) || (n_moves % 2 == 1 && num % 2 != 0)) return false;
	board[x][y] = num;
	used[num] = true;
	++n_moves;
	return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const
{
	auto wins = [](int a, int b, int c) {
		return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
		};

	for (int i = 0; i < 3; ++i) {
		if (wins(board[i][0], board[i][1], board[i][2]) ||
			wins(board[0][i], board[1][i], board[2][i])) {
			return true;
		}
	}

	return wins(board[0][0], board[1][1], board[2][2]) ||
		wins(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const
{
	return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
	return std::make_unique<NumericalBoard>(*this);
}
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
	std::vector<bgf::Move<int>> moves;
	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == BLANK) {
				for (int n = 1; n <= 9; ++n) {
					if (!used[n] && (n % 2 == symbol % 2)) {
						moves.emplace_back(i, j, n);
					}
				}
			}
		}
	}
	return moves;
}
	
NumericalConsoleUI::NumericalConsoleUI():bgf::ConsoleUI<int>(3)
{}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players()
{
	auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		switch (type) {
		case bgf::PlayerType::RANDOM:
			return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
		case bgf::PlayerType::HUMAN:
		default:
			return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
		}
		};
	return {
	create_player("Player 1 (Odd)", 1),
	create_player("Player 2 (Even)", 2)
	};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player)
{
	int x, y, num;

	if (player.get_symbol() % 2 == 1) {
		std::cout << "\n" << player.get_name()
			<< " (Odd: 1, 3, 5, 7, 9), enter x, y (0 to 2) and your number: ";
	}
	else {
		std::cout << "\n" << player.get_name()
			<< " (Even: 2, 4, 6, 8), enter x, y (0 to 2) and your number: ";
	}

	while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
	}

	return bgf::Move<int>(x, y, num);
}
