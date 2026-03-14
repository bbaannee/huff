#include "Huffman.h"
#include <queue>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

// ============================================================
//  PUBLIC API
// ============================================================

void Huffman::compress(const std::string& inputFile, const std::string& outputFile) {
    frequency.clear();
    codes.clear();
    freeTree(root);
    root = nullptr;
    originalSize = 0;
    compressedSize = 0;
    paddingBits = 0;

    std::ifstream in(inputFile, std::ios::binary);
    if (!in)
        throw std::runtime_error("Cannot open input file: " + inputFile);

    std::vector<uint8_t> data(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>()
    );
    originalSize = data.size();

    buildFrequency(data);
    buildTree();
    buildCodes(root, "");

    std::vector<uint8_t> encoded = encode(data);
    writeCompressed(encoded, outputFile);
}

void Huffman::decompress(const std::string& inputFile, const std::string& outputFile) {
    frequency.clear();
    codes.clear();
    freeTree(root);
    root = nullptr;
    originalSize = 0;
    paddingBits = 0;

    std::vector<uint8_t> encoded;
    readCompressed(inputFile, encoded);

    // Rebuild identical tree from frequency table
    buildTree();

    std::vector<uint8_t> decoded = decode(encoded);

    std::ofstream out(outputFile, std::ios::binary);
    if (!out)
        throw std::runtime_error("Cannot open output file: " + outputFile);

    out.write(reinterpret_cast<const char*>(decoded.data()), originalSize);
}

void Huffman::printStats() const {
    std::cout << "\n=== Huffman Stats ===\n";
    std::cout << "Original size   : " << originalSize << " bytes\n";
    std::cout << "Compressed size : " << compressedSize << " bytes\n";
    if (originalSize > 0) {
        double saving = 100.0 * (1.0 - (double)compressedSize / (double)originalSize);
        std::cout << "Space saving    : " << std::fixed << std::setprecision(1) << saving << "%\n";
    }
    std::cout << "Unique symbols  : " << frequency.size() << "\n";
    std::cout << "=====================\n\n";
}

// ============================================================
//  COMPRESSION INTERNALS
// ============================================================

void Huffman::buildFrequency(const std::vector<uint8_t>& data) {
    for (uint8_t byte : data)
        frequency[byte]++;
}

void Huffman::buildTree() {
    // Sort by (freq, symbol) for deterministic tree - same order every run
    std::vector<std::pair<int, uint8_t>> sorted;
    sorted.reserve(frequency.size());
    for (const auto& [symbol, freq] : frequency)
        sorted.push_back({freq, symbol});

    // Sort by frequency first, then by symbol value for tie-breaking
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.first != b.first ? a.first < b.first : a.second < b.second;
    });

    // Comparator: min-heap by freq, tie-break by symbol value
    auto cmp = [](Node* a, Node* b) {
        if (a->freq != b->freq) return a->freq > b->freq;
        return a->symbol > b->symbol;
    };
    std::priority_queue<Node*, std::vector<Node*>, decltype(cmp)> pq(cmp);

    for (const auto& [freq, symbol] : sorted)
        pq.push(new Node(symbol, freq));

    // Edge case: only one unique symbol
    if (pq.size() == 1) {
        Node* only = pq.top(); pq.pop();
        root = new Node(only->freq, only, nullptr);
        return;
    }

    while (pq.size() > 1) {
        Node* left  = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        pq.push(new Node(left->freq + right->freq, left, right));
    }

    root = pq.top();
}

void Huffman::buildCodes(Node* node, const std::string& code) {
    if (!node) return;
    if (node->isLeaf()) {
        // Edge case: single symbol gets code "0"
        codes[node->symbol] = code.empty() ? "0" : code;
        return;
    }
    buildCodes(node->left,  code + "0");
    buildCodes(node->right, code + "1");
}

