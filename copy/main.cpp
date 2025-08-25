// #include <poppler-document.h>
// #include <poppler-page.h>
// #include <poppler-page-renderer.h>
// #include <iostream>
// #include <memory>
// #include <string>
// #include <vector>
// #include <map>
// #include <set>
// #include <algorithm>
// #include <cmath>
// #include <numeric>
// #include <unordered_map>
// #include <sstream>
// #include <fstream>      
// #include <queue>
// #include <zlib.h> 

// // Structure to hold text element information
// struct TextElement {
//     std::string text;
//     poppler::rectangle<double> bounds;
//     std::string fontName;          // Added for grid implementation
//     double fontSize;               // Added for grid implementation
//     std::string colorHex;          // Added for grid implementation
// };

// struct PageAnalysis {
//     double textDensity;           // Percentage of page covered by text
//     double imageDensity;          // Percentage of page covered by images (estimated)
//     double whitespaceDensity;     // Percentage of page that is whitespace
//     bool hasTable;                // Whether tables are detected
//     bool hasForm;                 // Whether form elements are detected
//     std::string contentType;      // Classification of content
//     int columnCount;              // Estimated number of columns
//     std::vector<std::pair<double, int>> horizontalAlignments; // X-coordinates with frequency
//     std::vector<std::pair<double, int>> verticalAlignments;   // Y-coordinates with frequency
// };


// // Structure to hold image element information
// struct ImageElement {
//     poppler::rectangle<double> bounds;
//     bool isVector;                 // Is this a vector graphic?
// };

// // Forward declaration of layout analysis results
// struct PageAnalysis;

// // Cell structure for virtual grid
// struct Cell {
//     // Core content
//     std::string content;                // Text content or image reference
    
//     // Visual properties
//     double fontSize;                    // Font size in points
//     std::string fontName;               // Font name/family
//     std::string fontStyle;              // Bold, italic, etc.
//     std::string colorHex;               // Text color
//     double opacity;                     // Text opacity (default 1.0)
    
//     // Layout information
//     bool isWhitespace;                  // Is this cell empty/whitespace?
//     double baselineY;                   // Text baseline Y position
    
//     // Element type flags
//     bool hasImage;                      // Cell contains image data
//     bool hasVector;                     // Cell contains vector graphics
    
//     // Semantic content flags
//     bool isHeader;                      // Is header text
//     bool isFooter;                      // Is footer text
//     bool isTableCell;                   // Part of a table
//     bool isParagraph;                   // Part of a paragraph
//     bool isList;                        // Part of a list
//     bool isCaption;                     // Image or table caption
    
//     // Structural relations
//     int blockId;                        // Logical block this cell belongs to
//     int flowId;                         // Reading flow sequence number
    
//     // For connected components
//     std::vector<std::pair<int, int>> connectedCells;
    
//     // For multi-resolution analysis
//     int cellLevel;                      // Grid level (0=coarse, higher=finer)
    
//     // Compression hints
//     bool isDuplicate;                   // Duplicate content of another cell
//     int repetitionCount;                // How many times this pattern repeats
    
//     // Constructor with defaults
//     Cell() : 
//         content(""),
//         fontSize(0),
//         fontName(""),
//         fontStyle(""),
//         colorHex("#000000"),
//         opacity(1.0),
//         isWhitespace(true),
//         baselineY(0),
//         hasImage(false),
//         hasVector(false),
//         isHeader(false),
//         isFooter(false),
//         isTableCell(false),
//         isParagraph(false),
//         isList(false),
//         isCaption(false),
//         blockId(-1),
//         flowId(-1),
//         cellLevel(0),
//         isDuplicate(false),
//         repetitionCount(1) {}
// };

// // Block structure for content grouping
// struct ContentBlock {
//     int id;
//     int x1, y1, x2, y2;           // Grid coordinates for block
//     std::string blockType;         // header, paragraph, table, image, etc
//     double complexity;             // Complexity metric for determining detail grid need
//     std::vector<std::pair<int, int>> cellCoordinates; // List of cells in this block
// };

// // Binary format structures
// // Update your bgdfHeader structure with these additional fields
// struct bgdfHeader {
//     char magic[4];        // "BGPD"
//     uint8_t version;      // Format version
//     uint8_t flags;        // Compression/feature flags
//     uint16_t pageCount;   // Number of pages
//     float pageWidth;      // Page width in points
//     float pageHeight;     // Page height in points
//     uint16_t gridResX;    // Base grid resolution X
//     uint16_t gridResY;    // Base grid resolution Y
//     uint16_t blockResX;   // Block grid resolution X
//     uint16_t blockResY;   // Block grid resolution Y
//     uint16_t blockCount;  // Number of content blocks
//     uint32_t cellCount;   // Number of non-empty cells
//     uint32_t blockDataSize; // Size of block data in bytes
//     uint32_t cellDataSize;  // Size of cell data in bytes
// };

// struct bgdfBlockEntry {
//     uint16_t id;           // Block ID
//     uint16_t x1, y1, x2, y2; // Block bounds
//     uint8_t type;          // Block type (encoded as enum)
//     float complexity;      // Block complexity metric
// };

// struct bgdfCellEntry {
//     uint16_t x, y;         // Cell position
//     uint8_t flags;         // Cell flags
//     uint16_t contentIndex; // Index to dictionary or 0xFFFF if no content
//     uint8_t fontSize;      // Font size (0 if not applicable)
//     uint8_t fontIndex;     // Font index in table
//     uint16_t blockId;      // Block ID
//     int16_t flowId;        // Flow ID
// };


// struct HuffmanNode {
//     char character;
//     unsigned frequency;
//     HuffmanNode *left, *right;
    
//     HuffmanNode(char c, unsigned f, HuffmanNode* l = nullptr, HuffmanNode* r = nullptr) 
//         : character(c), frequency(f), left(l), right(r) {}
    
//     ~HuffmanNode() {
//         delete left;
//         delete right;
//     }
    
//     // For priority queue
//     bool operator>(const HuffmanNode& other) const {
//         return frequency > other.frequency;
//     }
// };
// struct CompressedHeader {
//     uint32_t originalSize;    // Size before compression
//     uint32_t compressedSize;  // Size after compression
// };
// // Helper for cell flags
// enum CellFlags {
//     CELL_HAS_CONTENT = 0x01,
//     CELL_HAS_IMAGE = 0x02,
//     CELL_HAS_VECTOR = 0x04,
//     CELL_IS_TABLE = 0x08,
//     CELL_IS_HEADER = 0x10,
//     CELL_IS_FOOTER = 0x20,
//     CELL_IS_PARAGRAPH = 0x40,
//     CELL_IS_DUPLICATE = 0x80
// };

// // Helper for block types
// enum BlockType {
//     BLOCK_PARAGRAPH = 0,
//     BLOCK_HEADER = 1,
//     BLOCK_FOOTER = 2,
//     BLOCK_TABLE = 3,
//     BLOCK_IMAGE = 4,
//     BLOCK_LIST = 5,
//     BLOCK_UNKNOWN = 255
// };


// class HuffmanEncoder {
// private:
//     std::map<char, std::string> codes;
//     std::map<std::string, char> reverseCodes;
//     HuffmanNode* root;
    
//     // Generate codes recursively from tree
//     void generateCodes(HuffmanNode* node, const std::string& code) {
//         if (!node) return;
        
//         // Leaf node - store code
//         if (!node->left && !node->right) {
//             codes[node->character] = code;
//             reverseCodes[code] = node->character;
//             return;
//         }
        
//         // Traverse left and right
//         generateCodes(node->left, code + "0");
//         generateCodes(node->right, code + "1");
//     }
    
// public:
//     HuffmanEncoder() : root(nullptr) {}
    
//     ~HuffmanEncoder() {
//         delete root;
//     }
    
//     // Build Huffman tree and generate codes
//     void buildCodes(const std::string& text) {
//         // Count frequencies
//         std::map<char, unsigned> frequencies;
//         for (char c : text) {
//             frequencies[c]++;
//         }
        
//         // Create priority queue
//         std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, 
//                            std::greater<HuffmanNode*>> pq;
        
//         for (const auto& pair : frequencies) {
//             pq.push(new HuffmanNode(pair.first, pair.second));
//         }
        
//         // Build Huffman tree
//         while (pq.size() > 1) {
//             HuffmanNode* left = pq.top(); pq.pop();
//             HuffmanNode* right = pq.top(); pq.pop();
            
//             unsigned sumFreq = left->frequency + right->frequency;
//             pq.push(new HuffmanNode('\0', sumFreq, left, right));
//         }
        
//         if (!pq.empty()) {
//             root = pq.top();
//             generateCodes(root, "");
//         }
//     }
    
//     // Encode a string
//     std::string encode(const std::string& text) {
//         std::string encoded;
//         for (char c : text) {
//             encoded += codes[c];
//         }
//         return encoded;
//     }
    
//     // Decode a bit string
//     std::string decode(const std::string& encoded) {
//         std::string decoded;
//         std::string currentCode;
        
//         for (char bit : encoded) {
//             currentCode += bit;
            
//             if (reverseCodes.find(currentCode) != reverseCodes.end()) {
//                 decoded += reverseCodes[currentCode];
//                 currentCode = "";
//             }
//         }
        
//         return decoded;
//     }
    
//     // Pack bit string into bytes
//     std::vector<uint8_t> packBits(const std::string& bitString) {
//         std::vector<uint8_t> bytes;
        
//         for (size_t i = 0; i < bitString.length(); i += 8) {
//             uint8_t byte = 0;
//             for (size_t j = 0; j < 8 && i + j < bitString.length(); j++) {
//                 if (bitString[i + j] == '1') {
//                     byte |= (1 << (7 - j));
//                 }
//             }
//             bytes.push_back(byte);
//         }
        
//         return bytes;
//     }
    
//     // Serialize the Huffman tree for storage
//     std::vector<uint8_t> serializeTree() {
//         std::vector<uint8_t> serialized;
//         serializeNode(root, serialized);
//         return serialized;
//     }
    
// private:
//     // Helper to serialize a node
//     void serializeNode(HuffmanNode* node, std::vector<uint8_t>& output) {
//         if (!node) return;
        
//         // Leaf node
//         if (!node->left && !node->right) {
//             output.push_back(1); // 1 means leaf
//             output.push_back(node->character);
//         } else {
//             // Internal node
//             output.push_back(0); // 0 means internal
//             serializeNode(node->left, output);
//             serializeNode(node->right, output);
//         }
//     }
// };

// uint32_t calculateChecksum(const std::string& data) {
//     uint32_t crc = 0xFFFFFFFF;
    
//     for (char c : data) {
//         crc ^= static_cast<uint8_t>(c);
//         for (int i = 0; i < 8; ++i) {
//             crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
//         }
//     }
    
//     return ~crc;
// }

