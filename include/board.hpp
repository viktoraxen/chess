#include <cstdint>
#include <string>

enum class PieceColor : int
{
    White = 0,
    Black = 1,
};

enum class Direction : int
{
    North = 0,
    NorthEast = 1,
    East = 2,
    SouthEast = 3,
    South = 4,
    SouthWest = 5,
    West = 6,
    NorthWest = 7,
};

class Board
{
  public:
    Board();
    ~Board();

    void print() const;
    char piece_at(int col, int row) const;
    PieceColor color_at(int col, int row) const;
    PieceColor color_at(uint64_t mask) const;
    void move(int fcol, int frow, int tcol, int trow);

    uint64_t moves(int col, int row) const;
    uint64_t pawn_moves(int col, int row, PieceColor color) const;
    uint64_t rook_moves(int col, int row, PieceColor color) const;
    uint64_t knight_moves(int col, int row, PieceColor color) const;
    uint64_t bishop_moves(int col, int row, PieceColor color) const;
    uint64_t queen_moves(int col, int row, PieceColor color) const;
    uint64_t king_moves(int col, int row, PieceColor color) const;

    uint64_t pieces_mask(PieceColor color) const;
    uint64_t all_pieces_mask() const;
    uint64_t black_pieces_mask() const;
    uint64_t white_pieces_mask() const;

    uint64_t line(int col, int row, Direction direction) const;

  private:
    uint64_t m_bitboards[12];

    static constexpr char SYMBOLS[] = "PRNBQKprnbqk";

    static const uint64_t BLACK_PAWNS = 0x00FF000000000000;
    static const uint64_t BLACK_ROOKS = 0x8100000000000000;
    static const uint64_t BLACK_KNIGHTS = 0x4200000000000000;
    static const uint64_t BLACK_BISHOPS = 0x2400000000000000;
    static const uint64_t BLACK_QUEEN = 0x0800000000000000;
    static const uint64_t BLACK_KING = 0x1000000000000000;

    static const uint64_t WHITE_PAWNS = 0x000000000000FF00;
    static const uint64_t WHITE_ROOKS = 0x0000000000000081;
    static const uint64_t WHITE_KNIGHTS = 0x0000000000000042;
    static const uint64_t WHITE_BISHOPS = 0x0000000000000024;
    static const uint64_t WHITE_QUEEN = 0x0000000000000008;
    static const uint64_t WHITE_KING = 0x0000000000000010;
};

void print_bitboard(uint64_t bb, const std::string& title = "");

uint64_t pos_mask(int col, int row);
uint64_t col_mask(int col);
uint64_t row_mask(int row);

PieceColor toggle_color(PieceColor color);
PieceColor bitboard_color(int i);
