#ifndef  HUFFMANTREE_H
#define HUFFMANTREE_H

#include <string>
#include <cstdint>
#include <unordered_map>
#include <vector>

struct Node {
	uint8_t symbol;
	int freq;
	Node* left;
	Node* right;

	Node(uint8_t s, int f) : symbol(s), freq(f), left(nullptr), right(nullptr) {}	

	Node(int f, Node* l, Node* r): symbol(0), freq(f), left(l), right(r) {}

	bool isLeaf() const {
		return left == nullptr && right == nullptr;
	}
};

#endif // ! HUFFMANTREE_H
