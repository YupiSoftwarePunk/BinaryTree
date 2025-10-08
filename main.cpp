#include <iostream>
#include "BinaryNode.hpp"
#include "BinaryTree.hpp"


int main()
{
	BinaryTree<int> tree;

	tree.Insert(77);
	tree.Insert(77);
	tree.Insert(55);
	tree.Insert(22);
	tree.Insert(100);

	std::cout << "\n" << tree.Find(55);

	std::cout << "\n" << tree.Remove(59);


	std::vector<int> arr = tree.SimmetricSort();

	std::cout << "\n\n";
	for (int i = 0; i < arr.size(); i++)
	{
		std::cout << arr[i] << " ";
	}

	return 0;
}