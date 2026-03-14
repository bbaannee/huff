#ifndef HUFFMAN_H
#define HUFFMAN_H

#include "HuffmanTree.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <cstdint>


class Huffman {
public:
	void compress(const std::string& inputFile, const std::string& outputFile);
	void decompress(const std::string& inputFile, const std::string& outputFile);
	void printStats() const;
private:
	//Compresion
	void buildFrequency(const std::vector<uint8_t>& data);
	void buildTree();
	void buildCodes(Node* node, const std::string& code);
	std::vector<uint8_t> encode(const std::vector<uint8_t>& data);
	void writeCompressed(const std::vector<uint8_t>& compressedData, const std::string& outputFile);

	//Decompression

	void readCompressed(const std::string& inputFile, std::vector<uint8_t>& compressedData);
	std::vector<uint8_t> decode(const std::vector<uint8_t>& encoded) const;

	//Helper functions
	void freeTree(Node* node);

	Node* root = nullptr;
	std::unordered_map<uint8_t, std::string> codes;
	std::unordered_map<uint8_t, int> frequency;

	size_t originalSize = 0;
	size_t compressedSize = 0;
	uint8_t paddingBits = 0;
};
#endif 