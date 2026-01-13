#include "Position.hpp"

const int MAX = 7;
const int MIN = 0;
namespace chess {


	Position::Position() : x_(MIN), y_(MIN) {}

	Position::Position(int x, int y) : x_(x), y_(y) {}

	Position::Position(const Position& other) : x_(other.x_), y_(other.y_) {}

	int Position::getX() const { return x_; }

	int Position::getY() const { return y_; }

	void Position::setX(int x) { x_ = x; }

	void Position::setY(int y) { y_ = y; }

	bool Position::isValid() const { return (x_ >= MIN) && (x_ <= MAX) && (y_ >= MIN) && (y_ <= MAX); }

	bool Position::operator==(const Position& other) const { return (x_ == other.x_) && (y_ == other.y_); }

	Position& Position::operator=(const Position& other) {
		if (this != &other) {
			x_ = other.x_;
			y_ = other.y_;
		}
		return *this;
	}


	size_t PositionHash::operator()(const Position& position) const {
		return std::hash<int>()(position.getX()) ^ (std::hash<int>()(position.getY()) << 1);
	}
}



