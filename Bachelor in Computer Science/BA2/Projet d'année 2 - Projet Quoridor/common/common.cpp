// #include <sstream>
#include <iostream>
#include "common.hpp"

using namespace std;

vector<string> Parser::splitBySeparator(string line, string separator) {
    vector<string> vectorWords;
    size_t pos=0;
    string data;
    while ((pos = line.find(separator)) != std::string::npos) {
        data = line.substr(0, pos);
        vectorWords.push_back(data);
        line.erase(0, pos + separator.length());
    }
    vectorWords.push_back(line);
    return vectorWords;
}

vector<int> FriendsParser::getFriendsKeyList() {
    vector<int> friendsKey;
    vector<string> toConvert = this->getVectorWords();
    toConvert.pop_back();
    for (string &s: toConvert){
        friendsKey.push_back(stoi(s));
    }
    return friendsKey;
}

vector<int> GameSavedParser::getPlayersKey() {
    vector<int> playersKey;
    vector<string> toConvert = this->getVectorWords();
    // supprime le .txt
    toConvert.pop_back();
    toConvert.erase(toConvert.begin(), toConvert.begin() + 1);  // supprime le 1 element, qui est l'indexe de la partie
    for (string &s: toConvert){
        playersKey.push_back(stoi(s));
    }
    return playersKey;
}

// compare the number of win of each account
bool compareForRanking(string account1, string account2) {
    CSVParser account1Parser{account1};
    CSVParser account2Parser{account2};
    vector<string> dataAccount1 = account1Parser.getVectorWords();
    vector<string> dataAccount2 = account2Parser.getVectorWords();
    return stoi(dataAccount1[1]) > stoi(dataAccount2[1]);
}