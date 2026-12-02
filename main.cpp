#include <iostream>
#include <unordered_map>
using namespace std;
#include "src/compress.hpp"

int main() {

string text = "Hello World";
unordered_map<char, string> huffmanCode;

Node* root = tree(text, huffmanCode);

string encodedString = "";


for (char c : text){
 encodedString += huffmanCode[c];
}
cout << "Encoded string: " << encodedString << endl;
cout << "Decoded string: " << decode(root, encodedString) << endl;

return 0;

}
