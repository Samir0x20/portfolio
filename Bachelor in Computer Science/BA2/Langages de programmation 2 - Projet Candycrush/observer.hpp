#ifndef OBSERVER_H
#define OBSERVER_H

#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <bits/stdc++.h>

using namespace std;
// Pris du cours INFO-F-202 Langages de Programmation 2
struct Observer{
    virtual void subjectChanged(int window, int level)=0;
};

class Subject{
    vector<Observer *> observers;

    public:
        void registerObserver(Observer * observer){
            observers.push_back(observer);
        }

        void removeObserver(Observer * observer){
            remove(observers.begin(), observers.end(), observer);
        }

        void notifyObservers(int window, int level) const {
            for(auto &observer : observers)
                observer->subjectChanged(window, level);
        }
};
#endif