
#ifndef BOARDWIDGET_H
#define BOARDWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QRectF>
#include "EinsteinGame.h"

class BoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BoardWidget(Game* game, QWidget *parent = nullptr);

    void clearSelection();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private: 
    Game* game;

    QRect getBoardRect() const;
    void drawPiece(QPainter& painter, const QRectF& square, const Piece* piece, bool isSelected) const;

    bool isEligiblePiece(int row, int col) const;
    bool isLegalDestination(int row, int col) const;

    bool isSelected = false;
    int selectedRow = -1;
    int selectedCol = -1;

signals:
    void moveMade();
};

#endif