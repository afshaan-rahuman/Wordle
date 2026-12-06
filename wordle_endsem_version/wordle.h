#ifndef WORDLE_H
#define WORDLE_H

#include <iostream>
#include <string>
#include "dynamicarray.h"
using namespace std;

//Base class for exceptions raised by the game.
class WordleException {
protected:
    string message;
public:
    WordleException(const string& message);
    virtual const char* what() const;
    virtual ~WordleException();
};

//Reports errors related to loading and using the dictionary.
class DictionaryException : public WordleException {
private:
    string formattedMessage;
public:
    DictionaryException(const string& message);
    const char* what() const override;
};

//Reports errors caused by an invalid game state.
class GameStateException : public WordleException {
private:
    string formattedMessage;
public:
    GameStateException(const string& message);
    const char* what() const override;
};

//Represents a single five-letter word used by the game.
class Word {
private:
    string value;
public:
    Word();
    Word(string value);
    string getValue() const;
    bool isWellFormed() const;
    bool operator==(const Word& other) const;
};

//Stores dictionary words and checks whether a guess is valid.
class WordDictionary {
private:
    DynamicArray<string> wordList;
public:
    WordDictionary();
    void loadFromFile(const string& filename);
    bool isValidWord(const Word& word) const;
    Word getRandomWord() const;
};

//Stores the guess and its feedback for one turn.
class GuessResult {
public:
    string guess;
    string feedback;
    bool accepted;
    bool won;
    bool gameOver;
    string message;
    int attemptsUsed;

    GuessResult();
    friend ostream& operator<<(ostream& out, const GuessResult& result);
};

//Controls the game flow, attempts, and win/loss conditions.
class WordleGame {
private:
    WordDictionary dictionary;
    Word secret;
    int attempts;
    bool finished;
    bool initialized;
    bool won;
    DynamicArray<GuessResult> guessHistory;

    GuessResult evaluate(const Word& guess) const;
public:
    WordleGame();

    void initialize(const string& filename);
    GuessResult submitGuess(const Word& guess);
    void resetGame();

    int getAttempts() const;
    bool isFinished() const;
    bool hasWon() const;
    string getSecretWord() const;
    const DynamicArray<GuessResult>& getGuessHistory() const;
};

#endif
