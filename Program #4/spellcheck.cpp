#include "hash.h"

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

const std::size_t MAX_WORD_LENGTH = 20;

bool isWordChar(char c);
void loadDictionary(hashTable &dict, const std::string &filename);
void checkWord(hashTable &dict, const std::string &word, bool hasDigit,
               int lineNum, std::ofstream &output);
void spellCheck(hashTable &dict, const std::string &inFile,
                const std::string &outFile);

bool isWordChar(char c) {
  // Casts to unsigned char to avoid undefined behavior for negative char values.
  return std::isalnum((unsigned char)c) || c == '-' || c == '\'';
}

// Inserts every dictionary word, lowercased, into the hash table.
void loadDictionary(hashTable &dict, const std::string &filename) {
  std::ifstream input(filename);
  if (!input) {
    std::cerr << "Error: could not open " << filename << "\n";
    std::exit(1);
  }

  std::string word;
  while (std::getline(input, word)) {
    for (char &c : word) {
      c = std::tolower((unsigned char)c);
    }
    dict.insert(word);
  }
}

// Reports a long or unknown word; words with digits are ignored.
void checkWord(hashTable &dict, const std::string &word, bool hasDigit,
               int lineNum, std::ofstream &output) {
  if (word.empty() || hasDigit) {
    return;
  }
  if (word.length() > MAX_WORD_LENGTH) {
    output << "Long word at line " << lineNum << ", starts: "
           << word.substr(0, MAX_WORD_LENGTH) << "\n";
  } else if (!dict.contains(word)) {
    output << "Unknown word at line " << lineNum << ": " << word << "\n";
  }
}

void spellCheck(hashTable &dict, const std::string &inFile,
                const std::string &outFile) {
  // Open the input and output files, exiting with an error message if either fails to open.
  std::ifstream input(inFile);
  if (!input) {
    std::cerr << "Error: could not open " << inFile << "\n";
    std::exit(1);
  }
  std::ofstream output(outFile);
  if (!output) {
    std::cerr << "Error: could not open " << outFile << "\n";
    std::exit(1);
  }

  // Read the input file line by line, checking each word and reporting any long or unknown words to the output file.
  std::string line;
  int lineNum = 0;
  while (std::getline(input, line)) {
    lineNum++;
    std::string word;
    bool hasDigit = false;

    for (char c : line) {
      if (isWordChar(c)) {
        word += std::tolower((unsigned char)c);
        if (std::isdigit((unsigned char)c)) {
          hasDigit = true;
        }
      } else {
        checkWord(dict, word, hasDigit, lineNum, output);
        word.clear();
        hasDigit = false;
      }
    }
    checkWord(dict, word, hasDigit, lineNum, output);
  }
}

int main() {
  hashTable dict(50000);
  std::string dictFile, inFile, outFile;

  std::cout << "Enter name of dictionary: ";
  std::cin >> dictFile;

  std::clock_t t1 = std::clock();
  loadDictionary(dict, dictFile);
  std::clock_t t2 = std::clock();
  std::cout << "Total time (in seconds) to load dictionary: "
            << ((double)(t2 - t1)) / CLOCKS_PER_SEC << "\n";

  std::cout << "Enter name of document file: ";
  std::cin >> inFile;
  std::cout << "Enter name of output file: ";
  std::cin >> outFile;

  t1 = std::clock();
  spellCheck(dict, inFile, outFile);
  t2 = std::clock();
  std::cout << "Total time (in seconds) to check document: "
            << ((double)(t2 - t1)) / CLOCKS_PER_SEC << "\n";

  return 0;
}
