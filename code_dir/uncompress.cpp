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
int convertBack(int3b threeByte){
    int converted = (static_cast<int>(threeByte.byte1)) | (static_cast<int>(threeByte.byte2) << 8) 
    | (static_cast<int>(threeByte.byte3) << 16);
    return converted;
}
int main(int argc, char* argv[]){
    if (argc != 3) error("Incorrect/Insuffcient and/or too many Arguments");
    char* file= argv[1];
    FancyInputStream inp(file);
    int sizee = inp.filesize();
    if (sizee == 0){
        char* outputf = argv[2];
        FancyOutputStream of(outputf);
        return 0;
    }
    vector<int> freqs(256,0);
    int sum = 0;
    for (int i = 0; i <256; i++){
        unsigned char b1 = inp.read_byte();
        unsigned char b2 = inp.read_byte();
        unsigned char b3 = inp.read_byte();
        int3b curr;
        curr.byte1 = b1;
        curr.byte2 = b2;
        curr.byte3 = b3;
        int val = convertBack(curr);
        freqs[i] = val;
        sum+= val;
    }
    HCTree tree;
    tree.build(freqs);
    char* outputf = argv[2];
    FancyOutputStream of(outputf);
    for (int i = 0; i < sum; i++){
        unsigned char toWrite = tree.decode(inp);
        of.write_byte(toWrite);
    }




}
