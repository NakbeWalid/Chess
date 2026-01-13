#include "RAII.hpp"


RAII::RAII(ui::Board& chessBoard, const chess::Position& start, const chess::Position& destination)
    : chessBoard(chessBoard), start_(start), destination_(destination) {
    chessBoard.moveTo(start_, destination_);
}

RAII::~RAII() {
    chessBoard.moveTo(destination_, start_);
}