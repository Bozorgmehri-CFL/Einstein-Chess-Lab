
#include "BoardWidget.h"
#include "EinsteinGame.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QRectF>

BoardWidget::BoardWidget(Game* game, QWidget *parent) : QWidget(parent), game(game) {setMinimumSize(400, 400);}


void BoardWidget::clearSelection()
{
    selectedRow = -1;
    selectedCol = -1;
    update();
}

void BoardWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setPen(Qt::NoPen);

    const QRect boardRect = getBoardRect();

    const int squareSize = boardRect.width() / 5;
    const int xOffset = boardRect.x();
    const int yOffset = boardRect.y();

    const QColor lightSquare("#b58863");
    const QColor darkSquare("#8b5a2b");

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            const QRect square(xOffset + col * squareSize, yOffset + row * squareSize, squareSize, squareSize);

            painter.fillRect(square, (row + col) % 2 == 0 ? lightSquare : darkSquare);

            const Piece* piece = game->getBoard().getPieceAt(row, col);
            if (piece != nullptr) {
                drawPiece(painter, square, piece, false);
            }

            if (isLegalDestination(row, col))
            {
                if (game->getBoard().getPieceAt(selectedRow, selectedCol) != nullptr)
                {
                    drawPiece(painter, square, game->getBoard().getPieceAt(selectedRow, selectedCol), false);
                }
                
                painter.setBrush(Qt::NoBrush);
                painter.fillRect(square, QColor(0, 0, 0, 99));
                painter.setPen(Qt::NoPen);
            }

            if (isEligiblePiece(row, col))
            {
                painter.setBrush(Qt::NoBrush);
                if (piece->getColor() == Piece::Color::Red) painter.fillRect(square, QColor(177, 93, 152, 90));
                else if (piece->getColor() == Piece::Color::Blue) painter.fillRect(square, QColor(123, 171, 78, 90));
                painter.setPen(Qt::NoPen);
                if (piece != nullptr)
                {
                    drawPiece(painter, square, piece, false);
                }
            }

            if (piece != nullptr && row == selectedRow && col == selectedCol)
            {
                drawPiece(painter, square, piece, true);
            }
        }
    }

    const int labelMargin = 25;

    painter.save();
    painter.setPen(QColor("#b0b0b0"));

    QFont font;
    font.setPixelSize(14);
    font.setBold(true);
    painter.setFont(font);

    for (int col = 0; col < 5; ++col) {
        int x = xOffset + col * squareSize;

        painter.drawText(
            QRect(x, yOffset - labelMargin, squareSize, labelMargin),
            Qt::AlignCenter,
            QString::number(col)
        );

        painter.drawText(
            QRect(x, yOffset + boardRect.height(), squareSize, labelMargin),
            Qt::AlignCenter,
            QString::number(col)
        );
    }

    for (int row = 0; row < 5; ++row) {
        int y = yOffset + row * squareSize;

        painter.drawText(
            QRect(xOffset - labelMargin, y, labelMargin, squareSize),
            Qt::AlignCenter,
            QString::number(row)
        );

        painter.drawText(
            QRect(xOffset + boardRect.width(), y, labelMargin, squareSize),
            Qt::AlignCenter,
            QString::number(row)
        );
    }

    painter.restore();
}

void BoardWidget::mousePressEvent(QMouseEvent *event)
{
    const QRect boardRect = getBoardRect();

    const int squareSize = boardRect.width() / 5;
    const int xOffset = boardRect.x();
    const int yOffset = boardRect.y();

    if (event->position().x() < xOffset || event->position().x() >= xOffset + boardRect.width() || event->position().y() < yOffset || event->position().y() >= yOffset + boardRect.height()) {
        return;
    }

    int col = (event->position().x() - xOffset) / squareSize;
    int row = (event->position().y() - yOffset) / squareSize;

    const Piece* piece = game->getBoard().getPieceAt(row, col);

    if (selectedRow != -1 && selectedCol != -1) {
        if (game->isLegalMove(selectedRow, selectedCol, row, col)) {
            if (game->makeMove(selectedRow, selectedCol, row, col)) {
                selectedRow = -1;
                selectedCol = -1;
                emit moveMade();
            }
        }
        else if (piece != nullptr && piece->getColor() == game->getCurrentPlayer() && isEligiblePiece(row, col)) {
            selectedRow = row;
            selectedCol = col;
        }
        else {
            selectedRow = -1;
            selectedCol = -1;
        }
    }
    else if (piece != nullptr &&
            piece->getColor() == game->getCurrentPlayer()) {
        selectedRow = row;
        selectedCol = col;
    }

    update();

}

QRect BoardWidget::getBoardRect() const
{
    const int labelMargin = 25;

    const int availableWidth = width() - 2 * labelMargin;
    const int availableHeight = height() - 2 * labelMargin;

    const int boardSize = qMin(availableWidth, availableHeight);
    const int squareSize = boardSize / 5;
    const int gridSize = squareSize * 5;

    const int xOffset = (width() - gridSize) / 2;
    const int yOffset = (height() - gridSize) / 2;

    return QRect(xOffset, yOffset, gridSize, gridSize);
}

void BoardWidget::drawPiece(QPainter &painter, const QRectF &square, const Piece* piece, bool isSelected) const
{
    const qreal margin = square.width() * 0.18;

    QRectF pieceRect = square.adjusted(
        margin, margin, -margin, -margin
    );

    QColor pieceColor;
    QPen pen;

    if (piece->getColor() == Piece::Color::Red) {
        if (!isSelected) pieceColor = QColor("#962321");
        else pieceColor = QColor("#e20000");
    }
    else {
        if (!isSelected) pieceColor = QColor("#143e85");
        else pieceColor = QColor("#2979FF");
    }

    painter.save();


    painter.setBrush(pieceColor);

    const qreal penWidth = square.width() * 0.1;
    
    if (piece->getColor() == Piece::Color::Red) {
        if (!isSelected) pen = QPen(QColor("#520100"), penWidth);
        else pen = QPen(QColor("#ba0300"), penWidth);
    }
    else {
        if (!isSelected) pen = QPen(QColor("#001d4e"), penWidth);
        else pen = QPen(QColor("#006293"), penWidth);
    }
    painter.setPen(pen);

    painter.drawEllipse(pieceRect);

    if (piece->isNumberAssigned())
    {
        painter.setPen(QColor("#b0b0b0"));

        QFont font;
        font.setPixelSize(static_cast<int>(square.width() * 0.35));
        font.setBold(true);

        painter.setFont(font);
        painter.drawText(pieceRect, Qt::AlignCenter, QString::number(piece->getNumber()));
    }

    painter.restore();
}

bool BoardWidget::isEligiblePiece(int row, int col) const
{
    const Piece* piece = game->getBoard().getPieceAt(row, col);
    if (piece == nullptr) return false;

    if (piece->getColor() != game->getCurrentPlayer()) return false;

    if (!game->hasRolledDice()) return false;

    int eligibleNumbers[2];
    int count = 0;
    game->getEligiblePieceNumbers(game->getCurrentPlayer(), game->getDiceResult(), eligibleNumbers, count);

    for (int i = 0; i < count; ++i) {
        if (piece->getNumber() == eligibleNumbers[i]) {
            return true;
        }
    }

    return false;
}

bool BoardWidget::isLegalDestination(int row, int col) const
{
    if (selectedRow == -1 || selectedCol == -1) return false;

    return game->isLegalMove(selectedRow, selectedCol, row, col);
}
