// Compile w/:       g++ -std=c++23 snowflake.cpp -o snowflake
#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <unordered_set>

using namespace std;

typedef uint32_t TGameState ; // bits 0-18 are set if a peg occupies that hole; unset if it is empty
typedef uint8_t TJumpPath[3]; // Three numbers A, B, C; a peg in hole #A can jump over and claim a peg in hole #B if hole #C is open;
                                // and a peg in C jump over B into A.
/*
        13             14
         \             /
          \     7     /
           \   / \   /
            \ /   \ /
      12 --- 6 --- 1 --- 8
        \   / \   / \   /
         \ /   \ /   \ /
18 ------ 5 --- 0 --- 2 ------ 15
         / \   / \   / \
        /   \ /   \ /   \
      11 --- 4 --- 3 --- 9
            / \   / \
           /   \ /   \
          /     10    \
         /             \
        17             16
*/
const static TJumpPath AllPaths[] = { { 12, 6, 1}, { 6, 1, 8}, { 18, 5, 0}, {5, 0, 2}, { 0, 2, 15}, {11, 4, 3}, { 4, 3, 9},
                                    { 7, 1, 2}, {1, 2, 9}, {13, 6, 0}, {6, 0, 3}, {0, 3, 16}, {12, 5, 4}, {5, 4, 10},
                                    { 11, 5, 6}, {5, 6, 7}, {17, 4, 0}, {4, 0, 1}, {0, 1, 14}, {10, 3, 2}, {3, 2, 8} };
static unordered_set<TGameState> doneStates;
static unsigned int mostLeft = 0;

// returns True if the game can be brought to have one peg standing
bool EvaluateGameState(TGameState gameState) {
    if (popcount(gameState) == 1) return true;
    bool canContinue = false;

    for (const TJumpPath& jumpPath : AllPaths) {
        TGameState JumpMask = (1 << jumpPath[0]) | (1 << jumpPath[1]) | (1 << jumpPath[2]);
        TGameState SubGame = JumpMask & gameState;
        if (SubGame == (JumpMask ^ (1 << jumpPath[2])) || SubGame == (JumpMask ^ (1 << jumpPath[0]))) {
            canContinue = true;
            TGameState newGame = gameState ^ JumpMask;
            if (!doneStates.contains(newGame) && EvaluateGameState(newGame)) {
                /*
                if ((1 << jumpPath[0]) & newGame)
                cout << static_cast<unsigned int>(jumpPath[2]) << " over " << static_cast<unsigned int>(jumpPath[1]) << " to " << static_cast<unsigned int>(jumpPath[0]) << endl;
                else
                cout << static_cast<unsigned int>(jumpPath[0]) << " over " << static_cast<unsigned int>(jumpPath[1]) << " to " << static_cast<unsigned int>(jumpPath[2]) << endl;
                */
                return true;
            }
        }
    }

    doneStates.insert(gameState);
    if (!canContinue) {
        mostLeft = max(mostLeft, (unsigned int)popcount(gameState));
        if (popcount(gameState) == 13)
            cout << std::bitset<32>(gameState) << endl;
    }
    return false;
}

int main() {
    // effectively four starting states by symmetry:  0, 1, 7, and 13
    bool rval = EvaluateGameState(0b1111111111111111110) || EvaluateGameState(0b1111111111111111101) || EvaluateGameState(0b1111111111101111111) || EvaluateGameState(0b1111101111111111111);
    cout << "States evaluated: " << doneStates.size() << endl;
    cout << "Most pegs remaining when stuck: " << mostLeft << endl;
    return rval;
}
