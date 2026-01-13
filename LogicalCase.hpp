#pragma once
#include <memory>
#include "piece.hpp"
#include "position.hpp"

namespace chess {
    class LogicalCase  {
        

    public:
        LogicalCase(const Color& color, const Position& position, std::unique_ptr<Piece> piece );
        LogicalCase(const Color& color, const Position& position);
        LogicalCase() = default;
        const std::unique_ptr<Piece>& getPieceInfo()const;

        std::unique_ptr<Piece> getPiece();
        const Position& getPosition() const;
        Position position_;
        std::unique_ptr<Piece> piece_ = nullptr;
    private:

       
    };
}