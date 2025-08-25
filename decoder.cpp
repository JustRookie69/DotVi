#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <zlib.h>
#include <cstring>

// Compression header structure
struct CompressedHeader {
    uint32_t originalSize;    // Size before compression
    uint32_t compressedSize;  // Size after compression
};

// bgdf compact header structure 
struct bgdfHeader {
    char magic[4];         // "BGPD"
    uint8_t version;       // Format version
    uint8_t flags;         // Compression/feature flags
    uint16_t blockCount;   // Number of content blocks
    float pageWidth;       // Page width
    float pageHeight;      // Page height
    uint8_t gridResX;      // Base grid resolution X (scaled by 4)
    uint8_t gridResY;      // Base grid resolution Y (scaled by 4)
};

// Block type enums
enum BlockType {
    BLOCK_PARAGRAPH = 0,
    BLOCK_HEADER = 1,
    BLOCK_FOOTER = 2,
    BLOCK_TABLE = 3,
    BLOCK_IMAGE = 4,
    BLOCK_LIST = 5,
    BLOCK_UNKNOWN = 255
};

// Compact block structure
struct CompactBlock {
    uint8_t id;
    uint8_t type;
    uint8_t x1, y1, x2, y2;
    uint16_t contentIndex;
};

// Huffman node for decoding
struct HuffmanNode {
    char character;
    HuffmanNode *left, *right;
    
    HuffmanNode(char c = '\0') : character(c), left(nullptr), right(nullptr) {}
    ~HuffmanNode() {
        delete left;
        delete right;
    }
};

// Decompress data with zlib
std::string decompressZlib(const std::string& compressedData) {
    if (compressedData.size() < sizeof(CompressedHeader)) {
        std::cerr << "Invalid compressed data format" << std::endl;
        return "";
    }
    
    const CompressedHeader* header = reinterpret_cast<const CompressedHeader*>(compressedData.data());
    uint32_t originalSize = header->originalSize;
    uint32_t compressedSize = header->compressedSize;
    
    std::vector<Bytef> decompressedData(originalSize);
    uLongf decompressedLength = originalSize;
    
    int result = uncompress(
        decompressedData.data(),      // Destination
        &decompressedLength,          // Destination length
        (const Bytef*)(compressedData.data() + sizeof(CompressedHeader)), // Source
        compressedSize                // Source length
    );
    
    if (result != Z_OK) {
        std::cerr << "Error decompressing data: " << result << std::endl;
        return "";
    }
    
    return std::string(reinterpret_cast<char*>(decompressedData.data()), decompressedLength);
}

// Deserialize Huffman tree from binary data
HuffmanNode* deserializeTree(const uint8_t* data, size_t& offset) {
    if (data[offset] == 1) {  // Leaf node
        offset++;
        char c = data[offset++];
        return new HuffmanNode(c);
    } else {  // Internal node
        offset++;
        HuffmanNode* node = new HuffmanNode();
        node->left = deserializeTree(data, offset);
        node->right = deserializeTree(data, offset);
        return node;
    }
}

// Decode Huffman-encoded text
std::string decodeHuffman(const std::vector<uint8_t>& encoded, size_t bitCount, HuffmanNode* root) {
    std::string decoded;
    HuffmanNode* current = root;
    
    for (size_t i = 0; i < bitCount; i++) {
        size_t byteIndex = i / 8;
        size_t bitIndex = 7 - (i % 8);  // MSB first
        
        bool bit = (encoded[byteIndex] & (1 << bitIndex)) != 0;
        
        if (bit) {
            current = current->right;
        } else {
            current = current->left;
        }
        
        if (!current->left && !current->right) {  // Leaf node
            decoded += current->character;
            current = root;
        }
    }
    
    return decoded;
}

