#include "board.hpp"

#include <cstdint>
#include <iostream>
#include <sys/types.h>

void print_bitboard(uint64_t bb, const std::string& title)
{
    std::cout << title << std::endl;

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

uint64_t pos_mask(int col, int row)
{
    if (col < 0 || row < 0)
        return 0ULL;

    return 1ULL << (8 * row + col);
}

uint64_t col_mask(int col)
{
    if (col < 0)
        return 0ULL;

    return 0x0101010101010101ULL << col;
}

uint64_t row_mask(int row)
{
    if (row < 0)
        return 0ULL;

    return 0xFFULL << (8 * row);
}

PieceColor toggle_color(PieceColor color)
{
    return color == PieceColor::White ? PieceColor::Black : PieceColor::White;
}

PieceColor bitboard_color(int i)
{
    return static_cast<PieceColor>(i / 6);
}
Board::Board()
    : m_bitboards{
          WHITE_PAWNS, WHITE_ROOKS, WHITE_KNIGHTS, WHITE_BISHOPS, WHITE_QUEEN, WHITE_KING,
          BLACK_PAWNS, BLACK_ROOKS, BLACK_KNIGHTS, BLACK_BISHOPS, BLACK_QUEEN, BLACK_KING,
      }
{}

Board::~Board() {}

char Board::piece_at(int col, int row) const
{
    uint64_t mask = pos_mask(col, row);

    for (int i = 0; i < 12; i++)
    {
        if (mask & m_bitboards[i])
            return Board::SYMBOLS[i];
    }

    return ' ';
}

PieceColor Board::color_at(int col, int row) const
{
    return color_at(pos_mask(col, row));
}

PieceColor Board::color_at(uint64_t mask) const
{
    for (int i = 0; i < 12; i++)
    {
        if (mask & m_bitboards[i])
            return bitboard_color(i);
    }

    return PieceColor::White;
}

uint64_t Board::line(int col, int row, Direction direction) const
{
    uint64_t target_mask = pos_mask(col, row);
    uint64_t origin_mask = target_mask;
    uint64_t line_mask = 0ULL;
    uint64_t pieces = all_pieces_mask();

    do
    {
        if (target_mask & col_mask(0) &&
            (direction == Direction::NorthWest || direction == Direction::West ||
             direction == Direction::SouthWest))
            break;

        if (target_mask & col_mask(7) &&
            (direction == Direction::NorthEast || direction == Direction::East ||
             direction == Direction::SouthEast))
            break;

        if (target_mask & row_mask(0) &&
            (direction == Direction::SouthWest || direction == Direction::South ||
             direction == Direction::SouthEast))
            break;

        if (target_mask & row_mask(7) &&
            (direction == Direction::NorthWest || direction == Direction::North ||
             direction == Direction::NorthEast))
            break;

        switch (direction)
        {
        case Direction::North:
            target_mask = target_mask << 8;
            break;
        case Direction::NorthEast:
            target_mask = target_mask << 9;
            break;
        case Direction::East:
            target_mask = target_mask << 1;
            break;
        case Direction::SouthEast:
            target_mask = target_mask >> 7;
            break;
        case Direction::South:
            target_mask = target_mask >> 8;
            break;
        case Direction::SouthWest:
            target_mask = target_mask >> 9;
            break;
        case Direction::West:
            target_mask = target_mask >> 1;
            break;
        case Direction::NorthWest:
            target_mask = target_mask << 7;
            break;
        }

        line_mask |= target_mask;
    } while (!(target_mask & pieces));

    return line_mask;
}

void Board::move(int fcol, int frow, int tcol, int trow)
{
    uint64_t fmask = pos_mask(fcol, frow);
    uint64_t tmask = pos_mask(tcol, trow);

    for (int i = 0; i < 12; i++)
    {
        if (!(fmask & m_bitboards[i]))
            continue;

        m_bitboards[i] = ~(fmask)&m_bitboards[i];
        m_bitboards[i] = tmask | m_bitboards[i];
        break;
    }
}

uint64_t Board::moves(int col, int row) const
{
    uint64_t mask = pos_mask(col, row);

    if (!(mask & all_pieces_mask()))
        return 0ULL;

    for (int i = 0; i < 12; i++)
    {
        if (!(mask & m_bitboards[i]))
            continue;

        PieceColor color = bitboard_color(i);

        switch (i % 6)
        {
        case 0:
            return pawn_moves(col, row, color);
        case 1:
            return rook_moves(col, row, color);
        case 2:
            return knight_moves(col, row, color);
        case 3:
            return bishop_moves(col, row, color);
        case 4:
            return queen_moves(col, row, color);
        case 5:
            return king_moves(col, row, color);
        }
    }

    return 0ULL;
}

uint64_t Board::pawn_moves(int col, int row, PieceColor color) const
{
    bool is_white = color == PieceColor::White;

    uint64_t origin_mask = pos_mask(col, row);
    uint64_t empty_mask = ~all_pieces_mask();
    uint64_t enemies_mask = pieces_mask(toggle_color(color));
    uint64_t start_rank = is_white ? Board::WHITE_PAWNS : Board::BLACK_PAWNS;

    uint64_t moves_mask = 0ULL;

    moves_mask |= is_white ? origin_mask << 8 : origin_mask >> 8;

    if (origin_mask & start_rank)
        moves_mask |= is_white ? origin_mask << 16 : origin_mask >> 16;

    uint64_t not_a = ~col_mask(0);
    uint64_t not_h = ~col_mask(7);

    uint64_t left = is_white ? (origin_mask & not_a) << 7 : (origin_mask & not_a) >> 9;
    uint64_t right = is_white ? (origin_mask & not_h) << 9 : (origin_mask & not_h) >> 7;

    moves_mask |= (left | right) & enemies_mask;

    return moves_mask;
}

uint64_t Board::rook_moves(int col, int row, PieceColor color) const
{
    uint64_t moves_mask = 0ULL;

    moves_mask |= line(col, row, Direction::North);
    moves_mask |= line(col, row, Direction::East);
    moves_mask |= line(col, row, Direction::South);
    moves_mask |= line(col, row, Direction::West);

    moves_mask &= ~pieces_mask(color);

    return moves_mask;
}

uint64_t Board::knight_moves(int col, int row, PieceColor color) const
{
    uint64_t moves_mask = 0ULL;
    uint64_t origin_mask = pos_mask(col, row);

    uint64_t not_a = ~col_mask(0);
    uint64_t not_h = ~col_mask(7);
    uint64_t not_ab = ~(col_mask(0) | col_mask(1));
    uint64_t not_gh = ~(col_mask(6) | col_mask(7));

    moves_mask |= (origin_mask & not_h) << 17;
    moves_mask |= (origin_mask & not_a) << 15;
    moves_mask |= (origin_mask & not_h) >> 15;
    moves_mask |= (origin_mask & not_a) >> 17;
    moves_mask |= (origin_mask & not_gh) << 10;
    moves_mask |= (origin_mask & not_gh) >> 6;
    moves_mask |= (origin_mask & not_ab) << 6;
    moves_mask |= (origin_mask & not_ab) >> 10;

    moves_mask &= ~pieces_mask(color);

    return moves_mask;
}

uint64_t Board::bishop_moves(int col, int row, PieceColor color) const
{
    uint64_t moves_mask = 0ULL;

    moves_mask |= line(col, row, Direction::NorthEast);
    moves_mask |= line(col, row, Direction::SouthEast);
    moves_mask |= line(col, row, Direction::SouthWest);
    moves_mask |= line(col, row, Direction::NorthWest);

    moves_mask &= ~pieces_mask(color);

    return moves_mask;
}

uint64_t Board::queen_moves(int col, int row, PieceColor color) const
{
    uint64_t moves_mask = 0ULL;

    moves_mask |= line(col, row, Direction::North);
    moves_mask |= line(col, row, Direction::NorthEast);
    moves_mask |= line(col, row, Direction::East);
    moves_mask |= line(col, row, Direction::SouthEast);
    moves_mask |= line(col, row, Direction::South);
    moves_mask |= line(col, row, Direction::SouthWest);
    moves_mask |= line(col, row, Direction::West);
    moves_mask |= line(col, row, Direction::NorthWest);

    moves_mask &= ~pieces_mask(color);

    return moves_mask;
}

uint64_t Board::king_moves(int col, int row, PieceColor color) const
{
    uint64_t moves_mask = 0ULL;
    uint64_t origin_mask = pos_mask(col, row);

    uint64_t not_a = ~col_mask(0);
    uint64_t not_h = ~col_mask(7);

    moves_mask |= (origin_mask & not_a) >> 1;
    moves_mask |= (origin_mask & not_a) >> 9;
    moves_mask |= (origin_mask & not_a) << 7;
    moves_mask |= (origin_mask & not_h) << 1;
    moves_mask |= (origin_mask & not_h) << 9;
    moves_mask |= (origin_mask & not_h) >> 7;
    moves_mask |= origin_mask >> 8;
    moves_mask |= origin_mask << 8;

    moves_mask &= ~pieces_mask(color);

    return moves_mask;
}

uint64_t Board::pieces_mask(PieceColor color) const
{
    int start_i = color == PieceColor::Black ? 6 : 0;
    uint64_t mask = 0ULL;

    for (int i = start_i; i < start_i + 6; i++)
        mask |= m_bitboards[i];

    return mask;
}
uint64_t Board::all_pieces_mask() const
{
    return black_pieces_mask() | white_pieces_mask();
}

uint64_t Board::black_pieces_mask() const
{
    return pieces_mask(PieceColor::Black);
}

uint64_t Board::white_pieces_mask() const
{
    return pieces_mask(PieceColor::White);
}

void Board::print() const
{
    for (int row = 7; row >= 0; row--)
    {
        for (int col = 0; col < 8; col++)
            std::cout << " " << piece_at(col, row) << " ";

        std::cout << std::endl;
    }
}
