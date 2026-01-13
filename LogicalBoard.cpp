#include "logicalboard.hpp"
#include "king.hpp"
#include "tower.hpp"
#include "knight.hpp"
#include "kingException.hpp"

namespace chess {


    void LogicalBoard::initializeBoard() {
        plateau_.resize(8);
        for (int i = 0; i < 8; ++i) {
            plateau_[i].resize(8);
        }
    }

    LogicalBoard::LogicalBoard() {
        initializeBoard();
    }
    Case& LogicalBoard::getCase(const Position& position) {
        return *plateau_[position.getX()][position.getY()];
    }

    void LogicalBoard::setCase(const Position& position, std::unique_ptr<Piece> piece) {
        getCase(position).setPiece(std::move(piece));
    }

    bool LogicalBoard::isEmptyCase(const Position& position) {
        return getCase(position).getPieceInfo() == nullptr;
    }

    Color LogicalBoard::getInverseColor(const Color& color) {
        return (color == Color::White) ? Color::Black : Color::White;
    }
    void LogicalBoard::selectPostions(bool select) {
        std::unordered_set<chess::Position, chess::PositionHash> positions = getFilteredMovement();
        for (auto position : positions) {
            getCase(position).setSelect(select);
        }
    }
   
    Position LogicalBoard::kingPosition(const Color& color) {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                Position pos(i, j);
                if ((getCase(pos).getPieceInfo() != nullptr) && (getCase(pos).getPieceInfo()->getColor() == color)
                    && (getCase(pos).getPieceInfo()->getTypePiece() == TypePiece::King)) {
                    return pos;
                }
            }
        }
        return {};
    }

    bool LogicalBoard::isCheck(const Color& color) {
        std::unordered_set<Position, PositionHash> positions = getAllMovements(getInverseColor(color));
        return positions.find(kingPosition(color)) != positions.end();
    }

    bool LogicalBoard::isCheckMate() {
        std::unordered_set<Position, PositionHash> positions = getAllMovements(player_);
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                Position pos(i, j);
                if ((getCase(pos).getPieceInfo() != nullptr) && (getCase(pos).getPieceInfo()->getColor() == player_)) {
                    lastSelected_ = std::make_unique<Position>(pos);
                    if (!getFilteredMovement().empty()) {
                        lastSelected_ = nullptr;
                        return false;
                    }
                }
            }
        }
        lastSelected_ = nullptr;
        return true;
    }

    std::unordered_set<Position, PositionHash> LogicalBoard::getFilteredMovement() {
        std::unordered_set<Position, PositionHash> positions = getCase(*lastSelected_).getPieceInfo()->getMovementsList(*lastSelected_, *this);
        std::erase_if(positions, [&](const Position& pos) {
            std::unique_ptr<Piece> piece = getCase(pos).getPiece();
            moveTo(*lastSelected_, pos);
            if (isCheck(player_)) {
                moveTo(pos, *lastSelected_);
                getCase(pos).setPiece(std::move(piece));
                return true;
            }
            moveTo(pos, *lastSelected_);
            getCase(pos).setPiece(std::move(piece));
            return false;
            });
        return positions;
    }

    void LogicalBoard::moveTo(const Position& start, const Position& destination, bool) {
        getCase(destination).setPiece(getCase(start).getPiece());
        getCase(start).setPiece(nullptr);
    }

    void LogicalBoard::moveToValid(const Position& start, const Position& destination) {
        std::unordered_set<Position, PositionHash> positions = getFilteredMovement();
        auto it = positions.find(destination);
        if (it != positions.end()) {
            getCase(destination).setPiece(getCase(start).getPiece());
            getCase(start).setPiece(nullptr);
            player_ = getInverseColor(player_);
        }
    }

    bool LogicalBoard::isColor(Color color, const Position& position) {
        return getCase(position).getPieceInfo()->getColor() == color;
    }

    std::unordered_set<Position, PositionHash> LogicalBoard::getAllMovements(const Color& color) {
        std::unordered_set<Position, PositionHash> positions;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                Position pos(i, j);
                if ((getCase(pos).getPieceInfo() != nullptr) && getCase(pos).getPieceInfo()->getColor() == color) {
                    auto tempPositions = getCase(pos).getPieceInfo()->getMovementsList(pos, *this);
                    positions.insert(tempPositions.begin(), tempPositions.end());
                }
            }
        }
        return positions;
    }

    void LogicalBoard::emptyBoard() {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                plateau_[i][j]->setPiece(nullptr);
            }
        }
    }

    void LogicalBoard::setBoard(int modifier) {
        using namespace chess;
        using std::make_unique;
        emptyBoard();
        ready_ = true;
        if (modifier == 0) {
            try { plateau_[0][4]->setPiece(std::make_unique<King>(Color::Black), true); }
            catch (const KingException& e) {}

            plateau_[1][5]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[1][2]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[0][0]->setPiece(std::make_unique<Tower>(Color::Black), true);
            plateau_[0][7]->setPiece(std::make_unique<Tower>(Color::Black), true);

            try { plateau_[7][4]->setPiece(std::make_unique<King>(Color::White), true); }
            catch (const KingException& e) {}

            plateau_[6][5]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[6][2]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[7][0]->setPiece(std::make_unique<Tower>(Color::White), true);
            plateau_[7][7]->setPiece(std::make_unique<Tower>(Color::White), true);
        }
        else if (modifier == 1) {
            try { plateau_[0][1]->setPiece(std::make_unique<King>(Color::Black), true); }
            catch (const KingException& e) {}

            plateau_[2][3]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[1][2]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[5][0]->setPiece(std::make_unique<Tower>(Color::Black), true);
            plateau_[0][7]->setPiece(std::make_unique<Tower>(Color::Black), true);

            try { plateau_[5][0]->setPiece(std::make_unique<King>(Color::White), true); }
            catch (const KingException& e) {}

            plateau_[7][3]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[6][2]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[4][4]->setPiece(std::make_unique<Tower>(Color::White), true);
            plateau_[7][4]->setPiece(std::make_unique<Tower>(Color::White), true);
        }
        else if (modifier == 2) {
            try { plateau_[0][5]->setPiece(std::make_unique<King>(Color::Black), true); }
            catch (const KingException& e) {}

            plateau_[3][5]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[3][2]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[1][0]->setPiece(std::make_unique<Tower>(Color::Black), true);
            plateau_[1][7]->setPiece(std::make_unique<Tower>(Color::Black), true);

            try { plateau_[7][5]->setPiece(std::make_unique<King>(Color::White), true); }
            catch (const KingException& e) {}

            plateau_[4][5]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[4][2]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[7][1]->setPiece(std::make_unique<Tower>(Color::White), true);
            plateau_[6][6]->setPiece(std::make_unique<Tower>(Color::White), true);
        }
        else if (modifier == 3) {
            try { plateau_[0][5]->setPiece(std::make_unique<King>(Color::Black), true); }
            catch (const KingException& e) {}

            plateau_[3][5]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[3][2]->setPiece(std::make_unique<Knight>(Color::Black), true);
            plateau_[2][0]->setPiece(std::make_unique<Tower>(Color::Black), true);
            plateau_[2][7]->setPiece(std::make_unique<Tower>(Color::Black), true);

            try { plateau_[7][4]->setPiece(std::make_unique<King>(Color::White), true); }
            catch (const chess::KingException& e) {}

            try { plateau_[4][4]->setPiece(std::make_unique<King>(Color::White), true); }
            catch (const KingException& e) {}

            plateau_[4][5]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[4][2]->setPiece(std::make_unique<Knight>(Color::White), true);
            plateau_[6][4]->setPiece(std::make_unique<Tower>(Color::White), true);
            plateau_[6][7]->setPiece(std::make_unique<Tower>(Color::White), true);
        }
    }

    void LogicalBoard::endGame() {
        ready_ = false;
        checkMate_ = true;
    }

    bool LogicalBoard::isValidClick(const Position& position) {
        if (checkMate_) { return false; }
        else if (lastSelected_ == nullptr) {
            if (turnedRed_) { getCase(redPosition_).setSelect(false); }
            if (getCase(position).getPieceInfo() != nullptr && getCase(position).getPieceInfo()->getColor() == player_) {
                if (getCase(position).getPieceInfo() != nullptr) {
                    lastSelected_ = std::make_unique<chess::Position>(position);
                    getCase(*lastSelected_).setSelect(true);
                    selectPostions(true);
                    gameInProgress_ = true;
                }
            }
            return false;
        }

        else if ((lastSelected_ != nullptr) && (*lastSelected_) == position) {
            selectPostions(false);
            getCase(*lastSelected_).setSelect(false);
            lastSelected_ = nullptr;
            return false;
        }

        else if ((getCase(position).getPieceInfo() != nullptr) &&
            (getCase(position).getPieceInfo()->getColor() == getCase(*lastSelected_).getPieceInfo()->getColor())) {
            getCase(*lastSelected_).setSelect(false);
            selectPostions(false);
            lastSelected_ = std::make_unique<chess::Position>(position);
            getCase(*lastSelected_).setSelect(true);
            selectPostions(true);
            return false;
        }

        return true;
    }
}