// // Virtual Grid structure
// class VirtualGrid {
// private:
//     // Main grids at different resolutions
//     std::vector<std::vector<Cell>> baseGrid;      // Standard resolution
//     std::vector<std::vector<Cell>> blockGrid;     // Coarser resolution for block detection
//     std::map<std::string, uint16_t> contentDictionary;
    
//     // Detail grids for specific regions
//     std::map<std::pair<int, int>, std::vector<std::vector<Cell>>> detailGrids;
    
//     // Document dimensions
//     double pageWidth;
//     double pageHeight;
    
//     // Grid dimensions
//     int baseResolutionX;
//     int baseResolutionY;
//     int blockResolutionX;
//     int blockResolutionY;
    
//     // Detected blocks
//     std::vector<ContentBlock> contentBlocks;
//     int nextBlockId;
    
//     // Mapping from content id to cells for fast lookup
//     std::unordered_map<int, std::vector<std::pair<int, int>>> blockToGridCells;
    
//     // Table detection state
//     std::vector<std::vector<bool>> tableGridMask;
    
// public:
//     // Constructor
//     VirtualGrid(double width, double height, int baseRes = 100) :
//         pageWidth(width),
//         pageHeight(height),
//         baseResolutionX(baseRes),
//         baseResolutionY(baseRes),
//         blockResolutionX(baseRes / 4),
//         blockResolutionY(baseRes / 4),
//         nextBlockId(0)
//     {
//         // Initialize base grid
//         baseGrid.resize(baseResolutionY, std::vector<Cell>(baseResolutionX));
        
//         // Initialize block grid (coarser)
//         blockGrid.resize(blockResolutionY, std::vector<Cell>(blockResolutionX));
        
//         // Initialize table detection grid
//         tableGridMask.resize(baseResolutionY, std::vector<bool>(baseResolutionX, false));
//     }
    
//     // Get cell size
//     std::pair<double, double> getCellSize() const {
//         return {pageWidth / baseResolutionX, pageHeight / baseResolutionY};
//     }
    
//     // Get block cell size
//     std::pair<double, double> getBlockCellSize() const {
//         return {pageWidth / blockResolutionX, pageHeight / blockResolutionY};
//     }
    
//     // Convert page coordinates to grid coordinates
//     std::pair<int, int> pageToGridCoordinates(double x, double y) const {
//         int gridX = static_cast<int>(x * baseResolutionX / pageWidth);
//         int gridY = static_cast<int>(y * baseResolutionY / pageHeight);
        
//         // Clamp to valid range
//         gridX = std::max(0, std::min(gridX, baseResolutionX - 1));
//         gridY = std::max(0, std::min(gridY, baseResolutionY - 1));
        
//         return {gridX, gridY};
//     }
    
//     // Convert page coordinates to block grid coordinates
//     std::pair<int, int> pageToBlockGridCoordinates(double x, double y) const {
//         int gridX = static_cast<int>(x * blockResolutionX / pageWidth);
//         int gridY = static_cast<int>(y * blockResolutionY / pageHeight);
        
//         // Clamp to valid range
//         gridX = std::max(0, std::min(gridX, blockResolutionX - 1));
//         gridY = std::max(0, std::min(gridY, blockResolutionY - 1));
        
//         return {gridX, gridY};
//     }
//     std::string toCompressedBinaryEfficient() {
//         std::cout << "Generating highly optimized binary format..." << std::endl;
        
//         // Use a binary string as buffer
//         std::string binaryData;
        
//         // 1. Create minimal header (save bytes by using smaller fields)
//         struct CompactHeader {
//             char magic[4];      // "BGPD"
//             uint8_t version;    // Format version
//             uint8_t flags;      // Compression flags
//             uint16_t blockCount;// Number of content blocks
//             float pageWidth;    // Page width
//             float pageHeight;   // Page height
//             uint8_t gridResX;   // Base grid resolution X (scaled by 4)
//             uint8_t gridResY;   // Base grid resolution Y (scaled by 4)
//         } __attribute__((packed));
        
//         CompactHeader header;
//         header.magic[0] = 'B';
//         header.magic[1] = 'G';
//         header.magic[2] = 'P';
//         header.magic[3] = 'D';
//         header.version = 1;
//         header.flags = 0x07;    // Enable RLE, Huffman, and Block-based compression
//         header.blockCount = this->contentBlocks.size();
//         header.pageWidth = this->pageWidth;
//         header.pageHeight = this->pageHeight;
//         header.gridResX = this->baseResolutionX / 4;  // Scaled by 4 to fit in 8 bits
//         header.gridResY = this->baseResolutionY / 4;  // Scaled by 4 to fit in 8 bits
        
//         // Append header
//         binaryData.append(reinterpret_cast<char*>(&header), sizeof(CompactHeader));
        
//         // 2. OPTIMIZATION: Store content by block, not by cell
//         // Create dictionary of unique content strings across all blocks
//         std::unordered_map<std::string, uint16_t> blockContentDict;
//         std::vector<std::string> blockContentStrings;
//         uint16_t nextContentId = 0;
        
//         // First collect all unique text content at block level
//         for (const auto& block : this->contentBlocks) {
//             // Get all cells in this block
//             auto it = this->blockToGridCells.find(block.id);
//             if (it == this->blockToGridCells.end()) continue;
            
//             // Extract unique text from this block
//             std::string blockText;
//             for (const auto& [x, y] : it->second) {
//                 const Cell& cell = this->baseGrid[y][x];
//                 if (!cell.content.empty()) {
//                     if (!blockText.empty()) blockText += " ";
//                     blockText += cell.content;
//                 }
//             }
            
//             // Store the entire block text if not already in dictionary
//             if (!blockText.empty() && blockContentDict.find(blockText) == blockContentDict.end()) {
//                 blockContentDict[blockText] = nextContentId++;
//                 blockContentStrings.push_back(blockText);
//             }
//         }
        
//         // 3. Compact block storage format
//         struct CompactBlock {
//             uint8_t id;
//             uint8_t type;
//             uint8_t x1, y1, x2, y2;  // Scaled coordinates 
//             uint16_t contentIndex;   // Reference to block's content
//         } __attribute__((packed));
        
//         // Store blocks with their content references
//         for (const auto& block : this->contentBlocks) {
//             CompactBlock cblock;
//             cblock.id = static_cast<uint8_t>(block.id);
            
//             // Scale coordinates to fit in 8 bits
//             cblock.x1 = static_cast<uint8_t>(std::min(255, block.x1));
//             cblock.y1 = static_cast<uint8_t>(std::min(255, block.y1));
//             cblock.x2 = static_cast<uint8_t>(std::min(255, block.x2));
//             cblock.y2 = static_cast<uint8_t>(std::min(255, block.y2));
            
//             // Map block type to enum
//             if (block.blockType == "paragraph") cblock.type = BLOCK_PARAGRAPH;
//             else if (block.blockType == "header") cblock.type = BLOCK_HEADER;
//             else if (block.blockType == "footer") cblock.type = BLOCK_FOOTER;
//             else if (block.blockType == "table") cblock.type = BLOCK_TABLE;
//             else if (block.blockType == "image") cblock.type = BLOCK_IMAGE;
//             else if (block.blockType == "list") cblock.type = BLOCK_LIST;
//             else cblock.type = BLOCK_UNKNOWN;
            
//             // Get block content
//             std::string blockText;
//             auto it = this->blockToGridCells.find(block.id);
//             if (it != this->blockToGridCells.end()) {
//                 for (const auto& [x, y] : it->second) {
//                     const Cell& cell = this->baseGrid[y][x];
//                     if (!cell.content.empty()) {
//                         if (!blockText.empty()) blockText += " ";
//                         blockText += cell.content;
//                     }
//                 }
//             }
            
//             // Find content in dictionary
//             cblock.contentIndex = blockContentDict.count(blockText) ? 
//                                 blockContentDict[blockText] : 0xFFFF;
            
//             // Write compact block
//             binaryData.append(reinterpret_cast<char*>(&cblock), sizeof(CompactBlock));
//         }
        
//         // 4. Write content dictionary with Huffman encoding
//         HuffmanEncoder huffman;
//         std::string allText;
        
//         // Join all text with a delimiter for Huffman encoding
//         for (const auto& text : blockContentStrings) {
//             allText += text + "\n";  // Use newline as separator
//         }
        
//         // Build the Huffman codes
//         huffman.buildCodes(allText);
        
//         // Encode and pack the text
//         std::string encodedText = huffman.encode(allText);
//         std::vector<uint8_t> packedText = huffman.packBits(encodedText);
        
//         // Write dictionary size
//         uint16_t dictSize = blockContentStrings.size();
//         binaryData.append(reinterpret_cast<char*>(&dictSize), sizeof(dictSize));
        
//         // Store Huffman tree for decoding
//         std::vector<uint8_t> tree = huffman.serializeTree();
//         uint16_t treeSize = tree.size();
//         binaryData.append(reinterpret_cast<char*>(&treeSize), sizeof(treeSize));
//         binaryData.append(reinterpret_cast<char*>(tree.data()), tree.size());
        
//         // Store encoded text
//         uint32_t textSize = packedText.size();
//         binaryData.append(reinterpret_cast<char*>(&textSize), sizeof(textSize));
//         binaryData.append(reinterpret_cast<char*>(packedText.data()), packedText.size());
        
//         // 5. Add header checksum
//         uint32_t checksum = calculateChecksum(binaryData);
//         binaryData.append(reinterpret_cast<char*>(&checksum), sizeof(uint32_t));
        
//         std::cout << "Binary format generated: " << binaryData.size() << " bytes" << std::endl;
//         return binaryData;
//     }
    
//     void buildFontTable(std::map<std::string, uint8_t>& fontTable, std::vector<std::string>& fontEntries) {
//     std::set<std::string> uniqueFonts;
    
//     // First pass: collect all unique fonts
//     for (int y = 0; y < this->baseResolutionY; y++) {
//         for (int x = 0; x < this->baseResolutionX; x++) {
//             const Cell& cell = this->baseGrid[y][x];
//             if (!cell.isWhitespace && !cell.fontName.empty()) {
//                 uniqueFonts.insert(cell.fontName);
//             }
//         }
//     }
    
//     // Create font table
//     uint8_t index = 0;
//     for (const auto& font : uniqueFonts) {
//         if (index >= 255) break; // Limited to 255 fonts due to uint8_t
        
//         fontTable[font] = index;
//         fontEntries.push_back(font);
//         index++;
//     }
// }

//     // Map a text element to the grid
//     void mapTextElement(const TextElement& element) {
//         // Get element bounds
//         double left = element.bounds.left();
//         double right = element.bounds.right();
//         double top = element.bounds.top();
//         double bottom = element.bounds.bottom();
        
//         // Find all grid cells this element overlaps with
//         std::pair<int, int> topLeft = pageToGridCoordinates(left, top);
//         std::pair<int, int> bottomRight = pageToGridCoordinates(right, bottom);
        
