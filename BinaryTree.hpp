#pragma once
#include "BinaryNode.hpp"
#include <vector>

template<typename T>
class BinaryTree
{
public:
	BinaryTree() : root_(nullptr) {}	

	void Insert(T value)
	{
		BinaryNode<T>* newNode = new BinaryNode<T>(value);

		if (root_ == nullptr)
		{
			root_ = newNode;
			std::cout << "\nvalue " << value << " became the root";
			return;
		}

		BinaryNode<T>* current = root_;
		BinaryNode<T>* parent = nullptr;

		while (current != nullptr)
		{
			parent = current;

			if (value < current->value)
			{
				current = current->left;
				std::cout << "\nvalue " << value << " turned left";
			}
			else
			{
				current = current->right;
				std::cout << "\nvalue " << value << " turned right";
			}
		}

		newNode->parent = parent;

		if (value < parent->value) 
		{
			parent->left = newNode;
			std::cout << "\nvalue " << value << " became left parent";
		}
		else 
		{
			parent->right = newNode;
			std::cout << "\nvalue " << value << " became right parent";
		}
	}



	BinaryNode<T>* Find(T value)
	{
		return FindRecursive(root_, value);
	}


	bool Remove(T value)
	{
		BinaryNode<T>* nodeToDelete = Find(value);
		if (nodeToDelete == nullptr) 
		{
			return false;
		}

		bool isRoot = (nodeToDelete->parent == nullptr);
		bool isLeftChild = !isRoot && (nodeToDelete->parent->left == nodeToDelete);
		bool isRightChild = !isRoot && (nodeToDelete->parent->right == nodeToDelete);

		BinaryNode<T>* replacement = FindReplacement(nodeToDelete, isRoot, isLeftChild, isRightChild);

		if (replacement != nullptr) 
		{
			PerformReplacement(nodeToDelete, replacement);
		}
		else 
		{
			RemoveNodeWithoutReplacement(nodeToDelete, isRoot, isLeftChild, isRightChild);
		}

		delete nodeToDelete;
		return true;
	}



	std::vector<T> SimmetricSort()
	{
		std::vector<T> result;
		Sort(root_, result);
		return result;
	}


private:
	BinaryNode<T>* root_;


	BinaryNode<T>* FindRecursive(BinaryNode<T>* node, T value)
	{
		if (node == nullptr || node->value == value) 
		{
			return node;
		}

		if (value < node->value) 
		{
			return FindRecursive(node->left, value);
		}
		else
		{
			return FindRecursive(node->right, value);
		}
	}



	BinaryNode<T>* FindReplacement(BinaryNode<T>* node, bool isRoot, bool isLeftChild, bool isRightChild)
	{
		if (isRoot)
		{
			return FindLargestInSubtree(node->left);
		}
		else if (isRightChild)
		{
			BinaryNode<T>* replacement = FindLargestInSubtree(node->left);
			if (replacement == nullptr) 
			{
				replacement = FindSmallestInSubtree(node->right);
			}
			return replacement;
		}
		else if (isLeftChild)
		{
			BinaryNode<T>* replacement = FindSmallestInSubtree(node->right);
			if (replacement == nullptr) 
			{
				replacement = FindLargestInSubtree(node->left);
			}
			return replacement;
		}

		return nullptr;
	}


	BinaryNode<T>* FindLargestInSubtree(BinaryNode<T>* node)
	{
		if (node == nullptr) return nullptr;

		BinaryNode<T>* current = node;
		while (current->right != nullptr) 
		{
			current = current->right;
		}
		return current;
	}


	BinaryNode<T>* FindSmallestInSubtree(BinaryNode<T>* node)
	{
		if (node == nullptr) return nullptr;

		BinaryNode<T>* current = node;
		while (current->left != nullptr) 
		{
			current = current->left;
		}
		return current;
	}



	void PerformReplacement(BinaryNode<T>* oldNode, BinaryNode<T>* newNode)
	{
		DisconnectFromParent(newNode);

		newNode->parent = oldNode->parent;
		newNode->left = (oldNode->left == newNode) ? nullptr : oldNode->left;
		newNode->right = (oldNode->right == newNode) ? nullptr : oldNode->right;

		if (oldNode->parent != nullptr)
		{
			if (oldNode->parent->left == oldNode) 
			{
				oldNode->parent->left = newNode;
			}
			else 
			{
				oldNode->parent->right = newNode;
			}
		}
		else 
		{
			root_ = newNode;
		}

		if (oldNode->left != nullptr && oldNode->left != newNode) 
		{
			oldNode->left->parent = newNode;
		}
		if (oldNode->right != nullptr && oldNode->right != newNode) 
		{
			oldNode->right->parent = newNode;
		}
	}


	void DisconnectFromParent(BinaryNode<T>* node)
	{
		if (node->parent != nullptr) 
		{
			if (node->parent->left == node) 
			{
				node->parent->left = nullptr;
			}
			else if (node->parent->right == node) 
			{
				node->parent->right = nullptr;
			}
		}
	}


	void RemoveNodeWithoutReplacement(BinaryNode<T>* node, bool isRoot, bool isLeftChild, bool isRightChild)
	{
		if (isRoot) 
		{
			root_ = nullptr;
		}
		else if (isLeftChild) 
		{
			node->parent->left = nullptr;
		}
		else if (isRightChild) 
		{
			node->parent->right = nullptr;
		}
	}




	void Sort(BinaryNode<T>* node, std::vector<T>& result)
	{
		if (node != nullptr) 
		{
			Sort(node->left, result);
			result.push_back(node->value);
			Sort(node->right, result);
		}
	}
};