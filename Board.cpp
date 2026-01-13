#include "board.hpp"
#include "tower.hpp"
#include "knight.hpp"
#include "kingException.hpp"
#include "QLabel"
#include <QRadioButton>
#include <QMessageBox>
#include "LogicalBoard.hpp"

namespace ui {
    namespace {
        constexpr int BoardSize = 8;
        constexpr int SquareSize = 120;
        constexpr int SpacingBetweenBoards = 55;
        constexpr int LeftMargin = 15;
        constexpr int TopMargin = 15;
        constexpr int RightMargin = 50;
        constexpr int BottomMargin = 15;
        constexpr int ButtonWidth = 200;
        constexpr int ButtonHeight = 30;
        const QString WindowTitle = " Chess Game";
    }

    Board::Board(QWidget* parent) : QMainWindow(parent) {
        centralWidget_ = new QWidget();
        mainWindow_ = new QHBoxLayout(this);
        mainWindow_->setSpacing(SpacingBetweenBoards);
        mainWindow_->setContentsMargins(QMargins(LeftMargin, TopMargin, RightMargin, BottomMargin));
        setCentralWidget(centralWidget_);
        centralWidget_->setLayout(mainWindow_);
        logicalBoard = std::make_unique<chess::LogicalBoard>();
        initializeBoard();
        initializeMenu();
    }

    void Board::initializeBoard() {
        using namespace chess;
        logicalBoard->initializeBoard();

        setWindowTitle(WindowTitle);
        chessBoard_ = new QVBoxLayout();
        chessBoard_->setSpacing(0);
        mainWindow_->addLayout(chessBoard_);

        for (int i = 0; i < BoardSize; i++) {
            QHBoxLayout* hBoxLayout = new QHBoxLayout();
            hBoxLayout->setSpacing(0);

            for (int j = 0; j < BoardSize; j++) {
                Color couleur = ((j + i) % 2 == 0) ? Color::Black : Color::White;
                logicalBoard->plateau_[i][j] = std::make_unique<Case>(couleur, Position(i, j));
                logicalBoard->plateau_[i][j]->setMinimumSize(SquareSize, SquareSize);
                connect(logicalBoard->plateau_[i][j].get(), &Case::caseClicked, this, &Board::handleButtonClick);
                hBoxLayout->addWidget(logicalBoard->plateau_[i][j].get());
            }
            chessBoard_->addLayout(hBoxLayout);
        }
    }

    void Board::initializeMenu() {
        QVBoxLayout* menuBox = new QVBoxLayout();
        menuBox->setAlignment(Qt::AlignTop);

        QPushButton* startButton = new QPushButton("Start Game");
        QPushButton* endButton = new QPushButton("End Game");

        connect(startButton, &QPushButton::clicked, this, &Board::handleStartButton);
        connect(endButton, &QPushButton::clicked, [this]() {
            if (logicalBoard->gameInProgress_) {
                if ((logicalBoard->lastSelected_ != nullptr)) {
                    selectPostions(false);
                    getCase(*logicalBoard->lastSelected_).setSelect(false);
                }
                else if (logicalBoard->turnedRed_) {
                    getCase(logicalBoard->redPosition_).setSelect(false);
                }
                logicalBoard->ready_ = false;
                logicalBoard->checkMate_ = true;
                QMessageBox::information(nullptr, "Information", "Game ended!");
            }
            });

        startButton->setMinimumSize(ButtonWidth, ButtonHeight);
        endButton->setMinimumSize(ButtonWidth, ButtonHeight);

        mainWindow_->addLayout(menuBox);
        menuBox->addWidget(startButton);

        QVBoxLayout* labelBox = new QVBoxLayout();
        QLabel* label = new QLabel("Select starting board");
        labelBox->setAlignment(Qt::AlignCenter);
        labelBox->addWidget(label);
        menuBox->addLayout(labelBox);

        QVBoxLayout* optionsLayout = new QVBoxLayout();
        QStringList options = { "Board 1", "Board 2", "Board 3", "Board 4" };

        for (const QString& option : options) {
            QRadioButton* radioButton = new QRadioButton(option);
            optionsLayout->addWidget(radioButton);
            connect(radioButton, &QRadioButton::toggled, [option, this]() {
                if (logicalBoard->checkMate_) {
                    int choice = 0;
                    if (option == "Board 2") choice = 1;
                    else if (option == "Board 3") choice = 2;
                    else if (option == "Board 4") choice = 3;
                    setBoard(choice);
                }
                });
        }

        labelBox->addLayout(optionsLayout);
        menuBox->addWidget(endButton);
    }

