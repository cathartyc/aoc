#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {

	unordered_map<unsigned long, unsigned> ids {};
	{
		ifstream input("../inputs/input-01.txt");
		string line;
		while(getline(input, line)) {
			const unsigned long id {stoul(line)};
			if (ids.contains(id)) {
				ids.at(id)++;
			} else {
				ids.insert({id, 1u});
			}
		}
	}

	vector<pair<unsigned, unsigned long>> reverse_ids;
	reverse_ids.reserve(ids.size());

	for (const auto &[id, val]: ids) {
		const auto pos = lower_bound(
				reverse_ids.begin(),
				reverse_ids.end(),
				val,
				[](const auto &entry, auto v) {
					/// part 1
					return entry.first > v;
					/// part 2
					// return entry.first < v;
				}
		);
		reverse_ids.insert(pos, {val, id});
	}

	unsigned long val = 1;
	for (size_t i = 0; i < 3; i++) {
		val *= reverse_ids.at(i).second;
	}

	cout << "The product of the three most-something IDs is " << val << "\n";
	return 0;
}
