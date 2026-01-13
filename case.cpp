#include "case.hpp"
#include <QSize>
#include <LogicalBoard.hpp>
#include <memory>

constexpr int ButtonWidth = 100;

namespace chess {

	Case::Case(const Color& color, const Position& position, std::unique_ptr<Piece> piece, QWidget* parent) :
		QPushButton() {
		logicalCase = std::make_unique<LogicalCase>(color, position, std::move(piece));
		connect(this, &QPushButton::clicked, this, &Case::onClicked);
		if (color == Color::White) {
			style_ = ("QPushButton {"
				"    background-color: darkgreen;"
				"    border: none;"
				"    color: white;"
				"}");
		}
		else {
			style_ = ("QPushButton {"
				"    background-color: white;"
				"    border: none;"
				"    color: white;"
				"}");
		}
		QPushButton::setStyleSheet(style_);
		updateAppearance();
	}
	Case::Case(const Color& color, const Position& position, QWidget* parent) :
		Case(color, position, nullptr, parent) {
	}

	void Case::setPiece(std::unique_ptr<Piece> newPiece, bool update) {
		logicalCase->piece_ = std::move(newPiece);
		if (update) { updateAppearance(); }
	}
	void Case::updateVisual() {
		if (logicalCase->piece_ != nullptr) {
			setIcon(QIcon(logicalCase->piece_->getImage())); // Ou autre logique d’affichage
			setIconSize(QSize(ButtonWidth, ButtonWidth));
		}
		else {
			setIcon(QIcon());  // Aucune pièce
		}
	}
	const std::unique_ptr<Piece>& Case::getPieceInfo()const { return logicalCase->getPieceInfo(); }

	std::unique_ptr<Piece> Case::getPiece() { return logicalCase->getPiece(); }

	const Position& Case::getPosition() const { return logicalCase->getPosition(); }

	void Case::onClicked() { emit caseClicked(logicalCase->position_); }

	void Case::updateAppearance() {
		if (logicalCase->piece_ == nullptr) {
			QPushButton::setIcon(QIcon());
		}
		else {
			QPushButton::setIcon(QIcon(logicalCase->piece_->getImage()));
			QPushButton::setIconSize(QSize(ButtonWidth, ButtonWidth));
		}
	}

	void Case::setSelect(bool select) {
		if (select) {
			QPushButton::setStyleSheet("QPushButton {"
				"    background-color: cyan;"
				"    border: none;"
				"    color: white;"
				"}");
		}
		else {
			QPushButton::setStyleSheet(style_);
		}


	}

	void Case::turnRed() {
		QPushButton::setStyleSheet("QPushButton {"
			"    background-color: red;"
			"    border: none;"
			"    color: white;"
			"}");
	}
}