std::vector<uint8_t> Huffman::encode(const std::vector<uint8_t>& data) {
    std::string bitString;
    bitString.reserve(data.size() * 8);

    for (uint8_t byte : data)
        bitString += codes.at(byte);

    std::vector<uint8_t> encoded;
    uint8_t currentByte = 0;
    int bitCount = 0;

    for (char bit : bitString) {
        currentByte = (currentByte << 1) | (bit == '1' ? 1 : 0);
        bitCount++;
        if (bitCount == 8) {
            encoded.push_back(currentByte);
            currentByte = 0;
            bitCount = 0;
        }
    }

    if (bitCount > 0) {
        paddingBits = static_cast<uint8_t>(8 - bitCount);
        currentByte <<= paddingBits;
        encoded.push_back(currentByte);
    }

    return encoded;
}

void Huffman::writeCompressed(const std::vector<uint8_t>& encoded, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);
    if (!out)
        throw std::runtime_error("Cannot open output file: " + filename);

    // Magic header
    const char magic[4] = { 'B', 'A', 'N', 'E' };
    out.write(magic, 4);

    // Original size
    out.write(reinterpret_cast<const char*>(&originalSize), sizeof(originalSize));

    // Padding bits
    out.write(reinterpret_cast<const char*>(&paddingBits), sizeof(paddingBits));

    // Frequency table
    uint16_t freqCount = static_cast<uint16_t>(frequency.size());
    out.write(reinterpret_cast<const char*>(&freqCount), sizeof(freqCount));
    for (const auto& [symbol, freq] : frequency) {
        out.write(reinterpret_cast<const char*>(&symbol), sizeof(symbol));
        out.write(reinterpret_cast<const char*>(&freq),   sizeof(freq));
    }

    // Encoded data
    uint32_t dataSize = static_cast<uint32_t>(encoded.size());
    out.write(reinterpret_cast<const char*>(&dataSize), sizeof(dataSize));
    out.write(reinterpret_cast<const char*>(encoded.data()), dataSize);

    compressedSize = static_cast<size_t>(out.tellp());
}

// ============================================================
//  DECOMPRESSION INTERNALS
// ============================================================

void Huffman::readCompressed(const std::string& filename, std::vector<uint8_t>& encoded) {
    std::ifstream in(filename, std::ios::binary);
    if (!in)
        throw std::runtime_error("Cannot open compressed file: " + filename);

    // Verify magic header
    char magic[4];
    in.read(magic, 4);
    if (std::string(magic, 4) != "BANE")
        throw std::runtime_error("Not a valid BANE file!");

    in.read(reinterpret_cast<char*>(&originalSize), sizeof(originalSize));
    in.read(reinterpret_cast<char*>(&paddingBits),  sizeof(paddingBits));

    uint16_t freqCount = 0;
    in.read(reinterpret_cast<char*>(&freqCount), sizeof(freqCount));
    for (uint16_t i = 0; i < freqCount; i++) {
        uint8_t symbol; int freq;
        in.read(reinterpret_cast<char*>(&symbol), sizeof(symbol));
        in.read(reinterpret_cast<char*>(&freq),   sizeof(freq));
        frequency[symbol] = freq;
    }

    uint32_t dataSize = 0;
    in.read(reinterpret_cast<char*>(&dataSize), sizeof(dataSize));
    encoded.resize(dataSize);
    in.read(reinterpret_cast<char*>(encoded.data()), dataSize);
}

std::vector<uint8_t> Huffman::decode(const std::vector<uint8_t>& encoded) const {
    std::vector<uint8_t> decoded;
    decoded.reserve(originalSize);
    Node* current = root;

    for (size_t i = 0; i < encoded.size(); i++) {
        uint8_t byte = encoded[i];
        int bits = 8;
        if (i == encoded.size() - 1)
            bits = 8 - paddingBits;

        for (int b = 7; b >= 8 - bits; b--) {
            int bit = (byte >> b) & 1;
            current = (bit == 0) ? current->left : current->right;

            if (current && current->isLeaf()) {
                decoded.push_back(current->symbol);
                current = root;
            }
        }
    }

    return decoded;
}

// ============================================================
//  HELPERS
// ============================================================

void Huffman::freeTree(Node* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}
