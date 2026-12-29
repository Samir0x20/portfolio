#ifndef BOARD_HPP
#define BOARD_HPP

#include <fstream>
#include <iostream>
#include <array>
#include <memory>
#include <vector>
#include <string>
#include <time.h>
#include <unistd.h>
using namespace std;

struct Point{
    int x,y;
};

class Entity {

    public:
        Entity()=default;
        virtual int get()=0;
        virtual void damage(){return;};
        virtual int getSpecialCandy(){return 0;};
        virtual int getType(){return 0;};
        virtual int getCandy(){return 0;};
        virtual void unWrap(){return ;};
        virtual bool isWrapped(){return true;};
};
class Ingredient : public Entity{
    int ingredient;

    public:
        Ingredient(int ingredient_type):ingredient{ingredient_type}{};
        int get(){return ingredient;};
        int getType(){return -1;};
        int getSpecialCandy(){return -1;};
};

class Candy: virtual public Entity { 
    int candy;
    int specialCandy;
    int type;

    public:
        Candy(int candy1, int specialCandy1, int type1):candy{candy1}, specialCandy{specialCandy1}, type{type1}{};
        int get(){return candy;};   
        int getType(){return type;};
        int getSpecialCandy(){return specialCandy;};  
};

class BombCandy: public Candy, virtual public Entity{

    public:
        BombCandy(int candy1, int specialCandy1, int type1): Candy{candy1, specialCandy1, type1}{};
};

class StripedCandy: public Candy, virtual public Entity{

    public:
        StripedCandy(int candy1, int specialCandy1, int type1): Candy{candy1, specialCandy1, type1}{};
};

class WrappedCandy: public Candy, virtual public Entity{
    bool Wrapped = true;
    
    public:
        
        WrappedCandy(int candy1, int specialCandy1, int type1):Candy{candy1,specialCandy1,type1}{};
        bool isWrapped(){return Wrapped;}
        void unWrap(){Wrapped = false;};
        
};

class Wall: public Entity  {
    Point point;

    public:
        Wall(Point point):point{point}{};
        int get(){return -1;};
};

class Ice: public Entity  {
    int health = 2;

    public:
        Ice()=default;
        int get(){return health;};
        void damage(){health--;};
};

class Case {
    public:
        enum caseT{candy, wall, ice, empty, specialCandy, ingredient};
        enum specialCandy {striped, wrapped, bomb};
        enum ingredients {cherry, hazelnut};

    private:
        shared_ptr<Entity> entity = nullptr;
        Point position;
        int caseType = empty;

    public:
        Case(int type, int y, int x, int Form);
        bool isWrapped(){return entity->isWrapped();};
        void unWrap(){return entity->unWrap();};
        void decreaseIceHealth(){entity->damage();};
        
        //setter//
        void setEntityToNull(){
            entity = nullptr;
            caseType = empty;
        };
        void setEntity(shared_ptr<Entity> newEntity, int newType){
            entity = newEntity;
            caseType = newType;
        };
    
        //getter//
        int get(){return entity->get();}
        int getSpecialCandy(){return entity->getSpecialCandy();};
        int getType(){return entity->getType();};
        int getCandy(){return entity->getCandy();};
        int getCaseType(){return caseType;};
        shared_ptr<Entity> getEntity(){return entity;};      
        Point getPosition(){return position;};
};

class Board {
    public:
        static const int y = 9;
        static const int x = 9;

    private:
        pthread_t thread_checkRules;
        array<array<shared_ptr<Case>, x>, y> board;
        array<array<bool, x>, y> checked;
        vector<vector<Point>> pointsBlasted = {};
        array<Point, 2> cases;
        array<Point, 2> suggestion;
        vector<Point> walls;
        vector<Point> ices;
        vector<Point> FourDirections = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        vector<Point> EightDirections = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
        vector<int> stripedCandy;
        mutable bool isThreadBusy = false;
        bool animationOn = true;
        bool PushDragRelease;
        bool impossible = true;
        Point dragPoint = {-1 , -1};
        Point pushPoint = {-1 , -1};
        int counter;
        int score = 0;
        int bestScore = 0;
        int moves = 50;
        int numberOfIce = 0;
        int win = 0;
        int numberOfCherry = 0;
        int numberOfHazelnut = 0;
        mutable int timeToSuggest = 0;
        
    public:     
        Board() = default;
        void startGame(string filename);
        void NewCandyBoard();
        void printstate();
        void switchCase(Point point1, Point point2);
        bool isThereEmptyCase() const;
        bool isObjectiveDone();
        void printChecked();
        void haveYouWon();
        static void * checkRules(void * board);
        void Bombed(int candy);
        void applyBomb(int index);
        void CleanBoard();
        void Explode();
        void NormalBlastedPoint(Point point);
        void SpecialBlastedPoint(Point point);
        void BlastedRow(Point point);
        void BlastedColumn(Point point);
        void BlastedSquare(Point point);
        void BlastIce(Point point);
        bool CandyGroup(Point point, Point direction);
        void ResetChecked();
        void initBoard(string file);
        void fillPointsBasted();
        void printpointBlasted();
        void increaseTimeToSuggestion()const{timeToSuggest++;};
        void candyFall(int i, int j);

        //maker//
        void makeCandyGroup(Point point);
        void makeNewCandy();
        void MakeStripedCandy(int index, int candy);
        void MakeWrappedCandy(int index, int candy);
        void MakeBombCandy(int index);
        void MakeSpecialCandy(int index);
        void MakeExplosion();

        //checker//
        bool checkImpossible();
        bool CheckGoodMove(Point pointCase);
        void CheckExplosion();
        void CheckMove(int x, int y, int x1, int y1);
        int checkCornerCandy(int index);
        void checkIce(Point point);
        
        //setters//
        void setCaseToNull(Point point){(board[point.x][point.y])->setEntityToNull();};
        void setDragPoint(Point newDragPoint){dragPoint = newDragPoint;};
        void setPushPoint(Point newPushpoint){pushPoint = newPushpoint;};
        void setAnimationOn(bool newAnimationOn){animationOn = newAnimationOn;};
        void setSCore();
        void setWin(int newWin){win = newWin;};

        //getters//
        const array<array<shared_ptr<Case>, x>, y> &getBoard() const {return board;}
        int getSize() const {return board.size();};
        Point getDragPoint() const {return dragPoint;};
        Point getPushPoint() const {return pushPoint;};
        bool getImpossible() const {return impossible;};
        bool getAnimationOn() const {return animationOn;};
        int getScore() const {return score;};
        int getBestScore() const {return bestScore;};
        void getBestScoreInFile();
        array<Point, 2> getSuggestion() const {return suggestion;};
        int getTimeToSuggestion()const{return timeToSuggest;};
        int getWin() const {return win;};
        int getMoves() const {return moves;};
        int getNumberOfIce() const {return numberOfIce;};
        int getNumberOfCherry() const {return numberOfCherry;};
        int getNumberOfHazelnut() const {return numberOfHazelnut;};
        ~Board(){
            animationOn = false;
            pthread_join(thread_checkRules, NULL);
            setSCore();
        }
};
#endif