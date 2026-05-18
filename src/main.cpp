#include <cstdint>
#include <iostream>

#include "board.hpp"

void print_bitboard(uint64_t bb)
{
    for (int row = 7; row >= 0; --row)
    {
        for (int col = 0; col < 8; ++col)
        {
            const uint64_t mask = uint64_t{1} << (8 * row + col);
            std::cout << ((bb & mask) ? " 1 " : " . ");
        }
        std::cout << '\n';
    }
}

int main()
{
    Board board;
    // board.move(1, 6, 1, 2);
    // board.move(7, 6, 7, 2);
    // board.move(0, 1, 0, 2);
    board.print();

    // print_bitboard(board.knight_moves(3, 3, Color::White));
    print_bitboard(board.king_moves(3, 1, Color::White));

    // board.move(0, 1, 0, 3);
    //
    // board.print();

    return 0;
}
