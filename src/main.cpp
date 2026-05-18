#include <cstdint>
#include <iostream>
#include <string>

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

bool parse_square(const std::string& s, int& col, int& row)
{
    if (s.size() != 2)
        return false;

    if (s[0] < 'a' || s[0] > 'h')
        return false;

    if (s[1] < '1' || s[1] > '8')
        return false;

    col = s[0] - 'a';
    row = s[1] - '1';

    return true;
}

void redraw(const Board& board)
{
    std::cout << "\033[2J\033[H";
    board.print();
}

int main()
{
    Board board;
    redraw(board);

    std::string first, second;
    while (std::cout << "> " && std::cin >> first)
    {
        if (first == "q" || first == "quit")
            break;

        int fcol, frow, tcol, trow;
        if (!parse_square(first, fcol, frow))
        {
            std::cout << "bad input (try: e2 e4 or q)\n";
            continue;
        }

        uint64_t available = board.moves(fcol, frow);
        if (available == 0ULL)
        {
            std::cout << "no moves available\n";
            continue;
        }
        print_bitboard(available);

        while (true)
        {
            std::cout << "to> ";
            if (!(std::cin >> second))
                return 0;

            if (!parse_square(second, tcol, trow))
            {
                std::cout << "bad input\n";
                continue;
            }

            uint64_t target = uint64_t{1} << (8 * trow + tcol);
            if (!(target & available))
            {
                std::cout << "illegal move\n";
                continue;
            }

            break;
        }

        board.move(fcol, frow, tcol, trow);
        redraw(board);
    }
    return 0;
}
