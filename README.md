# Huffman Compressor

A lossless file compressor built from scratch in C++17 using the **Huffman coding** algorithm.

![Build](https://github.com/bbaannee/huffman/actions/workflows/build.yml/badge.svg)

## How It Works

1. **Frequency analysis** — counts how many times each byte appears in the file
2. **Build tree** — constructs a binary tree where frequent bytes get shorter paths
3. **Generate codes** — each byte gets a unique binary code based on its path in the tree
4. **Encode** — replaces each byte with its Huffman code, packs bits into bytes
5. **Write** — saves the frequency table + encoded data to a `.huff` file

Decompression rebuilds the identical tree from the saved frequency table, then decodes bit by bit.

### File Format (`.huff`)

```
[BANE - 4B]
[original size - 8B]
[padding bits - 1B]
[symbol count - 2B]
  [symbol - 1B] [frequency - 4B] ...
[encoded data size - 4B]
[encoded data]
```

## Usage

```bash
# Compress
huffman c input.txt output.huff

# Decompress
huffman d output.huff restored.txt
```

## Build

```bash
cmake -B build -S .
cmake --build build
./build/huffman c myfile.txt myfile.huff
```

## Performance

Huffman works best on files with uneven byte distribution — text files, log files, BMP images.

| File type   | Typical saving |
|-------------|----------------|
| Text        | 40–60%         |
| BMP image   | 30–50%         |
| ZIP / JPEG  | ~0% (already compressed) |

## Project Structure

```
.
├── include/
│   ├── Huffman.h
│   └── HuffmanTree.h
├── src/
│   ├── Huffman.cpp
│   └── main.cpp
└── CMakeLists.txt
```