//         // Calculate element's center for main content cell
//         double centerX = (left + right) / 2.0;
//         double centerY = (top + bottom) / 2.0;
//         auto centerCell = pageToGridCoordinates(centerX, centerY);
        
//         // For connected components tracking
//         std::vector<std::pair<int, int>> affectedCells;
        
//         // Add content to all affected cells
//         for (int y = topLeft.second; y <= bottomRight.second; y++) {
//             for (int x = topLeft.first; x <= bottomRight.first; x++) {
//                 if (y >= 0 && y < baseResolutionY && x >= 0 && x < baseResolutionX) {
//                     Cell& cell = baseGrid[y][x];
                    
//                     // Track connected cells
//                     affectedCells.push_back({x, y});
                    
//                     // If this is the center cell, it gets the full content
//                     if (x == centerCell.first && y == centerCell.second) {
//                         cell.content = element.text;
//                         cell.fontSize = element.fontSize;
//                         cell.fontName = element.fontName;
//                         cell.colorHex = element.colorHex;
//                         cell.isWhitespace = false;
//                         cell.baselineY = bottom; // Approximate baseline
//                     } 
//                     else {
//                         // Mark as connected but don't duplicate text
//                         cell.isWhitespace = false;
//                     }
                    
//                     // Update block grid as well
//                     auto blockCoords = pageToBlockGridCoordinates(centerX, centerY);
//                     if (blockCoords.first >= 0 && blockCoords.first < blockResolutionX && 
//                         blockCoords.second >= 0 && blockCoords.second < blockResolutionY) {
//                         blockGrid[blockCoords.second][blockCoords.first].isWhitespace = false;
//                     }
//                 }
//             }
//         }
        
//         // Set connected cells for the center cell
//         if (!affectedCells.empty() && centerCell.second >= 0 && centerCell.second < baseResolutionY && 
//             centerCell.first >= 0 && centerCell.first < baseResolutionX) {
//             baseGrid[centerCell.second][centerCell.first].connectedCells = affectedCells;
//         }
        
//         // Update block grid
//         auto blockCoords = pageToBlockGridCoordinates(centerX, centerY);
//         if (blockCoords.first >= 0 && blockCoords.first < blockResolutionX && 
//             blockCoords.second >= 0 && blockCoords.second < blockResolutionY) {
            
//             Cell& blockCell = blockGrid[blockCoords.second][blockCoords.first];
//             blockCell.content += element.text + " ";
//             blockCell.isWhitespace = false;
//         }
//     }
    
//     // Map an image element to the grid
//     void mapImageElement(const ImageElement& element) {
//         // Get element bounds
//         double left = element.bounds.left();
//         double right = element.bounds.right();
//         double top = element.bounds.top();
//         double bottom = element.bounds.bottom();
        
//         // Find all grid cells this element overlaps with
//         std::pair<int, int> topLeft = pageToGridCoordinates(left, top);
//         std::pair<int, int> bottomRight = pageToGridCoordinates(right, bottom);
        
//         // Add image flag to all affected cells
//         for (int y = topLeft.second; y <= bottomRight.second; y++) {
//             for (int x = topLeft.first; x <= bottomRight.first; x++) {
//                 if (y >= 0 && y < baseResolutionY && x >= 0 && x < baseResolutionX) {
//                     Cell& cell = baseGrid[y][x];
//                     cell.hasImage = true;
//                     cell.hasVector = element.isVector;
//                     cell.isWhitespace = false;
                    
//                     // For center cell, add image marker
//                     if (x == (topLeft.first + bottomRight.first) / 2 && 
//                         y == (topLeft.second + bottomRight.second) / 2) {
//                         cell.content = "[IMAGE]";
//                     }
//                 }
//             }
//         }
        
//         // Update block grid
//         double centerX = (left + right) / 2.0;
//         double centerY = (top + bottom) / 2.0;
//         auto blockCoords = pageToBlockGridCoordinates(centerX, centerY);
//         if (blockCoords.first >= 0 && blockCoords.first < blockResolutionX && 
//             blockCoords.second >= 0 && blockCoords.second < blockResolutionY) {
            
//             Cell& blockCell = blockGrid[blockCoords.second][blockCoords.first];
//             blockCell.hasImage = true;
//             blockCell.hasVector = element.isVector;
//             blockCell.isWhitespace = false;
//             blockCell.content += "[IMAGE] ";
//         }
//     }
    
//     // Analyze blocks in coarse grid
//     void analyzeBlocks() {
//         std::cout << "Analyzing content blocks..." << std::endl;
        
//         // Reset blocks
//         contentBlocks.clear();
//         nextBlockId = 0;
        
//         // First pass: mark all non-whitespace cells and find connected regions
//         std::vector<std::vector<int>> blockLabels(blockResolutionY, std::vector<int>(blockResolutionX, -1));
        
//         // Connected component labeling in the block grid
//         for (int y = 0; y < blockResolutionY; y++) {
//             for (int x = 0; x < blockResolutionX; x++) {
//                 if (!blockGrid[y][x].isWhitespace && blockLabels[y][x] == -1) {
//                     // Start a new block
//                     int blockId = nextBlockId++;
                    
//                     // Create a new content block
//                     ContentBlock block;
//                     block.id = blockId;
//                     block.x1 = x;
//                     block.y1 = y;
//                     block.x2 = x;
//                     block.y2 = y;
//                     block.blockType = "unknown";
//                     block.complexity = 0.0;
                    
//                     // Flood fill to find all connected cells
//                     std::vector<std::pair<int, int>> queue = {{x, y}};
//                     blockLabels[y][x] = blockId;
                    
//                     while (!queue.empty()) {
//                         auto [cx, cy] = queue.back();
//                         queue.pop_back();
                        
//                         // Add to block
//                         block.cellCoordinates.push_back({cx, cy});
                        
//                         // Expand bounding box
//                         block.x1 = std::min(block.x1, cx);
//                         block.y1 = std::min(block.y1, cy);
//                         block.x2 = std::max(block.x2, cx);
//                         block.y2 = std::max(block.y2, cy);
                        
//                         // Check neighbors (4-connected)
//                         const int dx[] = {-1, 1, 0, 0};
//                         const int dy[] = {0, 0, -1, 1};
                        
//                         for (int i = 0; i < 4; i++) {
//                             int nx = cx + dx[i];
//                             int ny = cy + dy[i];
                            
//                             if (nx >= 0 && nx < blockResolutionX && ny >= 0 && ny < blockResolutionY &&
//                                 !blockGrid[ny][nx].isWhitespace && blockLabels[ny][nx] == -1) {
//                                 blockLabels[ny][nx] = blockId;
//                                 queue.push_back({nx, ny});
//                             }
//                         }
//                     }
                    
//                     // Calculate complexity based on size and content
//                     block.complexity = 0.1 * (block.x2 - block.x1 + 1) * (block.y2 - block.y1 + 1);
                    
//                     // Determine block type based on content
//                     determineBlockType(block);
                    
//                     // Add to blocks list
//                     contentBlocks.push_back(block);
//                 }
//             }
//         }
        
//         // Now propagate block IDs to the base grid
//         for (const auto& block : contentBlocks) {
//             // Convert block coordinates to base grid coordinates
//             double blockCellW = pageWidth / blockResolutionX;
//             double blockCellH = pageHeight / blockResolutionY;
            
//             // Find base grid region for this block
//             double left = block.x1 * blockCellW;
//             double top = block.y1 * blockCellH;
//             double right = (block.x2 + 1) * blockCellW;
//             double bottom = (block.y2 + 1) * blockCellH;
            
//             // Convert to base grid coordinates
//             auto topLeft = pageToGridCoordinates(left, top);
//             auto bottomRight = pageToGridCoordinates(right, bottom);
            
//             // Collect all non-whitespace cells in this region
//             std::vector<std::pair<int, int>> blockCells;
            
//             for (int y = topLeft.second; y <= bottomRight.second; y++) {
//                 for (int x = topLeft.first; x <= bottomRight.first; x++) {
//                     if (y >= 0 && y < baseResolutionY && x >= 0 && x < baseResolutionX &&
//                         !baseGrid[y][x].isWhitespace) {
//                         baseGrid[y][x].blockId = block.id;
//                         blockCells.push_back({x, y});
                        
//                         // Set semantic flags based on block type
//                         if (block.blockType == "header") {
//                             baseGrid[y][x].isHeader = true;
//                         } else if (block.blockType == "paragraph") {
//                             baseGrid[y][x].isParagraph = true;
//                         } else if (block.blockType == "table") {
//                             baseGrid[y][x].isTableCell = true;
//                         } else if (block.blockType == "list") {
//                             baseGrid[y][x].isList = true;
//                         }
//                     }
//                 }
//             }
            
//             // Add cells to lookup map
//             blockToGridCells[block.id] = blockCells;
//         }
        
//         std::cout << "Detected " << contentBlocks.size() << " content blocks" << std::endl;
//     }
    
//     // Determine block type based on content
//     void determineBlockType(ContentBlock& block) {
//         // Default to paragraph
//         block.blockType = "paragraph";
        
//         // Simple heuristics for block type
//         for (const auto& [x, y] : block.cellCoordinates) {
//             const Cell& cell = blockGrid[y][x];
            
//             // If block has an image, it's an image block
//             if (cell.hasImage) {
//                 block.blockType = "image";
//                 block.complexity += 1.0; // Images are complex
//                 return;
//             }
            
//             // Check for table characteristics in content
//             if (cell.content.find("|") != std::string::npos || 
//                 cell.content.find(",") != std::string::npos) {
//                 block.blockType = "table";
//                 block.complexity += 2.0; // Tables are very complex
//             }
            
//             // Check for list markers
//             if (cell.content.find("•") != std::string::npos || 
//                 cell.content.find("-") != std::string::npos ||
//                 cell.content.find("1.") != std::string::npos) {
//                 block.blockType = "list";
//             }
//         }
        
//         // Check block position and size for headers
//         if (block.y1 < blockResolutionY / 5 && (block.x2 - block.x1) < blockResolutionX / 2) {
//             block.blockType = "header";
//         }
        
//         // Footer detection
//         if (block.y2 > blockResolutionY * 4 / 5) {
//             block.blockType = "footer";
//         }
//     }
    
//     // Create a detail grid for specific regions that need higher resolution
//     void refineRegion(int x1, int y1, int x2, int y2) {
//         // Only refine if needed
//         if (x2 < x1 || y2 < y1 || x1 < 0 || y1 < 0 || 
//             x2 >= baseResolutionX || y2 >= baseResolutionY) {
//             return;
//         }
        
//         // Scale factor for refinement (e.g., 2x resolution)
//         const int scale = 2;
        
//         // Region dimensions
//         int width = x2 - x1 + 1;
//         int height = y2 - y1 + 1;
        
//         // Create detail grid
//         std::vector<std::vector<Cell>> detailGrid(height * scale, std::vector<Cell>(width * scale));
        
