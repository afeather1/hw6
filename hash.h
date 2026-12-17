#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>
#include <cctype>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        unsigned long long w[5] = {0, 0, 0, 0, 0};

        // Process groups of 6 characters starting from the end of the string.
        // w[4] holds the last 6 characters, w[3] the 6 before that, etc.
        int end = static_cast<int>(k.size());   // one past the last char of the current group
        int wIdx = 4;
        while(end > 0 && wIdx >= 0)
        {
            int start = end - 6;
            if(start < 0) start = 0;

            // Base-36 conversion (Horner's method), leading zeros implied
            unsigned long long value = 0;
            for(int i = start; i < end; ++i)
            {
                value = value * 36ULL + static_cast<unsigned long long>(letterDigitToNumber(k[i]));
            }
            w[wIdx] = value;

            end = start;
            --wIdx;
        }

        unsigned long long h = 0;
        for(int i = 0; i < 5; ++i)
        {
            h += static_cast<unsigned long long>(rValues[i]) * w[i];
        }
        return static_cast<HASH_INDEX_T>(h);
    }

    // Convert a-z (or A-Z) to 0-25 and '0'-'9' to 26-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        if(letter >= '0' && letter <= '9')
        {
            return static_cast<HASH_INDEX_T>(letter - '0') + 26;
        }
        char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
        if(lower >= 'a' && lower <= 'z')
        {
            return static_cast<HASH_INDEX_T>(lower - 'a');
        }
        return 0; // should not happen given the problem's assumptions
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
