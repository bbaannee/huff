#include "Huffman.h"
#include <iostream>
#include <string>

void printUsage(const char* prog) {
    std::cout << "Usage:\n";
    std::cout << "  Compress   : " << prog << " c <input> <output.huff>\n";
    std::cout << "  Decompress : " << prog << " d <input.huff> <output>\n";
    std::cout << "\nExamples:\n";
    std::cout << "  " << prog << " c photo.bmp photo.huff\n";
    std::cout << "  " << prog << " d photo.huff photo_restored.bmp\n";
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printUsage(argv[0]);
        return 1;
    }

    std::string mode = argv[1];
    std::string input = argv[2];
    std::string output = argv[3];

    Huffman h;

    try {
        if (mode == "c") {
            std::cout << "Compressing: " << input << " -> " << output << "\n";
            h.compress(input, output);
            h.printStats();
            std::cout << "Done!\n";
        }
        else if (mode == "d") {
            std::cout << "Decompressing: " << input << " -> " << output << "\n";
            h.decompress(input, output);
            std::cout << "Done! Restored: " << output << "\n";
        }
        else {
            std::cerr << "Unknown mode: " << mode << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}