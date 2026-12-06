#pragma once
#include <cstdint>

struct Node {
	unsigned char ch;
	uint64_t freq;

	Node* left;
	Node* right;

	Node(unsigned char c, uint64_t f, Node* l = nullptr, Node* r = nullptr) {
		this->ch = c;
		this->freq = f;
		this->left = l;
		this->right = r;
	}

	bool isLeaf() const {
		return (left == nullptr && right == nullptr);
	}
};