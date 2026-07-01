#ifndef LAB2_PRINTS_H
#define LAB2_PRINTS_H

#include <iostream>
#include <string>
#include "sequence.h"

inline void print_sequence(Sequence<int>* seq, const std::string& label = "")
{
    if(!seq)
    {
        std::cout << label << "[не создана]\n";
        return;
    }

    std::cout << label << "[";
    for(int i = 0; i < seq->GetLen(); i++)
    {
        std::cout << seq->Get(i);
        if(i < seq->GetLen() - 1) std::cout << ", ";
    }
    std::cout << "] (длина: " << seq->GetLen() << ")\n";
}

#endif // LAB2_PRINTS_H