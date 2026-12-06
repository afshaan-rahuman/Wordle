#ifndef WORDLEWINDOW_H
#define WORDLEWINDOW_H

#include <QWidget>
#include <QLabel>

class QKeyEvent;
#include "wordle.h"

//Displays the Wordle board and handles keyboard input.
class WordleWindow : public QWidget {
public:
    explicit WordleWindow(WordleGame& game, QWidget* parent = NULL);

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    WordleGame& game;
    QLabel* tiles[6][5];
    QLabel* statusLabel;
    QLabel* attemptLabel;
    QString currentGuess;

    void updateCurrentRow();
    void refreshBoard();
    void submitCurrentGuess();
    void resetGame();
    void setTileStyle(QLabel* tile, const QString& background, const QString& foreground);
};

#endif