//         // Initialize detail cells
//         for (int y = 0; y < height * scale; y++) {
//             for (int x = 0; x < width * scale; x++) {
//                 detailGrid[y][x].cellLevel = 1; // Level 1 = detail grid
                
//                 // Map back to base grid to copy properties
//                 int baseX = x1 + (x / scale);
//                 int baseY = y1 + (y / scale);
                
//                 if (baseX >= 0 && baseX < baseResolutionX && baseY >= 0 && baseY < baseResolutionY) {
//                     // Copy basic properties from base grid
//                     detailGrid[y][x].isWhitespace = baseGrid[baseY][baseX].isWhitespace;
//                     detailGrid[y][x].blockId = baseGrid[baseY][baseX].blockId;
                    
//                     // Special case for center of base cell - copy content
//                     if (x % scale == scale/2 && y % scale == scale/2) {
//                         detailGrid[y][x].content = baseGrid[baseY][baseX].content;
//                         detailGrid[y][x].fontSize = baseGrid[baseY][baseX].fontSize;
//                         detailGrid[y][x].fontName = baseGrid[baseY][baseX].fontName;
//                         detailGrid[y][x].hasImage = baseGrid[baseY][baseX].hasImage;
//                         detailGrid[y][x].hasVector = baseGrid[baseY][baseX].hasVector;
//                     }
                    
//                     // Copy semantic flags
//                     detailGrid[y][x].isHeader = baseGrid[baseY][baseX].isHeader;
//                     detailGrid[y][x].isFooter = baseGrid[baseY][baseX].isFooter;
//                     detailGrid[y][x].isTableCell = baseGrid[baseY][baseX].isTableCell;
//                     detailGrid[y][x].isParagraph = baseGrid[baseY][baseX].isParagraph;
//                     detailGrid[y][x].isList = baseGrid[baseY][baseX].isList;
//                 }
//             }
//         }
        
//         // Add detail grid to collection
//         detailGrids[{x1, y1}] = detailGrid;
//     }
    
//     // Detect table structures within the grid
//     void detectTables() {
//         std::cout << "Detecting tables in grid..." << std::endl;
        
//         // Reset table detection state
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 tableGridMask[y][x] = false;
//             }
//         }
        
//         // Look for grid patterns indicating tables
//         const int minTableSize = 4; // Minimum size for table detection
        
//         for (int y = 0; y < baseResolutionY - minTableSize; y++) {
//             for (int x = 0; x < baseResolutionX - minTableSize; x++) {
//                 // Skip already detected table areas
//                 if (tableGridMask[y][x]) continue;
                
//                 // Skip cells with no content
//                 if (baseGrid[y][x].isWhitespace) continue;
                
//                 // Check for grid-like pattern of cells
//                 if (detectTableRegion(x, y)) {
//                     // Mark this region for refinement
//                     for (const auto& block : contentBlocks) {
//                         // Find blocks that overlap with this region
//                         auto cellSize = getCellSize();
//                         double left = x * cellSize.first;
//                         double top = y * cellSize.second;
//                         double right = left + minTableSize * cellSize.first;
//                         double bottom = top + minTableSize * cellSize.second;
                        
//                         // Convert to block grid coordinates
//                         auto topLeft = pageToBlockGridCoordinates(left, top);
//                         auto bottomRight = pageToBlockGridCoordinates(right, bottom);
                        
//                         // Check for overlap
//                         if (block.x1 <= bottomRight.first && block.x2 >= topLeft.first &&
//                             block.y1 <= bottomRight.second && block.y2 >= topLeft.second) {
                            
//                             // Mark as table in block
//                             for (int by = block.y1; by <= block.y2; by++) {
//                                 for (int bx = block.x1; bx <= block.x2; bx++) {
//                                     if (by >= 0 && by < blockResolutionY && 
//                                         bx >= 0 && bx < blockResolutionX) {
//                                         blockGrid[by][bx].isTableCell = true;
//                                     }
//                                 }
//                             }
                            
//                             // Refine this region
//                             refineRegion(x, y, x + minTableSize, y + minTableSize);
//                         }
//                     }
//                 }
//             }
//         }
//     }
    
//     // Detect if a region contains a table pattern
//     bool detectTableRegion(int startX, int startY) {
//         // Look for aligned content both horizontally and vertically
        
//         // Temporary arrays to store alignment counts
//         std::vector<int> horizontalAlignments(baseResolutionX, 0);
//         std::vector<int> verticalAlignments(baseResolutionY, 0);
        
//         // Scan a reasonable sized region
//         const int scanSize = 15;
//         int endX = std::min(startX + scanSize, baseResolutionX);
//         int endY = std::min(startY + scanSize, baseResolutionY);
        
//         // Count alignments
//         for (int y = startY; y < endY; y++) {
//             for (int x = startX; x < endX; x++) {
//                 if (!baseGrid[y][x].isWhitespace) {
//                     horizontalAlignments[x]++;
//                     verticalAlignments[y]++;
//                 }
//             }
//         }
        
//         // Count alignment lines (rows and columns)
//         int horizontalLines = 0;
//         int verticalLines = 0;
        
//         for (int x = startX; x < endX; x++) {
//             if (horizontalAlignments[x] >= 3) { // At least 3 cells aligned vertically
//                 verticalLines++;
//             }
//         }
        
//         for (int y = startY; y < endY; y++) {
//             if (verticalAlignments[y] >= 3) { // At least 3 cells aligned horizontally
//                 horizontalLines++;
//             }
//         }
        
//         // If we have at least 2 rows and 2 columns, this is likely a table
//         if (horizontalLines >= 2 && verticalLines >= 2) {
//             // Mark this region as a table
//             for (int y = startY; y < endY; y++) {
//                 for (int x = startX; x < endX; x++) {
//                     if (!baseGrid[y][x].isWhitespace) {
//                         baseGrid[y][x].isTableCell = true;
//                         tableGridMask[y][x] = true;
//                     }
//                 }
//             }
//             return true;
//         }
        
//         return false;
//     }
    
//     // Detect reading order for content flow
//     void detectReadingOrder() {
//         std::cout << "Determining reading order..." << std::endl;
        
//         // Sort blocks in reading order (top to bottom, left to right)
//         std::sort(contentBlocks.begin(), contentBlocks.end(), 
//               [](const ContentBlock& a, const ContentBlock& b) {
//                   // If blocks are in different vertical positions, sort by Y
//                   if (std::abs(a.y1 - b.y1) > 2) {
//                       return a.y1 < b.y1;
//                   }
//                   // Otherwise sort by X (left to right)
//                   return a.x1 < b.x1;
//               });
        
//         // Assign flow IDs to blocks
//         int flowId = 0;
//         for (auto& block : contentBlocks) {
//             // Skip certain block types from main reading flow
//             if (block.blockType == "footer" || block.blockType == "header") {
//                 continue;
//             }
            
//             // Assign flow ID to all cells in this block
//             auto it = blockToGridCells.find(block.id);
//             if (it != blockToGridCells.end()) {
//                 for (const auto& [x, y] : it->second) {
//                     baseGrid[y][x].flowId = flowId;
//                 }
//             }
            
//             flowId++;
//         }
        
//         // Finally, assign header and footer to flow
//         for (auto& block : contentBlocks) {
//             if (block.blockType == "header") {
//                 // Assign flow ID to all cells in this block
//                 auto it = blockToGridCells.find(block.id);
//                 if (it != blockToGridCells.end()) {
//                     for (const auto& [x, y] : it->second) {
//                         baseGrid[y][x].flowId = -1; // Headers get -1
//                     }
//                 }
//             } else if (block.blockType == "footer") {
//                 // Assign flow ID to all cells in this block
//                 auto it = blockToGridCells.find(block.id);
//                 if (it != blockToGridCells.end()) {
//                     for (const auto& [x, y] : it->second) {
//                         baseGrid[y][x].flowId = 9999; // Footers get a high number
//                     }
//                 }
//             }
//         }
//     }
    
//     // Identify patterns that can be compressed
//     void identifyDuplicatePatterns() {
//         std::cout << "Identifying patterns for compression..." << std::endl;
        
//         // Look for repeating cell patterns
//         std::map<std::string, int> patternCounts;
//         std::map<std::string, std::pair<int, int>> patternLocations;
        
//         // Scan rows for repeating patterns
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 if (baseGrid[y][x].isWhitespace) continue;
                
//                 // Create a pattern signature using content and properties
//                 std::string signature = makePatternSignature(x, y);
                
//                 // Count occurrences
//                 patternCounts[signature]++;
                
//                 // Remember first occurrence location
//                 if (patternCounts[signature] == 1) {
//                     patternLocations[signature] = {x, y};
//                 }
//             }
//         }
        
//         // Mark cells with repeating patterns as duplicates
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 if (baseGrid[y][x].isWhitespace) continue;
                
//                 std::string signature = makePatternSignature(x, y);
                
//                 if (patternCounts[signature] > 1) {
//                     auto firstLoc = patternLocations[signature];
                    
//                     // If this isn't the first occurrence, mark as duplicate
//                     if (y > firstLoc.second || (y == firstLoc.second && x > firstLoc.first)) {
//                         baseGrid[y][x].isDuplicate = true;
//                         baseGrid[y][x].repetitionCount = patternCounts[signature];
//                     } else if (x == firstLoc.first && y == firstLoc.second) {
//                         // First occurrence stores the repetition count
//                         baseGrid[y][x].repetitionCount = patternCounts[signature];
//                     }
//                 }
//             }
//         }
//     }
    
//     // Create a unique signature for pattern matching
//     std::string makePatternSignature(int x, int y) {
//         const Cell& cell = baseGrid[y][x];
        
//         std::stringstream ss;
//         ss << cell.content << "|" 
//            << cell.fontSize << "|" 
//            << cell.fontName << "|" 
//            << cell.colorHex << "|"
//            << (cell.hasImage ? "1" : "0") << "|"
//            << (cell.hasVector ? "1" : "0");
           
//         return ss.str();
//     }
    
//     // Export grid to JSON format
//     std::string toJSON() {
//         std::stringstream ss;
        
//         ss << "{\n";
//         ss << "  \"pageWidth\": " << pageWidth << ",\n";
//         ss << "  \"pageHeight\": " << pageHeight << ",\n";
//         ss << "  \"baseResolution\": [" << baseResolutionX << ", " << baseResolutionY << "],\n";
//         ss << "  \"blockResolution\": [" << blockResolutionX << ", " << blockResolutionY << "],\n";
        
//         // Export blocks
//         ss << "  \"contentBlocks\": [\n";
//         for (size_t i = 0; i < contentBlocks.size(); i++) {
//             const auto& block = contentBlocks[i];
//             ss << "    {\n";
//             ss << "      \"id\": " << block.id << ",\n";
//             ss << "      \"bounds\": [" << block.x1 << ", " << block.y1 << ", " 
//                                     << block.x2 << ", " << block.y2 << "],\n";
//             ss << "      \"type\": \"" << block.blockType << "\",\n";
//             ss << "      \"complexity\": " << block.complexity << "\n";
//             ss << "    }" << (i < contentBlocks.size() - 1 ? "," : "") << "\n";
//         }
//         ss << "  ],\n";
        
