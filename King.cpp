#include "king.hpp"
#include "board.hpp"
#include "kingException.hpp"
#include "LogicalBoard.hpp"

const int maxRoi = 2;
namespace chess {

    int King::instanceCount_ = 0;

    King::King(Color couleur) : Piece(TypePiece::King, couleur,
        "kd.png", "kl.png") {
        instanceCount_++;
        if (instanceCount_ > maxRoi) {
            std::cout << "Nombre de Roi Excede";

            throw KingException("Nombre de roi excede : (2)");

        }
    }



    std::unordered_set<Position, PositionHash> King::getMovementsList(const Position& start, chess::LogicalBoard& echiquier) const {
        std::unordered_set<Position, PositionHash> positions;
        std::vector<Position> displacementList = { Position(1, 0),
            Position(-1, 0),
            Position(0, 1),
            Position(0, -1),
            Position(1, 1),
            Position(1, -1),
            Position(-1, -1),
            Position(-1, 1), };

        for (auto disp : displacementList) {
            Position positionFutur(start.getX() + disp.getX(), start.getY() + disp.getY());
            if (positionFutur.isValid() &&
                (echiquier.isEmptyCase(positionFutur) || !echiquier.isColor(Piece::getColor(), positionFutur))) {
                positions.insert(positionFutur);
            }
        }
        return positions;
    }
    King::~King() {
        instanceCount_--;
    }
}