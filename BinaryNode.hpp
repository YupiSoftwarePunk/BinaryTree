#pragma once

template<typename T>
class BinaryNode
{
public:
    T value;        
    BinaryNode<T>* parent;
    BinaryNode<T>* left;
    BinaryNode<T>* right;

    BinaryNode() : value(T()), left(nullptr), right(nullptr), parent(nullptr) {}

    BinaryNode(T val) : value(val), left(nullptr), right(nullptr), parent(nullptr) {}

    BinaryNode(T val, BinaryNode<T>* leftChild, BinaryNode<T>* rightChild, BinaryNode<T>* parentNode)
        : value(val), left(leftChild), right(rightChild), parent(parentNode) {}

};

