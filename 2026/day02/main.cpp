#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unordered_map>

using namespace std;

const unordered_map<char, unsigned> pattern {
	{'r', 0},
	{'o', 1},
	{'y', 2},
	{'g', 3},
	{'b', 4},
	{'v', 5}
};

unsigned part_1(const string &program) {
	unsigned distance { 0 };
	char curr_waypoint { 'r' };
	unsigned current_idx = pattern.at(curr_waypoint);

	for (const auto &new_waypoint : program) {
	// imagine having the characters disposed as
	//
	//		0	1	2	3	4	5 |	6	7	8	9	10	11
	//		R	O	Y	G	B	V |	R	O	Y	G	B	V
	//
	// we always keep track of the index between [0,5] and get 3 scenarios:
	// - new_idx == current_idx => maximum distance
	// - new_idx > current_idx => difference
	// - new_idx < current_idx
	//   => this crosses the pattern barrier!
	//   But using the extended pattern above, we can just increment the new
	//   index to lie on the extended part and check again.
		unsigned new_idx = pattern.at(new_waypoint);
		if (new_idx == current_idx) {
			distance += pattern.size();
		} else {
			distance += new_idx > current_idx
				? new_idx - current_idx
				: pattern.size() + new_idx - current_idx;
			curr_waypoint = new_waypoint;
			current_idx = new_idx;
		}
	}
	return distance;
}

unsigned part_2(const string &program) {
	// there is only one clear way to maximize distance: the robot
	// must first go through all the red instructions, then it must
	// follow the reverse pattern order (v, b, g, y, o).
	//
	// Going from equal waypoints icrements the distance by 6 (the maximum),
	// while reaching for the next waypoint type (so r -> v, v -> b etc.)
	// increments the distance by a lesser value. This is not necessarily 5,
	// since some waypoint instruction could be absent from the program.

	// upper bound: |instructions| x max(movement)
	// only happening if program = 'rrrr...r'
	unsigned distance = program.length()*pattern.size();

	// start from r
	unsigned old_idx { pattern.at('r') };
	for (const auto &wp : string{"vbgyo"} ) { // r excluded
		const auto new_idx = pattern.at(wp);
		if (program.contains(wp)) {
			// remove an a->a transition
			distance -= pattern.size();
			// add an a->b transition instead
			distance += new_idx > old_idx
				? new_idx - old_idx
				: pattern.size() + new_idx - old_idx;
			// track the new idx
			old_idx = new_idx;
		}
	}

	return distance;
}

int main() {

	string line;
	{
		filesystem::path input_filename { "../inputs/input-02.txt" };
		ifstream input(input_filename);
		if (input.fail()) {
			cout << input_filename << " could not be read.\n";
			exit(1);
		}
		getline(input, line);
	}

	cout << "[part 1] " << part_1(line) << "\n";
	cout << "[part 2] " << part_2(line) << "\n";
	return 0;
}
