#include <ranges>
#include <iostream>
#include <iomanip>
#include <array>
#include <vector>
using namespace std;

bool isRectangl(auto const& matrix)
{
	auto it = ranges::begin(matrix);
	auto const end = ranges::end(matrix);
	if (it == end) return false;
	auto const cols = ranges::size(*it);
	while (++it != end)
	{
		if (ranges::size(*it) != cols)
		{
			return false;
		}
	}
	return true;
}

bool isSquare(auto const& matrix)
{
	if (!isRectangl(matrix))
	{
		return false;
	}
	auto cols = ranges::size(*ranges::begin(matrix));
	auto rows = ranges::size(matrix);
	if (rows == cols) return true;
	return false;
}

bool cosMatrix(auto const& matrix)
{
	if (isSquare(matrix) == false)
	{
		return false;
	}
	for (size_t i = 0;i < ranges::size(matrix); i++)
	{
		for (size_t j = 0; j < ranges::size(*ranges::begin(matrix));j++)
		{
			if (matrix[i][j] == -matrix[j][i])
				continue;
			else
				break;
		}
	}
	return true;
}

int main()
{
	vector<vector<int>> matrix = {
		{0,-1,2},
		{1,0,-3},
		{-2,-3,0}
	};
	cout << cosMatrix(matrix);
}