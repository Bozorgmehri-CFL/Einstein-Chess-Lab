
#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QMainWindow>
#include "EinsteinGame.h"

class BoardWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    Game game;
    BoardWidget* boardWidget;

    QComboBox* redNumberBoxes[6]{};
    QComboBox* blueNumberBoxes[6]{};

    QPushButton* redSubmitButton;
    QPushButton* blueSubmitButton;

    void submitAssignment(Piece::Color color);

    bool redAssignmentSubmitted = false;
    bool blueAssignmentSubmitted = false;

    QPushButton* rollDiceButton;
    QLabel* diceResultLabel;
    QLabel* turnLabel;

    QLabel* eligiblePiecesLabel;

    void showGameOverMessage();

    QPushButton* restartButton;
    void restartGame();
};

class QComboBox;
class QPushButton;

#endif