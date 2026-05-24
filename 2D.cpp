#include <iostream>
#include <vector>
#include <string>
#include <ranges>
using namespace std;

vector<string> suffix = { "up", "ure" };

bool endWith(auto const& str, auto const& suffix)
{
	if (ranges::size(str) < ranges::size(suffix)) return false;
	return str.rfind(suffix) == (ranges::size(str) - ranges::size(suffix));
}

void deleteBySuffix(auto& text, const auto suffixes)
{
	erase_if(text, [&suffixes](const string& s)
		{
			for (auto const& suff : suffixes)
			{
				if (endWith(s, suff)) return true;
			}
			return false;
		});
}

int main()
{
	vector<string> text =
	{
	 "makeup",
	 "the fire of truth",
	 "nature",
	 "get out",
	 "failure",
	 "stand up",
	 "up and down"
	};
	deleteBySuffix(text, suffix);
	for (auto const& s : text)
	{
		cout << s << endl;
	}
}