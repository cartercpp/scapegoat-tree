#include <print>
#include <cstdlib>
#include "scapegoat_tree.hpp"

int main()
{
	scapegoat_tree<int> tree;
	for (int i = 0; i < 8; ++i)
		tree.insert(rand());

	std::println("{}", tree.to_vector());
}