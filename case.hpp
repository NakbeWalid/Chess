#pragma once
#include <QPushButton>
#include "piece.hpp"
#include <memory>
#include  <QPalette>
#include <LogicalCase.hpp>



namespace chess {
    class Case : public QPushButton {
        Q_OBJECT

    public:
        Case(const Color& color, const Position& position, std::unique_ptr<Piece> piece, QWidget* parent = nullptr);
        Case(const Color& color, const Position& position, QWidget* parent = nullptr);
        Case() = default;
        void setPiece(std::unique_ptr<Piece> newPiece, bool update = false);
        const std::unique_ptr<Piece>& getPieceInfo()const;
        void updateVisual();

        std::unique_ptr<Piece> getPiece();
        const Position& getPosition() const;
        void updateAppearance();
        void setSelect(bool select);
        void turnRed();
       std::unique_ptr<LogicalCase> logicalCase;

    signals:

        void caseClicked(const Position& position);

    private slots:

        void onClicked();

    private:

 
        QString style_;
    };
}