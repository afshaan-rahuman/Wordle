#include <QApplication>
#include <QMessageBox>
#include <QCoreApplication>
#include <QDir>

#include "wordle.h"
#include "wordlewindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    try {
        WordleGame game;

        //Load the dictionary before opening the game window.

        // The dictionary is copied beside the executable by CMake.
        QString dictionaryPath =
            QDir(QCoreApplication::applicationDirPath()).filePath("words.txt");
        game.initialize(dictionaryPath.toStdString());

        WordleWindow window(game);
        window.show();

        return app.exec();
    } catch (const WordleException& error) {
        QMessageBox::critical(NULL, "Wordle Error",
                              QString::fromLocal8Bit(error.what()));
        return 1;
    }
}
