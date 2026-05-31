#include <iostream>

// For illustrative purposes only, don't use this
unsigned int LCG16() // our PRNG
{
    // static：静态；不会重新初始化；保留状态；生命周期延长
    static unsigned int s_state{0}; // only initialized the first time this function is called

    // Generate the next number

    // We modify the state using large constants and intentional overflow to make it hard
    // for someone to casually determine what the next number in the sequence will be.

    s_state = 8253729 * s_state + 2396403; // first we modify the state
    return s_state % 32768;                // then we use the new state to generate the next number in the sequence
}

int main()
{
    // Print 100 random numbers
    for (int count{1}; count <= 100; ++count)
    {
        std::cout << LCG16() << '\t';

        // If we've printed 10 numbers, start a new row
        if (count % 10 == 0)
            std::cout << '\n';
    }

    return 0;
}
/*
4339    838     25337   15372   6783    2642    6021    19992   14859   26462
25105   13860   28567   6762    17053   29744   15139   9078    14633   2108
7343    642     17845   29256   5179    14222   26689   12884   8647    17050
8397    18528   17747   9126    28505   13420   32479   23218   21477   30328
20075   26558   20081   3716    13303   19146   24317   31888   12163   982
1417    16540   16655   4834    16917   23208   26779   30702   5281    19124
9767    13050   32045   4288    31155   17414   31673   11468   25407   11026
4165    7896    25291   26654   15057   26340   30807   31530   31581   1264
9187    25654   20969   30972   25967   9026    15989   17160   15611   14414
16641   25364   10887   9050    22925   22816   11795   25702   2073    9516


*/