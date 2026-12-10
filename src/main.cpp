#include <cstdint>
#include <raylib.h>

#include "board.hpp"

constexpr int SQ = 80;
constexpr int BOARD_PX = SQ * 8;

void draw_board(
    const Board& board, int selected_col, int selected_row, uint64_t moves, uint64_t attacks)
{
    const Color light_sq = {240, 217, 181, 255};
    const Color dark_sq = {181, 136, 99, 255};
    const Color move_sq = {66, 227, 255, 128};
    const Color attack_sq = {255, 79, 57, 128};

    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            int x = col * SQ;
            int y = (7 - row) * SQ;

            bool light = (col + row) % 2 != 0;
            DrawRectangle(x, y, SQ, SQ, light ? light_sq : dark_sq);

            if (col == selected_col && row == selected_row)
                DrawRectangle(x, y, SQ, SQ, Fade(YELLOW, 0.4f));

            uint64_t bit = uint64_t{1} << (8 * row + col);

            if (moves & bit)
                DrawRectangle(x, y, SQ, SQ, move_sq);

            if (attacks & bit)
                DrawRectangle(x, y, SQ, SQ, attack_sq);

            char c = board.piece_at(col, row);
            if (c == ' ')
                continue;

            bool is_white = c >= 'A' && c <= 'Z';
            Color text_color = is_white ? RAYWHITE : BLACK;
            int font_size = SQ * 2 / 3;
            char buf[2] = {c, '\0'};
            int text_w = MeasureText(buf, font_size);
            DrawText(buf, x + (SQ - text_w) / 2, y + (SQ - font_size) / 2, font_size, text_color);
        }
    }
}

int main()
{
    InitWindow(BOARD_PX, BOARD_PX, "chess");
    SetTargetFPS(60);

    Board board;
    int selected_col = -1;
    int selected_row = -1;
    uint64_t available = 0ULL;
    uint64_t moves = 0ULL;
    uint64_t attacks = 0ULL;

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            int mx = GetMouseX();
            int my = GetMouseY();

            if (mx >= 0 && mx < BOARD_PX && my >= 0 && my < BOARD_PX)
            {
                int col = mx / SQ;
                int row = 7 - my / SQ;
                uint64_t target_mask = pos_mask(col, row);
                uint64_t selected_mask = pos_mask(selected_col, selected_row);

                if (selected_mask & target_mask || available & target_mask)
                {
                    if (available & target_mask)
                        board.move(selected_col, selected_row, col, row);

                    selected_col = -1;
                    selected_row = -1;
                    available = 0ULL;
                    moves = 0ULL;
                    attacks = 0ULL;
                }
                else if (board.piece_at(col, row) != ' ')
                {
                    selected_col = col;
                    selected_row = row;

                    PieceColor selected_color = board.color_at(col, row);
                    PieceColor opponent_color = toggle_color(selected_color);

                    available = board.moves(col, row);
                    attacks = available & board.pieces_mask(opponent_color);
                    moves = available ^ attacks;
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        draw_board(board, selected_col, selected_row, moves, attacks);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
