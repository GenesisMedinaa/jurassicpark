#include <iostream>
#include <unordered_map>
using namespace std;
#include "src/compress.hpp"

int main() {

    //sample text to encode and decode
    string text = "Hello World";
    unordered_map<char, string> huffmanCode;
    Node* root = tree(text, huffmanCode);

    string encodedString = "";

    //add to encoded string based on huffman code
    for (char c : text){
        encodedString += huffmanCode[c];
    }
    cout << "Encoded: " << encodedString << endl;
    cout << "Decoded: " << decode(root, encodedString) << endl;

return 0;

}
