#include "wordlewindow.h"

#include <QKeyEvent>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QFont>
#include <QMessageBox>

WordleWindow::WordleWindow(WordleGame& gameRef, QWidget* parent)
    : QWidget(parent), game(gameRef), currentGuess("")
{
    setWindowTitle("Wordle");
    setFixedSize(430, 590);
    setFocusPolicy(Qt::StrongFocus);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(14);

    QLabel* title = new QLabel("WORDLE", this);
    QFont titleFont("Arial", 24, QFont::Bold);
    title->setFont(titleFont);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("color: #202124;");
    mainLayout->addWidget(title);

    QLabel* instruction = new QLabel("Guess the five-letter word", this);
    instruction->setAlignment(Qt::AlignCenter);
    instruction->setStyleSheet("color: #666666; font-size: 13px;");
    mainLayout->addWidget(instruction);

    //Create the six rows of five letter tiles.
    QGridLayout* board = new QGridLayout();
    board->setSpacing(6);
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 5; col++) {
            QLabel* tile = new QLabel("", this);
            tile->setFixedSize(58, 58);
            tile->setAlignment(Qt::AlignCenter);
            QFont tileFont("Arial", 22, QFont::Bold);
            tile->setFont(tileFont);
            setTileStyle(tile, "#FFFFFF", "#202124");
            tiles[row][col] = tile;
            board->addWidget(tile, row, col);
        }
    }
    mainLayout->addLayout(board);

    attemptLabel = new QLabel("Attempts: 0 / 6", this);
    attemptLabel->setAlignment(Qt::AlignCenter);
    attemptLabel->setStyleSheet("font-size: 13px; color: #555555;");
    mainLayout->addWidget(attemptLabel);

    statusLabel = new QLabel("Type a word and press Enter.", this);
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setWordWrap(true);
    statusLabel->setMinimumHeight(42);
    statusLabel->setStyleSheet("font-size: 13px; color: #333333;");
    mainLayout->addWidget(statusLabel);

    QPushButton* resetButton = new QPushButton("New Game", this);
    resetButton->setFixedHeight(38);
    resetButton->setStyleSheet(
        "QPushButton { background: #333333; color: white; border: none;"
        "border-radius: 5px; font-weight: bold; padding: 6px 18px; }"
        "QPushButton:hover { background: #555555; }");
    mainLayout->addWidget(resetButton, 0, Qt::AlignHCenter);

    connect(resetButton, &QPushButton::clicked, this, [this]() {
        resetGame();
    });

    setStyleSheet("QWidget { background-color: #FAFAFA; }");
    refreshBoard();
}

void WordleWindow::setTileStyle(QLabel* tile, const QString& background,
                                const QString& foreground)
{
    tile->setStyleSheet(
        QString("QLabel { background-color: %1; color: %2;"
                "border: 2px solid #D3D6DA; border-radius: 3px; }")
            .arg(background, foreground));
}

void WordleWindow::updateCurrentRow()
{
    int row = game.getAttempts();
    if (row >= 6) return;

    for (int col = 0; col < 5; col++) {
        QString letter = col < currentGuess.length()
            ? QString(currentGuess[col]) : "";
        tiles[row][col]->setText(letter);
        setTileStyle(tiles[row][col],
                     letter.isEmpty() ? "#FFFFFF" : "#FFFFFF",
                     "#202124");
        if (!letter.isEmpty())
            tiles[row][col]->setStyleSheet(
                "QLabel { background: #FFFFFF; color: #202124;"
                "border: 2px solid #878A8C; border-radius: 3px; }");
    }
}

void WordleWindow::refreshBoard()
{
    //Clear the board before displaying the accepted guesses again.
    const DynamicArray<GuessResult>& history = game.getGuessHistory();

    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 5; col++) {
            tiles[row][col]->setText("");
            setTileStyle(tiles[row][col], "#FFFFFF", "#202124");
        }
    }

    for (int row = 0; row < history.size() && row < 6; row++) {
        const GuessResult& result = history[row];
        for (int col = 0; col < 5; col++) {
            tiles[row][col]->setText(QString(QChar(result.guess[col])));
            if (result.feedback[col] == 'G')
                setTileStyle(tiles[row][col], "#6AAA64", "#FFFFFF");
            else if (result.feedback[col] == 'Y')
                setTileStyle(tiles[row][col], "#C9B458", "#FFFFFF");
            else
                setTileStyle(tiles[row][col], "#787C7E", "#FFFFFF");
        }
    }

    attemptLabel->setText(QString("Attempts: %1 / 6").arg(game.getAttempts()));
    updateCurrentRow();
}

void WordleWindow::submitCurrentGuess()
{
    //Send the current word to the game logic for validation and feedback.
    if (currentGuess.length() != 5) {
        statusLabel->setText("Please enter five letters before pressing Enter.");
        return;
    }

    try {
        GuessResult result = game.submitGuess(Word(currentGuess.toStdString()));
        statusLabel->setText(QString::fromStdString(result.message));

        if (result.accepted) {
            currentGuess.clear();
            refreshBoard();
        }

        if (result.gameOver) {
            setFocus();
        }
    } catch (const WordleException& error) {
        statusLabel->setText(QString::fromLocal8Bit(error.what()));
    }
}

void WordleWindow::resetGame()
{
    try {
        game.resetGame();
        currentGuess.clear();
        statusLabel->setText("New game started. Type your first guess.");
        refreshBoard();
        setFocus();
    } catch (const WordleException& error) {
        QMessageBox::critical(this, "Game Error",
                              QString::fromLocal8Bit(error.what()));
    }
}

void WordleWindow::keyPressEvent(QKeyEvent* event)
{
    //Handle letter keys, Backspace, and Enter for the current guess.
    if (game.isFinished()) {
        QWidget::keyPressEvent(event);
        return;
    }

    if (event->key() == Qt::Key_Backspace) {
        if (!currentGuess.isEmpty()) {
            currentGuess.chop(1);
            updateCurrentRow();
        }
        return;
    }

    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        submitCurrentGuess();
        return;
    }

    QString text = event->text().toUpper();
    if (text.length() == 1 && text[0] >= 'A' && text[0] <= 'Z'
        && currentGuess.length() < 5) {
        currentGuess.append(text);
        updateCurrentRow();
        return;
    }

    QWidget::keyPressEvent(event);
}
