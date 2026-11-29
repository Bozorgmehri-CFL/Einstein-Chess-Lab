#include <QApplication>
#include <QFile>
#include "MainWindow.h"
#include "BoardWidget.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), game(), boardWidget(nullptr) {

    QFile qss(":/style.qss");

    if (qss.open(QFile::ReadOnly | QFile::Text)) {
        qApp->setStyleSheet(QString::fromUtf8(qss.readAll()));
        qss.close();
    }
    else {
        qWarning() << "Could not load stylesheet:" << qss.errorString();
    }

    QWidget* centralWidget = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

    boardWidget = new BoardWidget(&game, centralWidget);
    mainLayout->addWidget(boardWidget, 1);

    QWidget* controlPanel = new QWidget(centralWidget);
    QVBoxLayout* controlLayout = new QVBoxLayout(controlPanel);

    QGroupBox* redGroup = new QGroupBox("Red Player");
    QGridLayout* redLayout = new QGridLayout(redGroup);

    for (int i = 0; i < 6; i++) {
        redLayout->addWidget(new QLabel(
            QString("Piece initially at (%1, %2)").arg(game.getBoard().getPiece(i)->getRow()).arg(game.getBoard().getPiece(i)->getCol())), i, 0);

        redNumberBoxes[i] = new QComboBox();
        for (int number = 1; number <= 6; number++) {
            redNumberBoxes[i]->addItem(QString::number(number));
        }

        redLayout->addWidget(redNumberBoxes[i], i, 1);
    }

    redSubmitButton = new QPushButton("Submit Red Assignment");
    redLayout->addWidget(redSubmitButton, 6, 0, 1, 2);

    controlLayout->addWidget(redGroup);

    QGroupBox* blueGroup = new QGroupBox("Blue Player");
    QGridLayout* blueLayout = new QGridLayout(blueGroup);

    for (int i = 0; i < 6; i++) {
        blueLayout->addWidget(new QLabel(
            QString("Piece initially at (%1, %2)").arg(game.getBoard().getPiece(i + 6)->getRow()).arg(game.getBoard().getPiece(i + 6)->getCol())), i, 0);

        blueNumberBoxes[i] = new QComboBox();
        for (int number = 1; number <= 6; number++) {
            blueNumberBoxes[i]->addItem(QString::number(number));
        }

        blueLayout->addWidget(blueNumberBoxes[i], i, 1);
    }

    blueSubmitButton = new QPushButton("Submit Blue Assignment");
    blueLayout->addWidget(blueSubmitButton, 6, 0, 1, 2);

    controlLayout->addWidget(blueGroup);

    turnLabel = new QLabel("Waiting for assignments...");
    controlLayout->addWidget(turnLabel);

    diceResultLabel = new QLabel("Dice: Not rolled");
    controlLayout->addWidget(diceResultLabel);

    eligiblePiecesLabel = new QLabel("Eligible pieces: None");
    controlLayout->addWidget(eligiblePiecesLabel);

    rollDiceButton = new QPushButton("Roll Dice");
    rollDiceButton->setEnabled(false);
    controlLayout->addWidget(rollDiceButton);

    restartButton = new QPushButton("Restart Game");
    controlLayout->addWidget(restartButton);

    controlLayout->addStretch();
    mainLayout->addWidget(controlPanel);

    connect(redSubmitButton, &QPushButton::clicked, this, [this]() {
        submitAssignment(Piece::Color::Red);
    });

    connect(blueSubmitButton, &QPushButton::clicked, this, [this]() {
        submitAssignment(Piece::Color::Blue);
    });

    connect(rollDiceButton, &QPushButton::clicked, this, [this]() {
        game.rollDice();

        diceResultLabel->setText(
            QString("Dice: %1").arg(game.getDiceResult())
        );

        int eligibleNumbers[2];
        int count = 0;

        game.getEligiblePieceNumbers(
            game.getCurrentPlayer(),
            game.getDiceResult(),
            eligibleNumbers,
            count
        );

        QString text = "Eligible pieces: ";

        for (int i = 0; i < count; i++) {
            if (i > 0) {
                text += ", ";
            }

            text += QString::number(eligibleNumbers[i]);
        }

        eligiblePiecesLabel->setText(text);

        rollDiceButton->setEnabled(false);

        boardWidget->update();
    });

    connect(boardWidget, &BoardWidget::moveMade, this, [this]() {

        boardWidget->update();

        if (game.isGameOver()) {
            showGameOverMessage();
            return;
        }

        rollDiceButton->setEnabled(true);

        if (game.getCurrentPlayer() == Piece::Color::Red) {
            turnLabel->setText("Red's turn");
        }
        else {
            turnLabel->setText("Blue's turn");
        }

        diceResultLabel->setText("Dice: Not rolled");
    });

    connect(restartButton, &QPushButton::clicked, this, [this]() {restartGame();});

    setCentralWidget(centralWidget);
    resize(600, 600);
}

void MainWindow::submitAssignment(Piece::Color color)
{
    QComboBox** boxes;
    QPushButton* submitButton;

    if (color == Piece::Color::Red) {
        boxes = redNumberBoxes;
        submitButton = redSubmitButton;
    }
    else {
        boxes = blueNumberBoxes;
        submitButton = blueSubmitButton;
    }

    int numbers[6];

    for (int i = 0; i < 6; i++) {
        numbers[i] = boxes[i]->currentText().toInt();
    }

    bool success = game.setPieceNumbers(color, numbers);

    boardWidget->update();

    if (color == Piece::Color::Red) {
        redAssignmentSubmitted = true;
    }
    else {
        blueAssignmentSubmitted = true;
    }

    for (int i = 0; i < 6; i++) {
        boxes[i]->setEnabled(false);
    }
    submitButton->setEnabled(false);

    if (success) {
        QMessageBox::information(
            this,
            "Assignment",
            "Assignment submitted successfully!"
        );
    }
    else {
        QMessageBox::warning(
            this,
            "Invalid Assignment",
            "This assignment is invalid."
        );
    }

    if (game.isGameOver()) {
        showGameOverMessage();
        return;
    }

    if (redAssignmentSubmitted && blueAssignmentSubmitted && !game.isGameOver()) {
        rollDiceButton->setEnabled(true);
        turnLabel->setText("Red's turn");
    }
}

void MainWindow::showGameOverMessage()
{
    rollDiceButton->setEnabled(false);

    QMessageBox* message = new QMessageBox(this);
    message->setWindowTitle("Game Over");

    if (game.getWinner() == Piece::Color::Red) {
        message->setText("Red wins!");
    }
    else if (game.getWinner() == Piece::Color::Blue) {
        message->setText("Blue wins!");
    }
    else {
        message->setText("It's a tie!");
    }

    message->setAttribute(Qt::WA_DeleteOnClose);
    message->open();
}

void MainWindow::restartGame()
{
    game.startGame();

    redAssignmentSubmitted = false;
    blueAssignmentSubmitted = false;

    for (int i = 0; i < 6; ++i) {
        redNumberBoxes[i]->setCurrentIndex(0);
        redNumberBoxes[i]->setEnabled(true);
    }
    redSubmitButton->setEnabled(true);

    for (int i = 0; i < 6; ++i) {
        blueNumberBoxes[i]->setCurrentIndex(0);
        blueNumberBoxes[i]->setEnabled(true);
    }
    blueSubmitButton->setEnabled(true);

    turnLabel->setText("Waiting for assignments...");
    diceResultLabel->setText("Dice: Not rolled");
    eligiblePiecesLabel->setText("Eligible pieces: None");

    rollDiceButton->setEnabled(false);

    boardWidget->clearSelection();
}