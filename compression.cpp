#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

struct Node {
    unsigned char ch;
    long long freq;
    Node* left;
    Node* right;
    Node(unsigned char c, long long f) {
        ch = c;
        freq = f;
        left = nullptr;
        right = nullptr;
    }
    Node(Node* l, Node* r) {
        ch = 0;
        freq = l->freq + r->freq;
        left = l;
        right = r;
    }
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};
string readFile(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        return "";
    }
    string text;
    char c;
    while (fin.get(c)) {
        text += c;
    }
    fin.close();
    return text;
}

vector<long long> countFrequencies(const string& text) {
    vector<long long> freq(256, 0);
    for (unsigned char c : text) {
        freq[c]++;
    }
    return freq;
}

Node* buildHuffmanTree(const vector<long long>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            pq.push(new Node((unsigned char)i, freq[i]));
        }
    }
    //Process empty file case
    if (pq.empty()) {
        return nullptr;
    }
    //Process single character case
    if (pq.size() == 1) {
        Node* only = pq.top();
        pq.pop();

        Node* dummy = new Node((unsigned char)0, 0);
        Node* root = new Node(dummy, only);
        return root;
    }
    while (pq.size() > 1) {
        Node* left = pq.top();
        pq.pop();

        Node* right = pq.top();
        pq.pop();

        Node* parent = new Node(left, right);
        pq.push(parent);
    }

    return pq.top();
}

void buildCodes(Node* root, const string& path, vector<string>& codes) {
    if (root == nullptr) {
        return;
    }
    if (root->left == nullptr && root->right == nullptr) {
        if (path == "") {
            codes[root->ch] = "0";
        } else {
            codes[root->ch] = path;
        }
        return;
    }

    buildCodes(root->left, path + "0", codes);
    buildCodes(root->right, path + "1", codes);
}

string encodeText(const string& text, const vector<string>& codes) {
    string bits;

    for (unsigned char c : text) {
        bits += codes[c];
    }
    return bits;
}

vector<unsigned char> bitsToBytes(const string& bits) {
    vector<unsigned char> bytes;

    for (size_t i = 0; i < bits.size(); i += 8) {
        unsigned char value = 0;
        for (int j = 0; j < 8; j++) {
            value <<= 1;
            if (i + j < bits.size() && bits[i + j] == '1') {
                value |= 1;
            }
        }
        bytes.push_back(value);
    }
    return bytes;
}

string makeOutputName(const string& inputName) {
    size_t dotPos = inputName.rfind('.');
    if (dotPos == string::npos) {
        return inputName + ".zip301";
    }
    return inputName.substr(0, dotPos) + ".zip301";
}

void writeCompressedFile(const string& outName,
                         const vector<string>& codes,
                         const string& bits) {
    ofstream fout(outName, ios::binary);

    if (!fout) {
        cout << "Could not create output file." << endl;
        return;
    }
    //Write codes table
    //Format: code + space + ASCII decimal value
    for (int i = 0; i < 256; i++) {
        if (codes[i] != "") {
            fout << codes[i] << " " << i << "\n";
        }
    }
    //Write separator
    fout << "*****\n";
    //Write length of bits
    fout << bits.size() << "\n";
    //Write bits as bytes
    vector<unsigned char> bytes = bitsToBytes(bits);
    for (unsigned char b : bytes) {
        fout.write(reinterpret_cast<const char*>(&b), 1);
    }
    fout.close();
}

void deleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: zip301 <inputfile.txt>" << endl;
        return 1;
    }
    string inputName = argv[1];
    string text = readFile(inputName);
    //Error detection for file reading
    ifstream test(inputName, ios::binary);
    if (!test) {
        cout << "File not found." << endl;
        return 1;
    }

    test.close();
    vector<long long> freq = countFrequencies(text);
    Node* root = buildHuffmanTree(freq);
    vector<string> codes(256, "");
    buildCodes(root, "", codes);
    string bits = encodeText(text, codes);
    string outName = makeOutputName(inputName);
    writeCompressedFile("output/"+outName, codes, bits);
    cout << "Compressed file created: " << outName << endl;
    deleteTree(root);
    return 0;
}