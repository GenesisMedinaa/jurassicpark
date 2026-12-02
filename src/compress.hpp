#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>
#include <iomanip>
using namespace std;

//what the node needs to contain
struct Node {
    char v;
    int frqcy;
    Node* left;
    Node* right;

};

//node statement
Node* state(char character, int frequency, Node* left, Node* right) {
    Node* node = new Node();
    node->v = character;
    node->frqcy = frequency;
    node->left = left;
    node->right = right;
    return node;
};

//compare the frequency of the nodes
struct compare {
    bool operator()(Node* l, Node* r) {
        return l->frqcy > r->frqcy;
    }
};

//print the huffman code for each character
void print(Node* root, string code, unordered_map<char, string>& huffmanCode) {

    //base case
    if (root == nullptr) {
        return;
    }
    //check for leaf node
    if (!root->left && !root->right) {
        huffmanCode[root->v] = code;
    }
    print(root->left, code + "0", huffmanCode);
    print(root->right, code + "1", huffmanCode);
}

//create the huffman tree and generate the huffman codes
Node* tree(string text, unordered_map<char, string>& huffmanCode) {

    unordered_map<char, int> frequency;
    for (char v : text) {
        frequency[v]++;
    }
    priority_queue<Node*, vector<Node*>, compare> heap;

    for (auto& pair : frequency) {
        char v = pair.first;
        int frqcy = pair.second;
        heap.push(state(v, frqcy, nullptr, nullptr));
    }
    //keep going until there is only one node left in the heap
    while (heap.size() != 1) {
        Node* left = heap.top(); heap.pop();
        Node* right = heap.top(); heap.pop();

        //add children to get parent node
        int sum = left->frqcy + right->frqcy;
        heap.push(state('\0', sum, left, right));

    }
    //get the root node and print the huffman codes
    Node* root = heap.top();
    print(root, "", huffmanCode);

    //cleaned up output
    cout << "Symbol" << " " << "Frequency" << " " << "Huffman Code" << endl;
    for (auto& pair : huffmanCode) {
        cout << setw(6) << pair.first << setw(10) << frequency[pair.first] << setw(15) << pair.second <<  endl;
    }
    return root;
}

//decode the encoded string using the huffman tree 
string decode(Node* root, string str) {
    string result = "";
    Node* current = root;
    for (char c : str) {
        // run through the tree based on the encoded string
        if (c == '0') {
            current = current->left;
        } else {
            current = current->right;
        }
        //if leaf node then add character to result and go back to root
        if (!current->left && !current->right) {
            result += current->v;
            current = root;
        }
    }
    return result;
}
