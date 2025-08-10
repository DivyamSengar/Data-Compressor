#include "HCTree.hpp"
#include <algorithm>
#include <iostream>
using namespace std;
        void destroy(HCNode *rooty, vector<HCNode*> nodes){
                if (rooty->c0) destroy(rooty->c0, nodes);
                if (rooty->c1) destroy(rooty->c1, nodes);
                nodes.erase(nodes.begin()+rooty->symbol);
                if (rooty) delete rooty;
        }
        HCTree::~HCTree(){
                destroy(root, leaves);
                // if (root) delete root;
                // for (int i = 0; i < leaves.size(); i++){
                //         if(leaves[i]) delete leaves[i];
                // }
        }
        /**
         * Use the Huffman algorithm to build a Huffman coding tree.
         * PRECONDITION: freqs is a vector of ints, such that freqs[i] is the frequency of occurrence of byte i in the input file.
         * POSTCONDITION: root points to the root of the trie, and leaves[i] points to the leaf node containing byte i.
         */
        void HCTree::build(const vector<int>& freqs){
                vector<HCNode*> temp;
                for (int i = 0; i < 256; i ++){
                        int f = freqs[i];
                        if (f != 0){
                                HCNode *curr = new HCNode(f, i);
                                temp.push_back(curr);
                        }
                }
                while (temp.size() != 1){
                        HCNode *min1 = temp[0];
                        int ind1 = 0;
                        for (int i = 0; i < temp.size(); i++){
                                if (temp[i]->count < min1->count){
                                        min1 = temp[i];
                                        ind1 = i;
                                }
                        }
                        temp.erase(temp.begin()+ind1);
                        HCNode *min2 = temp[0];
                        int ind2 = 0;
                        for (int i = 0; i < temp.size(); i++){
                                if (temp[i]->count < min2->count){
                                        min2 = temp[i];
                                        ind2 = i;
                                }
                        }
                        temp.erase(temp.begin()+ind2);
                        if (!min1->c0 && !min1->c1) leaves[min1->symbol] = min1;
                        if (!min2->c0 && !min2->c1) leaves[min2->symbol] = min2;
                        HCNode *parent = new HCNode(min1->count + min2->count, 0);
                        parent->c0 = min1;
                        parent->c1 = min2;
                        min1->p = parent;
                        min2->p = parent;
                        temp.push_back(parent);
                }
                root = temp[0];
        }
        
        /**
         * Write to the given FancyOutputStream the sequence of bits coding the given symbol.
         * PRECONDITION: build() has been called, to create the coding tree, and initialize root pointer and leaves vector.
         */
        void HCTree::encode(unsigned char symbol, FancyOutputStream & out) const{
                HCNode* curr = leaves[symbol];
                vector<int> bits;
                while (curr){
                        HCNode *temp = curr->p;
                        if(temp && temp->c0 == curr) bits.push_back(0);
                        else if (temp && temp->c1 == curr) bits.push_back(1);
                        curr = temp;
                }
                for (int i = bits.size()-1; i >=0; i--){
                        out.write_bit(bits[i]);
                }
        }

        /**
         * Return symbol coded in the next sequence of bits from the stream.
         * PRECONDITION: build() has been called, to create the coding tree, and initialize root pointer and leaves vector.
         */
        unsigned char HCTree::decode(FancyInputStream & in) const{
                unsigned char byte;
                HCNode *curr = root;
                while (true){
                        int bit = in.read_bit();
                        if (bit == 0) curr = curr->c0;
                        else if (bit == 1) curr = curr->c1;
                        if (!curr->c0 && !curr->c1){
                                byte = curr->symbol;
                                break;
                        }
                }
                return byte;
        }
