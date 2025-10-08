#include "Tree.hpp"

int main() {
	tree::Tree<int> arr;

	arr.insert(5);
	arr.insert(6);
	arr.insert(2);
	arr.insert(4);
	arr.insert(10);
	arr.insert(14);
	arr.insert(14);

	arr.inorder();

	return 0;
}