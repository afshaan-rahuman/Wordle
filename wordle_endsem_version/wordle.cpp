#include "wordle.h"
#include <fstream>
#include <cstdlib>
#include <ctime>

//Base exception stores the message shared by its derived classes.
WordleException::WordleException(const string& text) : message(text) {}
const char* WordleException::what() const { return message.c_str(); }
WordleException::~WordleException() {}

DictionaryException::DictionaryException(const string& text)
    : WordleException(text), formattedMessage("Dictionary error: " + text) {}
const char* DictionaryException::what() const { return formattedMessage.c_str(); }

GameStateException::GameStateException(const string& text)
    : WordleException(text), formattedMessage("Game state error: " + text) {}
const char* GameStateException::what() const { return formattedMessage.c_str(); }

Word::Word() { value = ""; }

Word::Word(string input) {
    value = input;

    //Convert lowercase ASCII letters to uppercase.
    for (int i = 0; i < value.length(); i++) {
        if (value[i] >= 'a' && value[i] <= 'z')
            value[i] = value[i] - 'a' + 'A';
    }
}

string Word::getValue() const { return value; }

bool Word::isWellFormed() const {
    //Check that the word contains exactly five alphabetic characters.
    if (value.length() != 5) return false;
    for (int i = 0; i < 5; i++) {
        if (!((value[i] >= 'A' && value[i] <= 'Z') ||
              (value[i] >= 'a' && value[i] <= 'z'))) return false;
    }
    return true;
}

bool Word::operator==(const Word& other) const {
    return value == other.value;
}

WordDictionary::WordDictionary() {}

void WordDictionary::loadFromFile(const string& filename) {
    //Read the dictionary directly from the given file.
    ifstream file(filename.c_str());
    if (!file.is_open())
        throw DictionaryException("Could not open dictionary file: " + filename);

    wordList.clear();
    string text;

    //The >> operator reads one word at a time, separated by whitespace.
    while (file >> text) {
        Word word(text);
        if (!word.isWellFormed()) continue;

        string normalized = word.getValue();
        bool alreadyStored = false;

        //Avoid storing the same valid word more than once.
        for (int i = 0; i < wordList.size(); i++) {
            if (wordList[i] == normalized) {
                alreadyStored = true;
                break;
            }
        }
        if (!alreadyStored) wordList.push_back(normalized);
    }
    file.close();

    if (wordList.size() == 0)
        throw DictionaryException("The dictionary contains no valid five-letter words.");
}

bool WordDictionary::isValidWord(const Word& word) const {
    if (!word.isWellFormed()) return false;

    //Search the loaded dictionary using a simple linear search.
    for (int i = 0; i < wordList.size(); i++) {
        if (wordList[i] == word.getValue()) return true;
    }
    return false;
}

Word WordDictionary::getRandomWord() const {
    if (wordList.size() == 0)
        throw DictionaryException("Cannot select a word from an empty dictionary.");

    //rand() selects a random entry from the loaded dictionary.
    int index = rand() % wordList.size();
    return Word(wordList[index]);
}

GuessResult::GuessResult() {
    guess = "";
    feedback = "";
    accepted = false;
    won = false;
    gameOver = false;
    message = "";
    attemptsUsed = 0;
}

ostream& operator<<(ostream& out, const GuessResult& result) {
    out << result.guess << "\n";

    //Show feedback for each guessed letter.
    for (int i = 0; i < result.feedback.length(); i++) {
        if (result.feedback[i] == 'G') out << "[G]";
        else if (result.feedback[i] == 'Y') out << "[Y]";
        else out << "[-]";
    }
    return out;
}

WordleGame::WordleGame() {
    attempts = 0;
    finished = false;
    initialized = false;
    won = false;
}

void WordleGame::initialize(const string& filename) {
    dictionary.loadFromFile(filename);

    //Seed the random-number generator before choosing the secret word.
    srand(static_cast<unsigned int>(time(NULL)));
    secret = dictionary.getRandomWord();
    attempts = 0;
    finished = false;
    initialized = true;
    won = false;
    guessHistory.clear();
}

GuessResult WordleGame::evaluate(const Word& guess) const {
    string target = secret.getValue();
    string input = guess.getValue();

    GuessResult result;
    result.guess = input;
    result.feedback = string(5, '-');
    result.won = (guess == secret);

    //Track secret-word positions that have already been matched.
    bool used[5] = {false, false, false, false, false};

    //Pass 1: mark letters in the correct position.
    for (int i = 0; i < 5; i++) {
        if (input[i] == target[i]) {
            result.feedback[i] = 'G';
            used[i] = true;
        }
    }

    //Pass 2: mark remaining letters that occur in a different position.
    for (int i = 0; i < 5; i++) {
        if (result.feedback[i] == 'G') continue;
        for (int j = 0; j < 5; j++) {
            if (!used[j] && input[i] == target[j]) {
                result.feedback[i] = 'Y';
                used[j] = true;
                break;
            }
        }
    }
    return result;
}

GuessResult WordleGame::submitGuess(const Word& guess) {
    if (!initialized) throw GameStateException("The game has not been initialized.");
    if (finished) throw GameStateException("This game has already ended.");

    GuessResult result;
    result.guess = guess.getValue();

    //Invalid guesses do not consume one of the six attempts.
    if (!guess.isWellFormed()) {
        result.message = "Enter exactly five alphabetic letters.";
        result.attemptsUsed = attempts;
        return result;
    }
    if (!dictionary.isValidWord(guess)) {
        result.message = "That word is not in the dictionary. Try again.";
        result.attemptsUsed = attempts;
        return result;
    }

    attempts++;
    result = evaluate(guess);
    result.accepted = true;
    result.attemptsUsed = attempts;
    guessHistory.push_back(result);
    won = result.won;

    //End the game when the word is guessed or all attempts are used.
    if (won) {
        finished = true;
        result.message = "Congratulations! You guessed the word.";
    } else if (attempts == 6) {
        finished = true;
        result.message = "Game over! The word was " + secret.getValue() + ".";
    }
    result.gameOver = finished;
    return result;
}

void WordleGame::resetGame() {
    if (!initialized)
        throw GameStateException("Initialize the game before resetting it.");

    //Choose a new secret word and clear the previous game state.
    secret = dictionary.getRandomWord();
    attempts = 0;
    finished = false;
    won = false;
    guessHistory.clear();
}

int WordleGame::getAttempts() const { return attempts; }
bool WordleGame::isFinished() const { return finished; }
bool WordleGame::hasWon() const { return won; }
string WordleGame::getSecretWord() const { return secret.getValue(); }
const DynamicArray<GuessResult>& WordleGame::getGuessHistory() const {
    return guessHistory;
}
