#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

vector<string> stringSplit(string const& input)
{
	vector<string> splt;
	string current_word = "";
	for (char const ch : input)
	{
		if (isspace(ch))
		{
			if (!current_word.empty())
			{
				splt.push_back(current_word);
				current_word.clear();
			}
		}
		else
			current_word.push_back(ch);
	}
	splt.push_back(current_word);
	return splt;
}

int main()
{
	string a = { "hello world" };
	vector<string> splt = stringSplit(a);
	for (auto a : splt)
	{
		cout << a << "\n";
	}
}