//         // Export base grid (sparse representation to save space)
//         ss << "  \"grid\": [\n";
//         bool firstCell = true;
        
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 const Cell& cell = baseGrid[y][x];
                
//                 // Skip empty cells
//                 if (cell.isWhitespace) continue;
                
//                 // Add comma for all but first cell
//                 if (!firstCell) {
//                     ss << ",\n";
//                 }
//                 firstCell = false;
                
//                 ss << "    {\n";
//                 ss << "      \"pos\": [" << x << ", " << y << "],\n";
//                 ss << "      \"content\": \"" << escapeJsonString(cell.content) << "\",\n";
                
//                 // Only include non-default values
//                 if (cell.fontSize > 0) {
//                     ss << "      \"fontSize\": " << cell.fontSize << ",\n";
//                 }
                
//                 if (!cell.fontName.empty()) {
//                     ss << "      \"fontName\": \"" << cell.fontName << "\",\n";
//                 }
                
//                 if (cell.hasImage) {
//                     ss << "      \"hasImage\": true,\n";
//                 }
                
//                 if (cell.isTableCell) {
//                     ss << "      \"isTableCell\": true,\n";
//                 }
                
//                 if (cell.isHeader) {
//                     ss << "      \"isHeader\": true,\n";
//                 }
                
//                 if (cell.isParagraph) {
//                     ss << "      \"isParagraph\": true,\n";
//                 }
                
//                 if (cell.blockId >= 0) {
//                     ss << "      \"blockId\": " << cell.blockId << ",\n";
//                 }
                
//                 if (cell.flowId >= 0) {
//                     ss << "      \"flowId\": " << cell.flowId << ",\n";
//                 }
                
//                 if (cell.isDuplicate) {
//                     ss << "      \"isDuplicate\": true,\n";
//                 }
                
//                 if (cell.repetitionCount > 1) {
//                     ss << "      \"repetitions\": " << cell.repetitionCount << ",\n";
//                 }
                
//                 // Remove trailing comma from last property
//                 ss.seekp(-2, std::ios_base::cur);
//                 ss << "\n    }";
//             }
//         }
//         ss << "\n  ]\n";
        
//         ss << "}\n";
//         return ss.str();
//     }
    
//         // Helper to escape JSON strings
//         std::string escapeJsonString(const std::string& input) {
//             std::string output;
//             output.reserve(input.length());
            
//             for (char c : input) {
//                 switch (c) {
//                     case '\"': output += "\\\""; break;
//                     case '\\': output += "\\\\"; break;
//                     case '\b': output += "\\b"; break;
//                     case '\f': output += "\\f"; break;
//                     case '\n': output += "\\n"; break;
//                     case '\r': output += "\\r"; break;
//                     case '\t': output += "\\t"; break;
//                     default:
//                         if (c < 32) {
//                             // Control characters
//                             char buffer[8];
//                             snprintf(buffer, sizeof(buffer), "\\u%04x", c);
//                             output += buffer;
//                         } else {
//                             output += c;
//                         }
//                 }
//             }
            
//             return output;
//         }

//         // Run-length encode empty cells (significantly reduces file size)
//         void writeRLECells(std::string& binaryData, const std::vector<std::vector<Cell>>& grid) {
//             uint32_t emptyRunCount = 0;
//             int prevX = -1, prevY = -1;
            
//             // Sweep through grid row by row
//             for (int y = 0; y < grid.size(); y++) {
//                 for (int x = 0; x < grid[y].size(); x++) {
//                     if (grid[y][x].isWhitespace) {
//                         emptyRunCount++;
//                     } else {
//                         // If we had empty cells before this, write the run
//                         if (emptyRunCount > 0) {
//                             // Write flag indicating RLE
//                             uint8_t rleFlag = 0xFF;
//                             binaryData.append(reinterpret_cast<char*>(&rleFlag), sizeof(uint8_t));
                            
//                             // Write run length
//                             binaryData.append(reinterpret_cast<char*>(&emptyRunCount), sizeof(uint32_t));
//                             emptyRunCount = 0;
//                         }
                        
//                         // Calculate delta position from previous cell
//                         int16_t deltaX = x - prevX;
//                         int16_t deltaY = y - prevY;
//                         prevX = x;
//                         prevY = y;
                        
//                         binaryData.append(reinterpret_cast<char*>(&deltaX), sizeof(int16_t));
//                         binaryData.append(reinterpret_cast<char*>(&deltaY), sizeof(int16_t));
                        
//                         // Write the cell data
//                         this->writeCellData(binaryData, x, y, grid[y][x]);
//                     }
//                 }
//             }
            
//             // Handle any trailing empty cells
//             if (emptyRunCount > 0) {
//                 uint8_t rleFlag = 0xFF;
//                 binaryData.append(reinterpret_cast<char*>(&rleFlag), sizeof(uint8_t));
//                 binaryData.append(reinterpret_cast<char*>(&emptyRunCount), sizeof(uint32_t));
//             }
//         }

//     // Write a single cell's data
//     // Replace your writeCellData function with this bit-packed version
//     void writeCellData(std::string& binaryData, int x, int y, const Cell& cell) {
//         // Write position (16 bits each for x and y)
//         uint16_t posX = static_cast<uint16_t>(x);
//         uint16_t posY = static_cast<uint16_t>(y);
//         binaryData.append(reinterpret_cast<const char*>(&posX), sizeof(uint16_t));
//         binaryData.append(reinterpret_cast<const char*>(&posY), sizeof(uint16_t));
        
//         // Pack flags into a single byte (8 bits)
//         uint8_t flags = 0;
//         if (!cell.content.empty())  flags |= 0x01; // Bit 0: Has content
//         if (cell.hasImage)          flags |= 0x02; // Bit 1: Has image
//         if (cell.hasVector)         flags |= 0x04; // Bit 2: Has vector
//         if (cell.isTableCell)       flags |= 0x08; // Bit 3: Is table cell
//         if (cell.isHeader)          flags |= 0x10; // Bit 4: Is header
//         if (cell.isFooter)          flags |= 0x20; // Bit 5: Is footer
//         if (cell.isParagraph)       flags |= 0x40; // Bit 6: Is paragraph
//         if (cell.isDuplicate)       flags |= 0x80; // Bit 7: Is duplicate
        
//         binaryData.append(reinterpret_cast<const char*>(&flags), sizeof(uint8_t));
        
//         // Write content reference and styling data only if needed
//         if (flags & 0x01) { // Has content
//             // Get dictionary index for content
//             uint16_t contentIndex = 0xFFFF; // Default to invalid
//             if (this->contentDictionary.find(cell.content) != this->contentDictionary.end()) {
//                 contentIndex = this->contentDictionary[cell.content];
//             }
//             binaryData.append(reinterpret_cast<const char*>(&contentIndex), sizeof(uint16_t));
            
//             // Pack font size into a single byte
//             uint8_t fontSize = static_cast<uint8_t>(std::min(255.0, std::max(0.0, cell.fontSize)));
//             binaryData.append(reinterpret_cast<const char*>(&fontSize), sizeof(uint8_t));
            
//             // Pack font index into a single byte
//             uint8_t fontIndex = this->getFontIndex(cell.fontName);
//             binaryData.append(reinterpret_cast<const char*>(&fontIndex), sizeof(uint8_t));
//         }
        
//         // Write block ID and flow ID (only for non-empty cells)
//         if (!cell.isWhitespace) {
//             uint16_t blockId = cell.blockId >= 0 ? cell.blockId : 0xFFFF;
//             binaryData.append(reinterpret_cast<const char*>(&blockId), sizeof(uint16_t));
            
//             int16_t flowId = static_cast<int16_t>(cell.flowId);
//             binaryData.append(reinterpret_cast<const char*>(&flowId), sizeof(int16_t));
//         }
//     }

//     // Get font index from table
//     uint8_t getFontIndex(const std::string& fontName) {
//         static std::map<std::string, uint8_t> fontCache;
//         static uint8_t nextIndex = 0;
        
//         if (fontName.empty()) return 0;
        
//         if (fontCache.find(fontName) == fontCache.end()) {
//             fontCache[fontName] = nextIndex++;
//         }
        
//         return fontCache[fontName];
//     }
//     // uint32_t calculateChecksum(const std::string& data) {
//     //     uint32_t crc = 0xFFFFFFFF;
        
//     //     for (char c : data) {
//     //         crc ^= static_cast<uint8_t>(c);
//     //         for (int i = 0; i < 8; ++i) {
//     //             crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
//     //         }
//     //     }
        
//     //     return ~crc;
//     // }


    
//     // Generate a compact binary representation for storage
//     std::string toCompressedBinary() {
//         std::cout << "Generating compressed binary format with Huffman encoding..." << std::endl;
        
//         // Use a binary string as buffer
//         std::string binaryData;
        
//         // 1. Create header
//         bgdfHeader header;
//         header.magic[0] = 'B';
//         header.magic[1] = 'G';
//         header.magic[2] = 'P';
//         header.magic[3] = 'D';
//         header.version = 1;
//         header.flags = 0x03; // Enable RLE (0x01) and Huffman (0x02) compression
//         header.pageCount = 1; 
//         header.pageWidth = pageWidth;
//         header.pageHeight = pageHeight;
//         header.gridResX = baseResolutionX;
//         header.gridResY = baseResolutionY;
//         header.blockResX = blockResolutionX;
//         header.blockResY = blockResolutionY;
//         header.blockCount = contentBlocks.size();
        