    void Board::updateBoardDisplay() {
        using namespace chess;
        for (int i = 0; i < BoardSize; i++) {
            for (int j = 0; j < BoardSize; j++) {
                Case* caseUI = logicalBoard->plateau_[i][j].get();
                caseUI->updateVisual();
            }
        }
    }

    std::unordered_set<chess::Position, chess::PositionHash> Board::getAllMovements(const chess::Color& color) {
        return logicalBoard->getAllMovements(color);
    }

    chess::Case& Board::getCase(const chess::Position& position) {
        return *logicalBoard->plateau_[position.getX()][position.getY()];
    }

    void Board::setCase(const chess::Position& position, std::unique_ptr<chess::Piece> piece) {
        getCase(position).setPiece(std::move(piece));
    }

    bool Board::isEmptyCase(const chess::Position& position) {
        return getCase(position).getPieceInfo() == nullptr;
    }

    chess::Color Board::getInverseColor(const chess::Color& color) {
        return (color == chess::Color::White) ? chess::Color::Black : chess::Color::White;
    }

    chess::Position Board::kingPosition(const chess::Color& color) {
        return logicalBoard->kingPosition(color);
    }

    bool Board::isCheck(const chess::Color& color) {
        std::unordered_set<chess::Position, chess::PositionHash> positions = getAllMovements(getInverseColor(color));
        return positions.find(kingPosition(color)) != positions.end();
    }

    bool Board::isCheckMate() {
        return logicalBoard->isCheckMate();
    }

    std::unordered_set<chess::Position, chess::PositionHash> Board::getFilteredMovement() {
        return logicalBoard->getFilteredMovement();
    }

    void Board::moveTo(const chess::Position& start, const chess::Position& destination, bool display) {
        logicalBoard->moveTo(start, destination, display);
    }

    void Board::moveToValid(const chess::Position& start, const chess::Position& destination) {
        logicalBoard->moveToValid(start, destination);
    }

    bool Board::isValidClick(const chess::Position& position) {
        return logicalBoard->isValidClick(position);
    }

    void Board::handleButtonClick(const chess::Position& position) {
        if (logicalBoard->isValidClick(position)) {
            logicalBoard->selectPostions(false);
            logicalBoard->moveToValid(*logicalBoard->lastSelected_, position);
            logicalBoard->lastSelected_ = nullptr;
            updateBoardDisplay();
            deselectAllCases();
            emit pieceMoved();

            if (logicalBoard->isCheckMate()) {
                logicalBoard->endGame();
            }
        }
    }

    void Board::handleStartButton() {
        if (logicalBoard->ready_) {
            logicalBoard->checkMate_ = false;
            logicalBoard->ready_ = false;
            QMessageBox::information(nullptr, "Information", "The game has started!");
        }
    }

    bool Board::isColor(chess::Color color, const chess::Position& position) {
        return logicalBoard->isColor(color, position);
    }

    void Board::selectPostions(bool select) {
        logicalBoard->selectPostions(select);
    }

    void Board::emptyBoard() {
        logicalBoard->emptyBoard();
    }

    void Board::setBoard(int modifier) {
        initializeBoard();
        logicalBoard->setBoard(modifier);
    }

    void Board::deselectAllCases() {
        for (int i = 0; i < BoardSize; ++i) {
            for (int j = 0; j < BoardSize; ++j) {
                logicalBoard->plateau_[i][j]->setSelect(false);
            }
        }
    }

    void Board::endGame() {
        logicalBoard->ready_ = false;
        QString winner = (logicalBoard->player_ == chess::Color::White) ? "Black" : "White";
        QMessageBox::information(nullptr, "Information", (winner + " won!"));
    }
}
