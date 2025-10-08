#ifndef _TREE_HPP_
#define _TREE_HPP_

#include <iostream>
#include <stdexcept>

namespace tree {
	template<typename T>
	class Tree {
	public:
		struct Node
		{
			T data;
			Node* left;
			Node* right;

			Node(T value) : data(value), left(nullptr), right(nullptr) {}
		};

		Tree() : root(nullptr) {}

		void insert(const T& value) {
			root = insertRecursive(root, value);
		}

		Node& getNode(const T& value) {
			Node* node = findNodeRecursive(root, value);
			if (node == nullptr) {
				throw std::runtime_error("Node with given value not found");
			}
			return *node;
		}

		void inorder() const {
			std::cout << "Inorder: ";
			inorderRecursive(root);
			std::cout << "\n";
		}

	private:
		Node* root;

		Node* insertRecursive(Node* node, const T& value) {
			if (node == nullptr) {
				return new Node(value);
			}

			if (value < node->data) {
				node->left = insertRecursive(node->left, value);
			}
			else if (value > node->data) {
				node->right = insertRecursive(node->right, value);
			}

			return node;
		}

		Node* findNodeRecursive(Node* node, const T& value) const {
			if (node == nullptr) {
				return nullptr;
			}

			if (value == node->data) {
				return node;
			}
			else if (value < node->data) {
				return findNodeRecursive(node->left, value);
			}
			else {
				return findNodeRecursive(node->right, value);
			}
		}

		Node* removeRecursive(Node* node, const T& value) {
			if (node == nullptr) {
				return nullptr;
			}

			if (value < node->data) {
				node->left = removeRecursive(node->left, value);
			}
			else if (value > node->data) {
				node->right = removeRecursive(node->right, value);
			}
			else {
				if (node->left == nullptr) {
					Node* temp = node->right;
					delete node;
					return temp;
				}
				else if (node->right == nullptr) {
					Node* temp = node->left;
					delete node;
					return temp;
				}

				Node* temp = findMin(node->right);
				node->data = temp->data;
				node->right = removeRecursive(node->right, temp->data);
			}

			return node;
		}

		void inorderRecursive(const Node* node) const {
			if (node == nullptr) return;
			inorderRecursive(node->left);
			std::cout << node->data << " ";
			inorderRecursive(node->right);
		}
	};
}

#endif // !_TREE_HPP_
