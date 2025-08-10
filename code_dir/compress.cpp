#include <vector>
#include <algorithm>
#include <iostream>
#include "Helper.hpp"
#include "HCTree.hpp"
using namespace std;
struct int3b {
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
};
int3b convertInt(int count) {
    int3b returned;
    returned.byte1 = static_cast<unsigned char>(count & 0xFF);
    returned.byte2 = static_cast<unsigned char>((count >> 8) & 0xFF);
    returned.byte3 = static_cast<unsigned char>((count >> 16) & 0xFF);
    return returned;
} 
int main(int argc, char* argv[]){
    if (argc != 3) error("Incorrect/Insuffcient and/or too many Arguments");
    char* file= argv[1];
    FancyInputStream inp(file);
    int sizee = inp.filesize();
    if (sizee == 0){
        char * outputF = argv[2];
        FancyOutputStream of(outputF);
        return 0;
    }
    int byte = inp.read_byte();
    vector<int> freqs(256, 0);
    vector<unsigned char> bytes;
    while (byte != -1){
        freqs[(unsigned char)byte]++;
        bytes.push_back((unsigned char)byte);
        byte = inp.read_byte();
    }
    HCTree tree;
    tree.build(freqs);
    char * outputF = argv[2];
    FancyOutputStream of(outputF);
    for (int i = 0; i < freqs.size(); i ++){
        int3b curr = convertInt(freqs[i]);
        of.write_byte(curr.byte1);
        of.write_byte(curr.byte2);
        of.write_byte(curr.byte3);
    }
    for (unsigned char c : bytes){
       tree.encode(c, of);
    }
}
