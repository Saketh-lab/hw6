#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <cctype>
#include <string>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
   
    HASH_INDEX_T operator()(const std::string& k) const
    {
        const int grp_s = 6;
        const int num_grps = 5;

        
        unsigned long long w[num_grps] = {0, 0, 0, 0, 0};

        int pos = static_cast<int>(k.size()); 
        int grp = num_grps - 1;

        while(pos > 0 && grp >= 0)
        {
            int start = pos - grp_s;
            if(start < 0)
            {
                start = 0;
            }

            unsigned long long val = 0;
            for(int i = start; i < pos; i++)
            {
                val = val * 36ULL + static_cast<unsigned long long>(letterDigitToNumber(k[i]));
            }

            w[grp] = val;
            pos = start;
            grp--;
        }

        
        HASH_INDEX_T h = 0;
        for(int i = 0; i < num_grps; i++)
        {
            h += static_cast<HASH_INDEX_T>(rValues[i]) * static_cast<HASH_INDEX_T>(w[i]);
        }
        return h;
    }

  
    HASH_INDEX_T  letterDigitToNumber(char letter) const
    {
        char c = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
        if(c >= 'a' && c  <= 'z')
        {
            return static_cast<HASH_INDEX_T>(c - 'a');
        }
        else if(c >= '0' && c <= '9')
        {
            return static_cast<HASH_INDEX_T>(26 + (c - '0'));
        }
      
    }


    void generateRValues()
    {
        
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  
        
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif