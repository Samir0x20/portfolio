#ifndef OBSERVER_H
#define OBSERVER_H
#include <iostream>
#include <vector>
#include <string>
#include <bits/stdc++.h>
#include <memory>
#include <QVector>
#include <QSharedPointer>

using namespace std;

// Struct permettant de passer des donner entre les obeservers
struct GameData {
    enum GameMode{notAGame, matchmaking1vs1, matchmaking2vs2, resumeGame, playWithFriend, joinGame};
    GameData(int gameMode): gameMode{gameMode} {}
    int gameMode;
    vector<int> players;
    vector<string> moves;
};

// Classe pour les observeurs
struct Observer{
    Observer() = default;
    virtual ~Observer() {}
    virtual void update(int windowToShow, GameData gameData) = 0;
};


// Classe pour les sujets
class Subject{
    QVector<QSharedPointer<Observer>>  observers;
public:
    void registerObserver(QSharedPointer<Observer> obs){
        observers.push_back(obs);
    }
    void removeObserver(QSharedPointer<Observer> obs){
        remove(begin(observers),end(observers),obs);
    }
    // Notifie tous les observers
    void notifyObservers(int windowToShow, GameData gameData={GameData::GameMode::notAGame}) const {
        for (auto &observer:observers)
            observer->update(windowToShow, gameData);
    }
};
#endif // OBSERVER_H
