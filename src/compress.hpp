using namespace std;
#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>


//what the node needs to contain
struct Node {
    char v;
    int frqcy;
    Node* left;
    Node* right;

};

//create state based on node structure 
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
        return;
    }

    print(root->left, code + "0", huffmanCode);
    print(root->right, code + "1", huffmanCode);
}


//create the huffman tree and generate the huffman codes
void tree(string text, unordered_map<char, string>& huffmanCode) {

    unordered_map<char, int> frequency;
    for (char v : text) {
        frequency[v]++;
    }

    priority_queue<Node*, vector<Node*>, compare> heap;

    for (auto& pair : frequency) {
        heap.push(state(pair.first, pair.second, nullptr, nullptr));

        //keep going until there is only one node left in the heap
        while (heap.size() != 1) {
            Node* left = heap.top(); heap.pop();
            Node* right = heap.top(); heap.pop();

            //add children to get parent node frequency
            int sum = left->frqcy + right->frqcy;
            heap.push(state('\0', sum, left, right));
        }
    }
    Node* root = heap.top();
        print(root, "", huffmanCode);

    string f = "";
    for (char v : text) {
        
        f += huffmanCode[v];
    }
}
