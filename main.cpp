#include <iostream>
#include <unordered_map>
using namespace std;
#include "src/compress.hpp"

int main() {

string text = "Hello World";
unordered_map<char, string> huffmanCode;

tree(text, huffmanCode);

}
