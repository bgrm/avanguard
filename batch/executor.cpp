#include "executor.h"

#include "../fsUtils.h"
#include "../parse/boardParser.h"
#include "../solve/forecasterCreator.h"
#include "../solve/diagnoser.h"

#include <iostream>
#include <stdexcept>

namespace
{
	std::string getScreenshotPath()
	{
		if (auto path = FSutils::getNewestPicture())
		{
			std::cout << "found screenshot:\t" << *path << "\n";
			return *path;
		}
			
		else
			throw std::runtime_error("Failed to localize the screenshot");
	}

	void presentBoard(const Board& board)
	{
		int coinsTotal = board.totalCoinsCount();
		int coinsMarked = board.markedCoinsCount();
		int coinsLeft = coinsTotal - coinsMarked;

        std::cout << "Found coins: " << coinsTotal << " (" << coinsMarked << " marked + " << coinsLeft << " left).\n";
		std::cout << "\nPARSED BOARD:\n";
		board.print();
	}

	void logDeterminedCoins(const Board& board, const Diagnoser& diagnoser)
	{
		int coinsTotal = board.totalCoinsCount();
		int coinsCertain = diagnoser.countCertainCoins();
		std::cout << "Out of " << coinsTotal << " total coins " << coinsCertain << " are determined, "
			<< coinsTotal - coinsCertain << " left to determine.\n";
	}

	void presentSolution(Board& board, const CoorsSet& safeFields)
	{
		for (auto& [i, j] : safeFields)
			board.markSafe(i, j);

		std::cout << "\nFOUND SOLUTION:\n";
		board.print();
	}

	void computeForecast(const Diagnoser& diagnoser)
	{
		std::cout << "\nNo solution found, computing probabilities...";

		ForecasterCreator factory(diagnoser);
		Forecaster forecaster = factory.create();

		forecaster.computeForecast();

		std::cout << "\t done:\n";
		forecaster.print();
	}
}

namespace EXECUTION
{
	void run(const std::pair <int, int>& size, int coins, std::string path)
	{
		if (path.empty())
			path = getScreenshotPath();

		BoardParser parser { Image(path) };
		Board board = parser.parseBoard(size, coins);
		presentBoard(board);

		Diagnoser diagnoser(board);
		auto safeFields = diagnoser.run();
		logDeterminedCoins(board, diagnoser);

		if (not safeFields.empty())
			presentSolution(board, safeFields);
		else
			computeForecast(diagnoser);
	}
}