//         // Count non-empty cells
//         uint32_t nonEmptyCellCount = 0;
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 if (!baseGrid[y][x].isWhitespace) {
//                     nonEmptyCellCount++;
//                 }
//             }
//         }
//         header.cellCount = nonEmptyCellCount;
        
//         // Reserve space for header (will fill in exact values later)
//         binaryData.resize(sizeof(bgdfHeader));
        
//         // 2. Gather all text content for Huffman encoding
//         std::string allText;
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 if (!baseGrid[y][x].isWhitespace && !baseGrid[y][x].content.empty()) {
//                     allText += baseGrid[y][x].content;
//                 }
//             }
//         }
        
//         // Create and train Huffman encoder
//         HuffmanEncoder huffman;
//         huffman.buildCodes(allText);
        
//         // 3. Write content blocks
//         size_t blockDataOffset = binaryData.size();
//         for (const auto& block : contentBlocks) {
//             bgdfBlockEntry blockEntry;
//             blockEntry.id = block.id;
//             blockEntry.x1 = block.x1;
//             blockEntry.y1 = block.y1;
//             blockEntry.x2 = block.x2;
//             blockEntry.y2 = block.y2;
            
//             // Convert block type string to enum
//             if (block.blockType == "paragraph") {
//                 blockEntry.type = BLOCK_PARAGRAPH;
//             } else if (block.blockType == "header") {
//                 blockEntry.type = BLOCK_HEADER;
//             } else if (block.blockType == "footer") {
//                 blockEntry.type = BLOCK_FOOTER;
//             } else if (block.blockType == "table") {
//                 blockEntry.type = BLOCK_TABLE;
//             } else if (block.blockType == "image") {
//                 blockEntry.type = BLOCK_IMAGE;
//             } else if (block.blockType == "list") {
//                 blockEntry.type = BLOCK_LIST;
//             } else {
//                 blockEntry.type = BLOCK_UNKNOWN;
//             }
            
//             blockEntry.complexity = block.complexity;
            
//             // Append block entry to binary data
//             binaryData.append(reinterpret_cast<char*>(&blockEntry), sizeof(bgdfBlockEntry));
//         }
        
//         // 4. Store Huffman tree for decompression
//         std::vector<uint8_t> serializedTree = huffman.serializeTree();
//         uint32_t treeSize = serializedTree.size();
//         binaryData.append(reinterpret_cast<char*>(&treeSize), sizeof(uint32_t));
//         binaryData.append(reinterpret_cast<char*>(serializedTree.data()), serializedTree.size());
        
//         // 5. Build and write font table
//         std::map<std::string, uint8_t> fontTable;
//         std::vector<std::string> fontEntries;
//         buildFontTable(fontTable, fontEntries);
        
//         uint8_t fontTableSize = fontEntries.size();
//         binaryData.append(reinterpret_cast<char*>(&fontTableSize), sizeof(uint8_t));
        
//         for (const auto& entry : fontEntries) {
//             uint8_t strLen = entry.length();
//             binaryData.append(reinterpret_cast<char*>(&strLen), sizeof(uint8_t));
//             binaryData.append(entry);
//         }
        
//         // 6. Write cells with run-length encoding and Huffman-encoded content
//         size_t cellDataOffset = binaryData.size();
//         uint32_t emptyRunCount = 0;
        
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 if (baseGrid[y][x].isWhitespace) {
//                     // Count consecutive empty cells
//                     emptyRunCount++;
//                 } else {
//                     // If we had empty cells before this, write the run
//                     if (emptyRunCount > 0) {
//                         // Write flag indicating RLE
//                         uint8_t rleFlag = 0xFF;
//                         binaryData.append(reinterpret_cast<char*>(&rleFlag), sizeof(uint8_t));
                        
//                         // Write run length
//                         binaryData.append(reinterpret_cast<char*>(&emptyRunCount), sizeof(uint32_t));
//                         emptyRunCount = 0;
//                     }
                    
//                     // Write non-empty cell
//                     bgdfCellEntry cellEntry;
//                     cellEntry.x = x;
//                     cellEntry.y = y;
                    
//                     // Set flags
//                     uint8_t flags = 0;
//                     if (!baseGrid[y][x].content.empty())  flags |= CELL_HAS_CONTENT;
//                     if (baseGrid[y][x].hasImage)          flags |= CELL_HAS_IMAGE;
//                     if (baseGrid[y][x].hasVector)         flags |= CELL_HAS_VECTOR;
//                     if (baseGrid[y][x].isTableCell)       flags |= CELL_IS_TABLE;
//                     if (baseGrid[y][x].isHeader)          flags |= CELL_IS_HEADER;
//                     if (baseGrid[y][x].isFooter)          flags |= CELL_IS_FOOTER;
//                     if (baseGrid[y][x].isParagraph)       flags |= CELL_IS_PARAGRAPH;
//                     if (baseGrid[y][x].isDuplicate)       flags |= CELL_IS_DUPLICATE;
//                     cellEntry.flags = flags;
                    
//                     // Store position and metadata
//                     binaryData.append(reinterpret_cast<char*>(&cellEntry), sizeof(bgdfCellEntry));
                    
//                     // For cells with content, use Huffman encoding
//                     if (!baseGrid[y][x].content.empty()) {
//                         // Encode the content
//                         std::string encodedBits = huffman.encode(baseGrid[y][x].content);
                        
//                         // Pack into bytes
//                         std::vector<uint8_t> packedBytes = huffman.packBits(encodedBits);
                        
//                         // Write size and data
//                         uint16_t byteCount = packedBytes.size();
//                         binaryData.append(reinterpret_cast<char*>(&byteCount), sizeof(uint16_t));
//                         binaryData.append(reinterpret_cast<char*>(packedBytes.data()), packedBytes.size());
//                     }
//                 }
//             }
//         }
        
//         // Handle any trailing empty cells
//         if (emptyRunCount > 0) {
//             uint8_t rleFlag = 0xFF;
//             binaryData.append(reinterpret_cast<char*>(&rleFlag), sizeof(uint8_t));
//             binaryData.append(reinterpret_cast<char*>(&emptyRunCount), sizeof(uint32_t));
//         }
        
//         // 7. Add checksum
//         uint32_t checksum = calculateChecksum(binaryData);
//         binaryData.append(reinterpret_cast<char*>(&checksum), sizeof(uint32_t));
        
//         // Update header with final sizes
//         header.cellDataSize = binaryData.size() - cellDataOffset;
//         header.blockDataSize = cellDataOffset - blockDataOffset;
//         memcpy(&binaryData[0], &header, sizeof(bgdfHeader));
        
//         std::cout << "Binary data generated with Huffman compression: " << binaryData.size() << " bytes" << std::endl;
//         return binaryData;
//     }

//     void buildContentDictionary(std::map<std::string, uint16_t>& dictionary, std::vector<std::string>& entries) 
//     {
//         std::map<std::string, int> contentFrequency;
        
//         // First pass: count frequency of each content string
//         for (int y = 0; y < baseResolutionY; y++) 
//         {
//             for (int x = 0; x < baseResolutionX; x++) 
//             {
//                 const Cell& cell = baseGrid[y][x];
//                 if (!cell.isWhitespace && !cell.content.empty()) 
//                 {
//                     contentFrequency[cell.content]++;
//                 }
//             }
//         }
        
//         // Sort by frequency
//         std::vector<std::pair<std::string, int>> sortedContent;
//         for (const auto& pair : contentFrequency) {
//             sortedContent.push_back(pair);
//         }
        
//         std::sort(sortedContent.begin(), sortedContent.end(),
//             [](const auto& a, const auto& b) 
//             {
//                 return a.second > b.second; // Sort by frequency, descending
//             });
        
//         // Create dictionary (limited to 65535 entries due to uint16_t index)
//         uint16_t index = 0;
//         for (const auto& [content, freq] : sortedContent)
//         {
//             if (index >= 65535) break;
            
//             dictionary[content] = index;
//             entries.push_back(content);
//             index++;
//         }
//     }


//     // Function to write binary data to file
//     bool writebgdfFile(const std::string& filename, const std::string& binaryData) {
//         std::ofstream file(filename, std::ios::binary);
//         if (!file.is_open()) {  // Change !file to file.is_open()
//             std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
//             return false;
//         }
        
//         file.write(binaryData.data(), binaryData.size());
//         file.close();
        
//         std::cout << "bgdf file written successfully: " << filename << " (" 
//                 << binaryData.size() << " bytes)" << std::endl;
//         return true;
//     }

//     // Run-length encode empty cells (significantly reduces file size)
//     // void writeRLECells(std::string& binaryData, const std::vector<std::vector<Cell>>& grid) {
//     //     uint32_t emptyRunCount = 0;
        
//     //     for (int y = 0; y < grid.size(); y++) {
//     //         for (int x = 0; x < grid[y].size(); x++) {
//     //             if (grid[y][x].isWhitespace) {
//     //                 // Count consecutive empty cells
//     //                 emptyRunCount++;
//     //             } else {
//     //                 // If we had empty cells before this, write the run
//     //                 if (emptyRunCount > 0) {
//     //                     // Write flag indicating RLE
//     //                     uint8_t rleFlag = 0xFF;
//     //                     binaryData.append(reinterpret_cast<char*>(&rleFlag), sizeof(uint8_t));
                        
//     //                     // Write run length
//     //                     binaryData.append(reinterpret_cast<char*>(&emptyRunCount), sizeof(uint32_t));
//     //                     emptyRunCount = 0;
//     //                 }
                    
//     //                 // Write the non-empty cell
//     //                 writeCellData(binaryData, x, y, grid[y][x]);
//     //             }
//     //         }
//     //     }
        
//     //     // Handle any trailing empty cells
//     //     if (emptyRunCount > 0) {
//     //         uint8_t rleFlag = 0xFF;
//     //         binaryData.append(reinterpret_cast<char*>(&rleFlag), sizeof(uint8_t));
//     //         binaryData.append(reinterpret_cast<char*>(&emptyRunCount), sizeof(uint32_t));
//     //     }
//     // }

    
//     // Generate feature matrix for machine learning
//     std::vector<std::vector<float>> generateFeatureMatrix() {
//         // Convert grid to feature matrix for AI processing
//         std::vector<std::vector<float>> features;
        
//         // Simple binary feature: has content or not
//         features.resize(baseResolutionY, std::vector<float>(baseResolutionX, 0.0f));
        
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 features[y][x] = baseGrid[y][x].isWhitespace ? 0.0f : 1.0f;
//             }
//         }
        
//         return features;
//     }
    
//     // Diagnostic: print grid statistics
//     void printGridStats() {
//         int nonEmptyCells = 0;
//         int imageCells = 0;
//         int tableCells = 0;
//         int headerCells = 0;
        
//         for (int y = 0; y < baseResolutionY; y++) {
//             for (int x = 0; x < baseResolutionX; x++) {
//                 const Cell& cell = baseGrid[y][x];
                
//                 if (!cell.isWhitespace) nonEmptyCells++;
//                 if (cell.hasImage) imageCells++;
//                 if (cell.isTableCell) tableCells++;
//                 if (cell.isHeader) headerCells++;
//             }
//         }
        
//         std::cout << "\n=== Virtual Grid Statistics ===\n"
//                   << "- Grid Size: " << baseResolutionX << "x" << baseResolutionY << "\n"
//                   << "- Content Blocks: " << contentBlocks.size() << "\n"
//                   << "- Non-empty Cells: " << nonEmptyCells << " (" 
//                   << (100.0 * nonEmptyCells / (baseResolutionX * baseResolutionY)) << "%)\n"
//                   << "- Image Cells: " << imageCells << "\n"
//                   << "- Table Cells: " << tableCells << "\n"
//                   << "- Header Cells: " << headerCells << "\n"
//                   << "- Detail Grids: " << detailGrids.size() << "\n";
                  
//         // Print block statistics
//         std::cout << "- Block Types:\n";
//         std::map<std::string, int> blockTypeCounts;
        
//         for (const auto& block : contentBlocks) {
//             blockTypeCounts[block.blockType]++;
//         }
        
//         for (const auto& [type, count] : blockTypeCounts) {
//             std::cout << "  * " << type << ": " << count << "\n";
//         }
        
//         std::cout << "==============================\n";
//     }
// };

// // Add this function to read and parse bgdf files
// bool readbgdfFile(const std::string& filename, VirtualGrid& grid) {
//     std::ifstream file(filename, std::ios::binary);
//     if (!file) {
//         std::cerr << "Error: Could not open file for reading: " << filename << std::endl;
//         return false;
//     }
    
//     // Get file size
//     file.seekg(0, std::ios::end);
//     std::streamsize size = file.tellg();
//     file.seekg(0, std::ios::beg);
    
//     // Read entire file into buffer
//     std::string buffer(size, ' ');
//     if (!file.read(&buffer[0], size)) {
//         std::cerr << "Error reading file" << std::endl;
//         return false;
//     }
    
//     // 1. Read and validate header
//     if (size < sizeof(bgdfHeader)) {
//         std::cerr << "Invalid file: too small for header" << std::endl;
//         return false;
//     }
    
//     const bgdfHeader* header = reinterpret_cast<const bgdfHeader*>(buffer.data());
    
//     // Check magic bytes
//     if (header->magic[0] != 'B' || header->magic[1] != 'G' || 
//         header->magic[2] != 'P' || header->magic[3] != 'D') {
//         std::cerr << "Invalid file: incorrect magic bytes" << std::endl;
//         return false;
//     }
    
//     // Create a grid with the correct dimensions
//     grid = VirtualGrid(header->pageWidth, header->pageHeight, header->gridResX);
    
//     // 2. Read blocks
//     size_t offset = sizeof(bgdfHeader);
//     for (uint16_t i = 0; i < header->blockCount; i++) {
//         if (offset + sizeof(bgdfBlockEntry) > size) {
//             std::cerr << "Invalid file: truncated block data" << std::endl;
//             return false;
//         }
        
//         const bgdfBlockEntry* blockEntry = reinterpret_cast<const bgdfBlockEntry*>(buffer.data() + offset);
//         offset += sizeof(bgdfBlockEntry);
        
//         // Create and add block to grid
//         ContentBlock block;
//         block.id = blockEntry->id;
//         block.x1 = blockEntry->x1;
//         block.y1 = blockEntry->y1;
//         block.x2 = blockEntry->x2;
//         block.y2 = blockEntry->y2;
        
//         // Convert enum to block type string
//         switch (blockEntry->type) {
//             case BLOCK_PARAGRAPH: block.blockType = "paragraph"; break;
//             case BLOCK_HEADER: block.blockType = "header"; break;
//             case BLOCK_FOOTER: block.blockType = "footer"; break;
//             case BLOCK_TABLE: block.blockType = "table"; break;
//             case BLOCK_IMAGE: block.blockType = "image"; break;
//             case BLOCK_LIST: block.blockType = "list"; break;
//             default: block.blockType = "unknown";
//         }
        
//         block.complexity = blockEntry->complexity;
        
//         // Add block to grid (you'll need a method to add blocks directly)
//         // grid.addContentBlock(block); 
//     }
    
//     // 3. Read Huffman tree if present
//     if (header->flags & 0x02) { // Check if Huffman encoding is used
//         if (offset + sizeof(uint32_t) > size) {
//             std::cerr << "Invalid file: truncated Huffman tree size" << std::endl;
//             return false;
//         }
        
//         uint32_t treeSize = *reinterpret_cast<const uint32_t*>(buffer.data() + offset);
//         offset += sizeof(uint32_t);
        
//         if (offset + treeSize > size) {
//             std::cerr << "Invalid file: truncated Huffman tree data" << std::endl;
//             return false;
//         }
        
//         // Deserialize tree (for a real implementation you'd reconstruct the HuffmanEncoder here)
//         offset += treeSize;
//     }
    
//     // 4. Read font table if present
//     if (offset + sizeof(uint8_t) <= size) {
//         uint8_t fontTableSize = *reinterpret_cast<const uint8_t*>(buffer.data() + offset);
//         offset += sizeof(uint8_t);
        
//         // Read font entries
//         for (uint8_t i = 0; i < fontTableSize; i++) {
//             if (offset + sizeof(uint8_t) > size) {
//                 std::cerr << "Invalid file: truncated font entry" << std::endl;
//                 return false;
//             }
            
//             uint8_t strLen = *reinterpret_cast<const uint8_t*>(buffer.data() + offset);
//             offset += sizeof(uint8_t);
            
//             if (offset + strLen > size) {
//                 std::cerr << "Invalid file: truncated font string" << std::endl;
//                 return false;
//             }
            
//             std::string fontName = buffer.substr(offset, strLen);
//             offset += strLen;
//         }
//     }
    
//     // 5. Read cell data
//     while (offset < size - sizeof(uint32_t)) { // Leave room for checksum
//         // Check if this is an RLE run
//         if (offset + sizeof(uint8_t) > size) break;
        
//         uint8_t flag = *reinterpret_cast<const uint8_t*>(buffer.data() + offset);
//         offset += sizeof(uint8_t);
        
//         if (flag == 0xFF) {
//             // RLE run of empty cells
//             if (offset + sizeof(uint32_t) > size) break;
            
//             uint32_t runLength = *reinterpret_cast<const uint32_t*>(buffer.data() + offset);
//             offset += sizeof(uint32_t);
            
//             // Skip these cells (they're empty)
//             // In a real implementation, you'd calculate positions and mark these as whitespace
//         } else {
//             // Rewind to read the cell entry
//             offset -= sizeof(uint8_t);
            
//             if (offset + sizeof(bgdfCellEntry) > size) break;
            
//             const bgdfCellEntry* cellEntry = reinterpret_cast<const bgdfCellEntry*>(buffer.data() + offset);
//             offset += sizeof(bgdfCellEntry);
            
//             // Create cell and add to grid
//             // grid.setCell(cellEntry->x, cellEntry->y, ...);
            
//             // Read Huffman-encoded content if present
//             if (cellEntry->flags & CELL_HAS_CONTENT && (header->flags & 0x02)) {
//                 if (offset + sizeof(uint16_t) > size) break;
                
//                 uint16_t byteCount = *reinterpret_cast<const uint16_t*>(buffer.data() + offset);
//                 offset += sizeof(uint16_t);
                
//                 if (offset + byteCount > size) break;
                
//                 // Read and decode the Huffman content (implementation depends on your HuffmanEncoder)
//                 // std::string decodedContent = huffman.decode(...);
                
//                 offset += byteCount;
//             }
//         }
//     }
    
//     // 6. Verify checksum
//     if (offset + sizeof(uint32_t) <= size) {
//         uint32_t storedChecksum = *reinterpret_cast<const uint32_t*>(buffer.data() + offset);
        
//         // Calculate checksum (excluding the checksum itself)
//         std::string dataForChecksum = buffer.substr(0, offset);
//         uint32_t calculatedChecksum = calculateChecksum(dataForChecksum);
        
//         if (storedChecksum != calculatedChecksum) {
//             std::cerr << "Warning: Checksum mismatch. File may be corrupted." << std::endl;
//         }
//     }
    
//     std::cout << "bgdf file read successfully with " << header->cellCount 
//               << " content cells and " << header->blockCount << " blocks" << std::endl;
//     return true;
// }

// // Function to extract image elements with position (approximate)
// std::vector<ImageElement> extractImageElements(poppler::page* page) {
//     std::vector<ImageElement> elements;
    
//     try {
//         // Note: This is a simplified approach as Poppler C++ API doesn't directly expose image extraction
//         // In a real implementation, you'd need to use more advanced techniques
        
//         // Get page dimensions
//         poppler::rectangle<double> rect = page->page_rect();
//         double pageWidth = rect.width();
//         double pageHeight = rect.height();
        
//         // Render page to image to look for non-text content
//         poppler::page_renderer renderer;
//         renderer.set_render_hint(poppler::page_renderer::antialiasing);
        
//         // Render at a moderate resolution to find image areas
//         poppler::image img = renderer.render_page(page, 72.0, 72.0);
        
//         // For simplicity, this is a placeholder - in a real implementation
//         // you would analyze the rendered image to find image regions
        
//         // Get text content
//         std::vector<poppler::text_box> text_boxes = page->text_list();
        
//         // If the page has text but isn't completely filled, assume there might be an image
//         if (!text_boxes.empty() && text_boxes.size() < 50) {
//             // Calculate area covered by text
//             double textArea = 0.0;
//             for (const auto& box : text_boxes) {
//                 poppler::rectangle<double> bounds = box.bbox();
//                 textArea += bounds.width() * bounds.height();
//             }
            
//             // If text covers less than 50% of the page, there might be an image
//             if (textArea < (pageWidth * pageHeight * 0.5)) {
//                 // Create an image element for the remaining area
//                 // This is very approximate - real implementation would be more precise
//                 ImageElement element;
                
//                 // Create a rectangle manually instead of using from_points
//                 double left = pageWidth * 0.1;
//                 double top = pageHeight * 0.2;
//                 double right = pageWidth * 0.9;
//                 double bottom = pageHeight * 0.8;
                
//                 // Create rectangle using the proper constructor
//                 element.bounds = poppler::rectangle<double>(
//                     left,           // left 
//                     top,            // top
//                     right - left,   // width
//                     bottom - top    // height
//                 );
                
//                 element.isVector = false; // Assume raster image by default
//                 elements.push_back(element);
//             }
//         }
//     }
//     catch (const std::exception& e) {
//         std::cerr << "Error extracting image elements: " << e.what() << std::endl;
//     }
    
//     return elements;
// }

// // Enhanced function to extract text elements with font information
// std::vector<TextElement> extractTextElements(poppler::page* page) {
//     std::vector<TextElement> elements;
    
//     try {
//         // Get text with position
//         std::vector<poppler::text_box> text_boxes = page->text_list();
        
//         for (const auto& box : text_boxes) {
//             TextElement element;
            
//             // Convert ustring to standard string
//             poppler::byte_array utf8_text = box.text().to_utf8();
//             element.text = std::string(utf8_text.begin(), utf8_text.end());
            
//             // Skip empty text boxes
//             if (element.text.empty() || element.text == " ") {
//                 continue;
//             }
            
//             element.bounds = box.bbox();
            
//             // Set estimated font properties based on box size and position
//             // This is an approximation - real implementation would extract actual font info
//             element.fontSize = element.bounds.height() * 0.8; // Rough estimate
//             element.fontName = "Default"; // Placeholder
//             element.colorHex = "#000000"; // Default black
            
//             elements.push_back(element);
//         }
//     }
//     catch (const std::exception& e) {
//         std::cerr << "Error extracting text elements: " << e.what() << std::endl;
//     }
    
//     return elements;
// }

// // Enhanced page analysis using virtual grid
// std::pair<PageAnalysis, VirtualGrid> analyzePageContentWithGrid(poppler::page* page) {
//     std::cout << "Starting enhanced page content analysis with virtual grid..." << std::endl;
    
//     PageAnalysis analysis;
//     VirtualGrid grid(0, 0); // Initialize with default values
    
//     try {
//         // Get page dimensions
//         poppler::rectangle<double> rect = page->page_rect();
//         double pageWidth = rect.width();
//         double pageHeight = rect.height();
        
//         // Initialize virtual grid with proper dimensions
//         grid = VirtualGrid(pageWidth, pageHeight);
        
//         // Extract text elements
//         std::vector<TextElement> textElements = extractTextElements(page);
//         std::cout << "Extracted " << textElements.size() << " text elements" << std::endl;
        
//         // Extract image elements (approximate)
//         std::vector<ImageElement> imageElements = extractImageElements(page);
//         std::cout << "Detected " << imageElements.size() << " image elements" << std::endl;
        
//         // Map elements to grid
//         for (const auto& element : textElements) {
//             grid.mapTextElement(element);
//         }
        
//         for (const auto& element : imageElements) {
//             grid.mapImageElement(element);
//         }
        
//         // Analyze blocks
//         grid.analyzeBlocks();
        
//         // Detect tables
//         grid.detectTables();
        
//         // Determine reading order
//         grid.detectReadingOrder();
        
//         // Identify patterns for compression
//         grid.identifyDuplicatePatterns();
        
//         // Print grid statistics
//         grid.printGridStats();
        
//         // Calculate approximate text density from grid
//         double pageArea = pageWidth * pageHeight;
//         double textArea = 0.0;
        
//         for (const auto& element : textElements) {
//             double elementArea = element.bounds.width() * element.bounds.height();
//             textArea += elementArea;
//         }
        
//         analysis.textDensity = textArea / pageArea;
//         analysis.imageDensity = imageElements.empty() ? 0.0 : 0.2;  // Rough estimate
//         analysis.whitespaceDensity = std::max(0.0, 1.0 - (analysis.textDensity + analysis.imageDensity));
//         analysis.hasTable = !imageElements.empty();  // Did we detect tables?
//         analysis.hasForm = false;  // Not implemented in this version
//         analysis.columnCount = 1;  // Default for now
//         analysis.contentType = "Grid Analyzed";  // Placeholder
//     }
//     catch (const std::exception& e) {
//         std::cerr << "Error in grid-based page analysis: " << e.what() << std::endl;
//         // Set fallback values
//         analysis.textDensity = 0.0;
//         analysis.imageDensity = 0.0;
//         analysis.whitespaceDensity = 1.0;
//         analysis.hasTable = false;
//         analysis.hasForm = false;
//         analysis.columnCount = 1;
//         analysis.contentType = "Analysis Failed";
//     }
    
//     std::cout << "Enhanced page content analysis complete." << std::endl;
//     return {analysis, grid};
// }


// void printAnalysisSummary(const PageAnalysis& analysis) {
//     try {
//         std::cout << "\n=== Content Analysis Results ===\n"
//                 << "- Content Type: " << analysis.contentType << "\n"
//                 << "- Text Density: " << (analysis.textDensity * 100) << "%\n"
//                 << "- Image Density (estimated): " << (analysis.imageDensity * 100) << "%\n"
//                 << "- Whitespace: " << (analysis.whitespaceDensity * 100) << "%\n"
//                 << "- Has Tables: " << (analysis.hasTable ? "Yes" : "No") << "\n"
//                 << "- Has Form Elements: " << (analysis.hasForm ? "Yes" : "No") << "\n"
//                 << "- Estimated Column Count: " << analysis.columnCount << "\n";
        
//         // Print information about significant alignments
//         if (!analysis.horizontalAlignments.empty()) {
//             std::cout << "- Significant Horizontal Alignments:\n";
//             for (size_t i = 0; i < std::min(size_t(3), analysis.horizontalAlignments.size()); ++i) {
//                 std::cout << "  * Position " << analysis.horizontalAlignments[i].first 
//                         << ": " << analysis.horizontalAlignments[i].second << " alignments\n";
//             }
//         }
        
//         std::cout << "==================================\n";
//     } catch (const std::exception& e) {
//         std::cerr << "Error printing analysis summary: " << e.what() << std::endl;
//     }
// }

// std::string compressZlib(const std::string& data) {
//     uLongf compressedSize = compressBound(data.size());
//     std::vector<Bytef> compressedData(compressedSize);
    
//     int result = compress2(
//         compressedData.data(),    // Destination
//         &compressedSize,          // Destination length
//         (const Bytef*)data.data(),// Source
//         data.size(),              // Source length
//         Z_BEST_COMPRESSION        // Maximum compression
//     );
    
//     if (result != Z_OK) {
//         std::cerr << "Error compressing data: " << result << std::endl;
//         return data; // Return original if compression fails
//     }
    
//     // Create header with original size (needed for decompression)
//     struct CompressedHeader {
//         uint32_t originalSize;    // Size before compression
//         uint32_t compressedSize;  // Size after compression
//     };
    
//     CompressedHeader header;
//     header.originalSize = data.size();
//     header.compressedSize = compressedSize;
    
//     // Combine header and compressed data
//     std::string finalData;
//     finalData.append(reinterpret_cast<char*>(&header), sizeof(CompressedHeader));
//     finalData.append(reinterpret_cast<char*>(compressedData.data()), compressedSize);
    
//     return finalData;
// }

// // Helper function to decompress data with zlib
// std::string decompressZlib(const std::string& compressedData) {
//     if (compressedData.size() < sizeof(CompressedHeader)) {
//         std::cerr << "Invalid compressed data" << std::endl;
//         return compressedData;
//     }
    
//     const CompressedHeader* header = reinterpret_cast<const CompressedHeader*>(compressedData.data());
//     uint32_t originalSize = header->originalSize;
//     uint32_t compressedSize = header->compressedSize;
    
//     std::vector<Bytef> decompressedData(originalSize);
//     uLongf decompressedLength = originalSize;
    
//     int result = uncompress(
//         decompressedData.data(),      // Destination
//         &decompressedLength,          // Destination length
//         (const Bytef*)(compressedData.data() + sizeof(CompressedHeader)), // Source
//         compressedSize                // Source length
//     );
    
//     if (result != Z_OK) {
//         std::cerr << "Error decompressing data: " << result << std::endl;
//         return compressedData; // Return original if decompression fails
//     }
    
//     return std::string(reinterpret_cast<char*>(decompressedData.data()), decompressedLength);
// }
// void buildFontTable(int baseResolutionX, int baseResolutionY, 
//                    const std::vector<std::vector<Cell>>& baseGrid,
//                    std::map<std::string, uint8_t>& fontTable, 
//                    std::vector<std::string>& fontEntries) {
//     std::set<std::string> uniqueFonts;
    
//     // Collect all unique fonts
//     for (int y = 0; y < baseResolutionY; y++) {
//         for (int x = 0; x < baseResolutionX; x++) {
//             const Cell& cell = baseGrid[y][x];
//             if (!cell.isWhitespace && !cell.fontName.empty()) {
//                 uniqueFonts.insert(cell.fontName);
//             }
//         }
//     }
    
//     // Assign indices to each unique font
//     uint8_t index = 0;
//     for (const auto& font : uniqueFonts) {
//         fontTable[font] = index;
//         fontEntries.push_back(font);
//         index++;
//     }
// }




// // Updated main function to use the virtual grid system
// int main(int argc, char* argv[]) {
//     try {
//         // Default filename or use command line argument
//         std::string filename = "sample.pdf";
//         if (argc > 1) {
//             filename = argv[1];
//         }

//         std::cout << "Analyzing PDF file: " << filename << std::endl;
        
//         // Load the PDF document
//         std::unique_ptr<poppler::document> doc(poppler::document::load_from_file(filename));
//         if (!doc) {
//             std::cerr << "Failed to open the PDF file: " << filename << std::endl;
//             return 1;
//         }
        
//         std::cout << "Successfully opened PDF with " << doc->pages() << " pages." << std::endl;
        
//         // Process each page in the document
//         for (int i = 0; i < doc->pages(); ++i) {
//             std::cout << "\n=== Processing Page " << (i+1) << " of " << doc->pages() << " ===\n";
            
//             try {
//                 // Create the page object
//                 std::unique_ptr<poppler::page> pg(doc->create_page(i));
//                 if (!pg) {
//                     std::cerr << "Failed to load page " << (i+1) << std::endl;
//                     continue;
//                 }
                
//                 // Get page dimensions
//                 poppler::rectangle<double> rect = pg->page_rect();
//                 double pageWidth = rect.width();
//                 double pageHeight = rect.height();
//                 std::cout << "Page size: " << pageWidth << " x " << pageHeight << " points\n";
                
//                 // Extract text content for display
//                 poppler::byte_array text_bytes = pg->text().to_utf8();
//                 std::string text_content(text_bytes.begin(), text_bytes.end());
                
//                 // Display the extracted text (limited to 500 chars for large docs)
//                 std::cout << "Extracted text:\n" << 
//                     (text_content.length() > 500 ? text_content.substr(0, 500) + "..." : text_content) 
//                     << std::endl;
                
//                 // Analyze page content with virtual grid
//                 try {
//                     auto [analysis, grid] = analyzePageContentWithGrid(pg.get());                    
                    
//                     // Print analysis results
//                     printAnalysisSummary(analysis);
                    
//                     // Create output filename (remove .pdf extension if present)
//                     std::string baseName = filename;
//                     size_t extPos = baseName.find_last_of('.');
//                     if (extPos != std::string::npos && baseName.substr(extPos) == ".pdf") {
//                         baseName = baseName.substr(0, extPos);
//                     }
//                     std::string outputFilename = baseName + ".bgdf";
                    
//                     // Use the optimized binary format for maximum compression
//                     std::string binaryData = grid.toCompressedBinaryEfficient();
                    
//                     // Apply final zlib compression to the entire file
//                     std::string compressedData = compressZlib(binaryData);
                    
//                     // Write the compressed file
//                     grid.writebgdfFile(outputFilename, compressedData);
                    
//                     std::cout << "Saved highly compressed bgdf file: " << outputFilename << std::endl;
//                 } catch (const std::exception& e) {
//                     std::cerr << "Error in page analysis: " << e.what() << std::endl;
//                 }
//             } catch (const std::exception& e) {
//                 std::cerr << "Error processing page " << (i+1) << ": " << e.what() << std::endl;
//             }
//         }
        
//         std::cout << "\nPDF analysis complete!\n";
//         return 0;
//     }
//     catch (const std::exception& e) {
//         std::cerr << "Error: " << e.what() << std::endl;
//         return 1;
//     }
//     catch (...) {
//         std::cerr << "Unknown error occurred." << std::endl;
//         return 1;
//     }
// }