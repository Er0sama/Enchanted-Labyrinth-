#pragma once
#include <iostream>
using namespace std;
using namespace sf;

template <typename T>
struct Node
{
	T *data;
	Node<T> *left;
	Node<T> *right;
	int height;
};

// Templatized AVL tree class
template <typename T>
class AVLTree
{
private:
	Node<T> *root;

	void deleteroot(Node<T> *node)
	{
		if (root == nullptr)
			return;

		deleteroot(node->left);
		deleteroot(node->right);

		delete node;
	}

	int height(Node<T> *node)
	{
		if (node == nullptr)
			return 0;
		return node->height;
	}

	Node<T> *rightRotate(Node<T> *y)
	{
		Node<T> *x = y->left;
		Node<T> *Temp = x->right;

		x->right = y;
		y->left = Temp;

		y->height = std::max(height(y->left), height(y->right)) + 1;
		x->height = std::max(height(x->left), height(x->right)) + 1;

		return x;
	}

	Node<T> *leftRotate(Node<T> *x)
	{
		Node<T> *y = x->right;
		Node<T> *Temp = y->left;

		y->left = x;
		x->right = Temp;

		x->height = std::max(height(x->left), height(x->right)) + 1;
		y->height = std::max(height(y->left), height(y->right)) + 1;

		return y;
	}

	Node<T> *insert(Node<T> *node, T *data)
	{
		if (node == nullptr)
		{
			Node<T> *newNode = new Node<T>;
			newNode->data = data;
			newNode->left = nullptr;
			newNode->right = nullptr;
			newNode->height = 1;

			return newNode;
		}

		if (data->id < node->data->id)
		{
			// cout << "node id " << node->data->id << " data id " << data->id << " left " << endl;
			node->left = insert(node->left, data);
		}
		else if (data->id > node->data->id)
		{
			// cout << "node id " << node->data->id << " data id " << data->id << " right " << endl;
			node->right = insert(node->right, data);
		}

		node->height = max(height(node->left), height(node->right)) + 1;

		int balance = balanceFactor(node);

		// Left Left Case
		if (balance > 1 && data->id < node->left->data->id)
			return rightRotate(node);

		// Right Right Case
		if (balance < -1 && data->id > node->right->data->id)
			return leftRotate(node);

		// Left Right Case
		if (balance > 1 && data->id > node->left->data->id)
		{
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}

		// Right Left Case
		if (balance < -1 && data->id < node->right->data->id)
		{
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}

		return node;
	}

	Node<T> *deleteNode(Node<T> *node, T *data)
	{
		if (node == nullptr)
			return node;

		if (data->id < node->data->id)
			node->left = deleteNode(node->left, data);
		else if (data->id > node->data->id)
			node->right = deleteNode(node->right, data);
		else
		{
			if (node->left == nullptr)
			{
				Node<T> *temp = node->right;
				node = nullptr;
				node = temp;
			}
			else if (node->right == nullptr)
			{
				Node<T> *temp = node->left;
				node = nullptr;
				node = temp;
			}
			else
			{
				Node<T> *temp = minValueNode(node->right);

				node->data = temp->data;

				node->right = deleteNode(node->right, temp->data);
			}
		}

		if (node == nullptr)
			return node;

		node->height = max(height(node->left), height(node->right)) + 1;

		int balance = balanceFactor(node);

		if (balance > 1 && balanceFactor(node->left) >= 0)
			return rightRotate(node);

		if (balance > 1 && balanceFactor(node->left) < 0)
		{
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}

		if (balance < -1 && balanceFactor(node->right) <= 0)
			return leftRotate(node);

		if (balance < -1 && balanceFactor(node->right) > 0)
		{
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}

		return node;
	}

	Node<T> *minValueNode(Node<T> *node)
	{
		Node<T> *current = node;

		while (current->left != nullptr)
			current = current->left;

		return current;
	}

	int balanceFactor(Node<T> *node)
	{
		if (node == nullptr)
			return 0;
		return height(node->left) - height(node->right);
	}

	void inorderTraversal(Node<T> *node, RenderWindow &window)
	{

		if (node == nullptr)
			return;
		// cout << node->data->id << endl;

		inorderTraversal(node->left, window);
		node->data->draw(window);
		inorderTraversal(node->right, window);
	}

	T *searchNode(Node<T> *Node, int val)
	{
		if (Node == nullptr)
			return nullptr;
		else
		{
			if (Node->data->id == val)
			{
				T *res = Node->data;
				return res;
			}
			else if (val < Node->data->id)
			{
				searchNode(Node->left, val);
			}
			else if (val > Node->data->id)
			{
				searchNode(Node->right, val);
			}
		}
	}

	T *searchNode(Node<T> *node, int x, int y)
	{
		if (node == nullptr)
		{
			return nullptr; // Item not found
		}

		// Perform in-order traversal on left tree
		T *left_result = searchNode(node->left, x, y);
		if (left_result != nullptr)
		{
			return left_result; // Found in the left subtree
		}

		// Check if current node matches the coordinates
		if (node->data->x == x && node->data->y == y)
		{
			return node->data; // Found the item, return its pointer
		}

		// Perform in-order traversal on the right subtree
		T *right_result = searchNode(node->right, x, y);
		if (right_result != nullptr)
		{
			return right_result; // Found in the right subtree
		}
		return nullptr;
	}

public:
	AVLTree() : root(nullptr) {}

	void insert(T *data)
	{
		root = insert(root, data);
	}

	void deleteNode(T *data)
	{
		root = deleteNode(root, data);
	}

	void draw_items(RenderWindow &window)
	{
		inorderTraversal(root, window);
	}

	T *search(int x, int y)
	{
		T *temp = searchNode(root, x, y);
		return temp;
	}
	T *search(int val)
	{
		T *temp = searchNode(root, val);
		return temp;
	}
	~AVLTree()
	{
		deleteroot(root);
	}
};
