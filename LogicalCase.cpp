#include "case.hpp"
#include <Qsize>
#include<LogicalCase.hpp>


namespace chess {

	LogicalCase::LogicalCase(const Color& color, const Position& position, std::unique_ptr<Piece> piece) :
		 position_(position), piece_(std::move(piece)) {
	}
	
    LogicalCase::LogicalCase(const Color& color, const Position& position) :
		LogicalCase(color, position,nullptr) {
	}

	const std::unique_ptr<Piece>& LogicalCase::getPieceInfo()const { return piece_; }

	std::unique_ptr<Piece> LogicalCase::getPiece() { return std::move(piece_); }

	const Position& LogicalCase::getPosition() const { return position_; }


}