// Get block type name
std::string getBlockTypeName(uint8_t type) {
    switch (type) {
        case BLOCK_PARAGRAPH: return "Paragraph";
        case BLOCK_HEADER: return "Header";
        case BLOCK_FOOTER: return "Footer";
        case BLOCK_TABLE: return "Table";
        case BLOCK_IMAGE: return "Image";
        case BLOCK_LIST: return "List";
        default: return "Unknown";
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <bgdf_file>" << std::endl;
        return 1;
    }
    
    std::string filename = argv[1];
    std::ifstream file(filename, std::ios::binary);
    
    if (!file) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        return 1;
    }
    
    // Read the entire file
    file.seekg(0, std::ios::end);
    size_t fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::string fileData(fileSize, '\0');
    file.read(&fileData[0], fileSize);
    file.close();
    
    std::cout << "Reading bgdf file: " << filename << " (" << fileSize << " bytes)" << std::endl;
    
    // Decompress if needed (assuming file starts with zlib-compressed data)
    std::string decompressedData = decompressZlib(fileData);
    if (decompressedData.empty()) {
        std::cerr << "Failed to decompress file. It may not be compressed or it uses a different format." << std::endl;
        return 1;
    }
    
    // Parse the bgdf header
    if (decompressedData.size() < sizeof(bgdfHeader)) {
        std::cerr << "Invalid file: too small for header" << std::endl;
        return 1;
    }
    
    const bgdfHeader* header = reinterpret_cast<const bgdfHeader*>(decompressedData.data());
    
    // Verify magic bytes
    if (memcmp(header->magic, "BGPD", 4) != 0) {
        std::cerr << "Invalid file: incorrect magic bytes" << std::endl;
        return 1;
    }
    
    // Display document information
    std::cout << "\n=== bgdf Document Information ===\n";
    std::cout << "Version: " << (int)header->version << std::endl;
    std::cout << "Flags: 0x" << std::hex << (int)header->flags << std::dec << std::endl;
    std::cout << "Page Count: 1" << std::endl;
    std::cout << "Page Size: " << header->pageWidth << " x " << header->pageHeight << " points" << std::endl;
    std::cout << "Grid Resolution: " << (int)header->gridResX * 4 << " x " << (int)header->gridResY * 4 << std::endl;
    std::cout << "Block Count: " << header->blockCount << std::endl;
    
    // Process blocks
    size_t offset = sizeof(bgdfHeader);
    std::vector<CompactBlock> blocks;
    
    std::cout << "\n=== Content Blocks ===\n";
    for (uint16_t i = 0; i < header->blockCount; i++) {
        if (offset + sizeof(CompactBlock) > decompressedData.size()) {
            std::cerr << "Error: Unexpected end of data while reading blocks" << std::endl;
            break;
        }
        
        const CompactBlock* block = reinterpret_cast<const CompactBlock*>(decompressedData.data() + offset);
        blocks.push_back(*block);
        
        std::cout << "Block " << (int)block->id << ": Type=" << getBlockTypeName(block->type)
                  << ", Position=(" << (int)block->x1 << "," << (int)block->y1 << ")-("
                  << (int)block->x2 << "," << (int)block->y2 << ")" << std::endl;
        
        offset += sizeof(CompactBlock);
    }
    
    // Read dictionary size
    if (offset + sizeof(uint16_t) > decompressedData.size()) {
        std::cerr << "Error: Unexpected end of data while reading dictionary size" << std::endl;
        return 1;
    }
    
    uint16_t dictSize = *reinterpret_cast<const uint16_t*>(decompressedData.data() + offset);
    offset += sizeof(uint16_t);
    
    std::cout << "\nDictionary Size: " << dictSize << " entries" << std::endl;
    
    // Read Huffman tree
    if (offset + sizeof(uint16_t) > decompressedData.size()) {
        std::cerr << "Error: Unexpected end of data while reading Huffman tree size" << std::endl;
        return 1;
    }
    
    uint16_t treeSize = *reinterpret_cast<const uint16_t*>(decompressedData.data() + offset);
    offset += sizeof(uint16_t);
    
    if (offset + treeSize > decompressedData.size()) {
        std::cerr << "Error: Unexpected end of data while reading Huffman tree" << std::endl;
        return 1;
    }
    
    // Deserialize the Huffman tree
    size_t treeOffset = 0;
    HuffmanNode* huffmanRoot = deserializeTree(
        reinterpret_cast<const uint8_t*>(decompressedData.data() + offset), 
        treeOffset
    );
    
    offset += treeSize;
    
    // Read encoded text
    if (offset + sizeof(uint32_t) > decompressedData.size()) {
        std::cerr << "Error: Unexpected end of data while reading encoded text size" << std::endl;
        delete huffmanRoot;
        return 1;
    }
    
    uint32_t textSize = *reinterpret_cast<const uint32_t*>(decompressedData.data() + offset);
    offset += sizeof(uint32_t);
    
    if (offset + textSize > decompressedData.size()) {
        std::cerr << "Error: Unexpected end of data while reading encoded text" << std::endl;
        delete huffmanRoot;
        return 1;
    }
    
    // Read the encoded text data
    std::vector<uint8_t> encodedText(textSize);
    memcpy(encodedText.data(), decompressedData.data() + offset, textSize);
    offset += textSize;
    
    // Calculate total bits in the encoded text (rough approximation)
    size_t bitCount = textSize * 8;
    
    // Decode the text
    std::string decodedText = decodeHuffman(encodedText, bitCount, huffmanRoot);
    
    // Split the decoded text into dictionary entries
    std::vector<std::string> dictionary;
    size_t pos = 0, lastPos = 0;
    
    while ((pos = decodedText.find('\n', lastPos)) != std::string::npos) {
        dictionary.push_back(decodedText.substr(lastPos, pos - lastPos));
        lastPos = pos + 1;
    }
    
    // Display content samples
    std::cout << "\n=== Content Samples ===\n";
    int sampleCount = std::min(5, (int)dictionary.size());
    for (int i = 0; i < sampleCount; i++) {
        std::string sample = dictionary[i];
        if (sample.length() > 80) {
            sample = sample.substr(0, 77) + "...";
        }
        std::cout << "Entry " << i << ": \"" << sample << "\"" << std::endl;
    }
    
    // Show file compression statistics
    double compressionRatio = static_cast<double>(decompressedData.size()) / fileSize;
    std::cout << "\n=== Compression Statistics ===\n";
    std::cout << "Original bgdf Size: " << decompressedData.size() << " bytes" << std::endl;
    std::cout << "Compressed Size: " << fileSize << " bytes" << std::endl;
    std::cout << "Compression Ratio: " << compressionRatio << ":1 (";
    std::cout << (100.0 - (fileSize * 100.0 / decompressedData.size())) << "% reduction)" << std::endl;
    
    // Clean up
    delete huffmanRoot;
    
    std::cout << "\nbgdf file analysis complete.\n";
    return 0;
}