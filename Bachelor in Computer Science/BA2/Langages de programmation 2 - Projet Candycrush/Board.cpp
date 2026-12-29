#include "Board.hpp"
/*******
* Case *
********/
//Le contructeur de Case qui en debut de partie crée aussi les bonbons, murs, glaçages, ingrédient
//int type : Désigne l'entité 
//int x : coordonné x
//int y : coordonné y
//int Form : forme de cette entité
Case::Case(int type, int x, int y, int Form){
    position.x = x;
    position.y = y;
    if(type == candy){
        caseType = candy;
        if(Form == -1){
            Form = rand() % 6;
        }
        entity = make_shared<Candy>(Form,-1,-1);
    }
    else if(type == wall){
        caseType = wall;
        entity = make_shared<Wall>(Point{x,y});
    }
    else if(type == ice){
        caseType = ice;
        entity = make_shared<Ice>();
    }
    else if(type == ingredient){
        caseType = ingredient;
        entity = make_shared<Ingredient>(Form);
    }
}

/*******
* Board *
********/
// Debugger
void Board::printChecked(){  
    for( int i = 0; i < checked.size(); i++){
        string ligne = "[";
        for( int j = 0; j < checked[i].size(); j++){
            if(checked[i][j]){
                ligne += "T, ";
            }
            else{
                ligne += "F, ";
            }
        }
        cout<<ligne<<endl;
    }
}

// Debugger
void Board::printpointBlasted(){
    for(int i = 0; i < pointsBlasted.size(); i++){
        for(int j = 0; j < pointsBlasted[i].size(); j++){
            cout<<"Point : "<<pointsBlasted[i][j].x<<", "<<pointsBlasted[i][j].y;
        }
        cout<<endl;
    }
}

//Lance une partie
//string filename : Nom du fichier level X
void Board::startGame(string filename){
    initBoard(filename);
    getBestScoreInFile();
    pthread_create(&thread_checkRules, NULL, Board::checkRules, this);
}

// Remplace les bonbons par un nouveau bonbon quand il n'y as plus de coups possibles
void Board::NewCandyBoard(){
    for(int i = 0; i < y; i++){
        for(int j = 0; j < x; j++){
            if(board[i][j]->getCaseType() == Case::candy){
                board[i][j] = make_shared<Case>(Case::candy, j, i, -1);
            }          
        }
    }
}

// Vérifie qu'il y a au moins un coup possible
bool Board::checkImpossible(){
    for(int i = 0; i < y; i++){
        for(int j = 0; j < x; j++){ // parcours tous les points du plateau
            for(Point &d : FourDirections){ // décalage dans les quatre directions
                if(i+d.x >= 0 && i+d.x < x && j+d.y >= 0 && j+d.y < y){
                    if((board[i][j]->getCaseType() == Case::candy 
                        || board[i][j]->getCaseType() == Case::specialCandy 
                        || board[i][j]->getCaseType() == Case::ingredient) 
                    && (board[i+d.x][j+d.y]->getCaseType() == Case::candy 
                        || board[i+d.x][j+d.y]->getCaseType() == Case::specialCandy 
                        || board[i+d.x][j+d.y]->getCaseType() == Case::ingredient)){ // verifie que les deux cases on un type qui peut être échanger
                        switchCase({i, j}, {i+d.x, j+d.y}); // échange le deux cases
                        if(CheckGoodMove({i, j})){  // vérifie que l'échange est un bon coup
                            switchCase({i, j}, {i+d.x, j+d.y});
                            suggestion[0] = {i, j};
                            suggestion[1] = {i+d.x, j+d.y};
                            return true;
                        }
                        switchCase({i, j}, {i+d.x, j+d.y}); // remets les cases a leurs place
                    }
                }
            }
        }
    }
    return false;
}

// Debugger
void Board::printstate(){
    int form = -1;
    for(int i = 0; i<y; i++){//row
        string ligne= "[";
        for(int j = 0; j< x; j++){
            Point point = board[i][j]->getPosition();
            
            if(board[i][j]->getCaseType() == Case::candy){
                form = board[i][j]->get();
            }
            else if(board[i][j]->getCaseType() == Case::specialCandy){
                form = board[i][j]->get();
            }
            ligne += to_string(form)+", ";
        }
        ligne += "]";
        cout<<ligne<<endl;
    }  
}

//Ecris dans le fichier "bestScore.txt" si le score actuelle est superior que l'ancient mieulleur score
void Board::setSCore(){
    string filename("bestScore.txt");
    ofstream ouput(filename.c_str());
    if(!ouput.is_open()){
        cout<<"File cannot be open"<<endl;
        return;
    }
    else{
        if(score >= bestScore){
            ouput<<score;
        }
        else{
            ouput<<bestScore;
        }
    }
    ouput.close();
}

//Lis le fichier "bestScore.txt" pour obtenir le mieulleur score
void Board::getBestScoreInFile(){
    string filename("bestScore.txt");
    string line = "";
    ifstream input_file(filename);
    if(input_file){
        getline(input_file, line);
        if(line != ""){
            bestScore = stoi(line);
        }
    }
    input_file.close();
}

// remplis le plateau de cases selon le fichier
void Board::initBoard(string file){
    string filename(file);
    vector<string> lines;
    string line;
    ifstream input_file(filename);
    int y_line=0;
    vector<string> vectorWords;
    array<char, 2> wall = {"X"};
    array<char, 2> ice = {"O"};
    array<char, 2> virgulos = {","};
    array<char, 2> cherry = {"C"};
    array<char, 2> hazelnut = {"H"};

    if (!input_file.is_open()) {
        cerr << "Could not open the file - '"
             << filename << "'" << endl;
        return;
    }

    while(getline(input_file, line)){
        for(int i = 0; i < line.size(); i++){// parcours la ligne reçue de "getline(input_file, line)"
            if(line[i] == wall[0]){
                board[y_line][i/2] = make_shared<Case>(Case::wall, i/2, y_line, -1);
            }
            else if(line[i] == ice[0]){
                numberOfIce++;
                board[y_line][i/2] = make_shared<Case>(Case::ice, i/2, y_line, -1);
            }
            else if(line[i] != wall[0] && line[i] != ice[0] && line[i] != virgulos[0] && line[i] != cherry[0] && line[i] != hazelnut[0]){
                int number = (int)(line[i] - '0');
                board[y_line][i/2] = make_shared<Case>(Case::candy, i/2, y_line, number);
            }
            else if(line[i] == cherry[0]){
                numberOfCherry++;
                board[y_line][i/2] = make_shared<Case>(Case::ingredient, i/2, y_line, 0);
            }
            else if(line[i] == hazelnut[0]){
                numberOfHazelnut++;
                board[y_line][i/2] = make_shared<Case>(Case::ingredient, i/2, y_line, 1);         
            }
        }
        y_line++;
    }
    input_file.close();
    
}

//vérifie qu'un alignement de trois peut être fait a partir de ce point
// Point point : coordonné (x,y) de la case
bool Board::CheckGoodMove(Point point){
    bool sameCandy;
    int candyGroupLength_x = 0;
    int candyGroupLength_y = 0;
    int candyGroupLength = 0;
    int increment = 1;
    for(Point &d : FourDirections){
        candyGroupLength = 0;
        increment = 1;
        sameCandy = true;
        while(sameCandy){//continue dans l'une des 4 direction tant que le bonbon est le meme
            if(point.x+(d.x*increment) >= 0 && point.x+(d.x*increment) < x 
            && point.y+(d.y*increment) >= 0 && point.y+(d.y*increment) < y){// verifie qu'on sort pas du plateau
                if((board[point.x][point.y]->getCaseType() == Case::candy || board[point.x][point.y]->getCaseType() == Case::specialCandy)
                && (board[point.x+(d.x*increment)][point.y+(d.y*increment)]->getCaseType() == Case::candy 
                || board[point.x+(d.x*increment)][point.y+(d.y*increment)]->getCaseType() == Case::specialCandy)){ 
                    //vérifie que les cases en ce point et dans la direction vérifiée contiennent soit un bonbon ou un bonbon spécial
                    if(board[point.x][point.y]->get() == board[point.x+(d.x*increment)][point.y+(d.y*increment)]->get()){
                        //si la case suivante dans l'une des 4 direction contient le meme bonbon
                        candyGroupLength++;  
                        increment++;
                    }
                    else{
                        sameCandy = false;
                    }
                }
                else{
                    sameCandy = false;
                }
            }
            else{
                sameCandy = false;
            } 
        }
        if(d.x == 0){
            candyGroupLength_x += candyGroupLength;
        }
        else if(d.y == 0){
            candyGroupLength_y += candyGroupLength;
        }
        if(candyGroupLength_x >= 2 || candyGroupLength_y >= 2){
            return true;
        }
    }
    return false;
}

//Effect du bonbon special bombe
//int candy : le type de bonbon
void Board::Bombed(int candy){
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){// parcours toutes les cases
            if(board[i][j]->getCaseType() == Case::candy){
                if(board[i][j]->get() == candy){
                    NormalBlastedPoint({i, j});
                }
            }
            else if(board[i][j]->getCaseType() == Case::specialCandy){
                if(board[i][j]->get() == candy){
                    SpecialBlastedPoint({i, j});
                }
            }
        }
    }
}

//Application de l'effect du bonbon spécial bombe
void Board::applyBomb(int index){
    moves--;
    Bombed(board[cases[index].x][cases[index].y]->get());//l'effet de ce bonbon spécial
    NormalBlastedPoint(cases[(index+1)%2]);// faire disparaitre la bombe
    animationOn = true;
    pthread_create(&thread_checkRules, NULL, Board::checkRules, this);// lancer la verification des règles du jeu
}

//Vérifie si un coup est valide
// int x : position en x de la case appuyée
// int y : position en y de la case appuyée
// int x1 : position en x de la case lachée
// int y1 : position en x de la case lachée
void Board::CheckMove(int x, int y, int x1, int y1){
    cases[0] = {y,x}; 
    cases[1] = {y1, x1};
    if(!animationOn){// ne peut pas faire le coup si le plateau est animé
        if(  (board[cases[0].x][cases[0].y]->getCaseType() == Case::candy 
           || board[cases[0].x][cases[0].y]->getCaseType() == Case::specialCandy 
           || board[cases[0].x][cases[0].y]->getCaseType() == Case::ingredient) 
        &&   (board[cases[1].x][cases[1].y]->getCaseType() == Case::candy 
           || board[cases[1].x][cases[1].y]->getCaseType() == Case::specialCandy 
           || board[cases[1].x][cases[1].y]->getCaseType() == Case::ingredient)){// peut bouger seulement des bonbons, des bonbons specials et ingredients
            switchCase(cases[0], cases[1]);
            if(board[cases[0].x][cases[0].y]->getSpecialCandy() == 2){// si la case appuyée est une bombe
                applyBomb(1);
            }
            else if(board[cases[1].x][cases[1].y]->getSpecialCandy() == 2){// si la case lachée est une bombe
                applyBomb(0);
            }
            else{
                if(CheckGoodMove(cases[0]) || CheckGoodMove(cases[1])){
                    moves--;
                    animationOn = true;
                    pthread_create(&thread_checkRules, NULL, Board::checkRules, this);
                }
                else{
                    switchCase(cases[0], cases[1]);
                }
            }
        }
    }
}

//Echange entre deux cases
void Board::switchCase(Point point1, Point point2){
    shared_ptr<Entity> entity1 = board[point1.x][point1.y]->getEntity();
    shared_ptr<Entity> entity2 = board[point2.x][point2.y]->getEntity();
    int newType1 = board[point1.x][point1.y]->getCaseType();
    int newType2 = board[point2.x][point2.y]->getCaseType();
    board[point1.x][point1.y]->setEntity(entity2, newType2);
    board[point2.x][point2.y]->setEntity(entity1, newType1);
}

//Trouves les lignes de bonbons
//Point point : coordonné (x,y) de la case
//Point d : direction
bool Board::CandyGroup(Point point, Point d){   
    if((point.y+d.y >= 0) && (point.y+d.y < y) && (point.x+d.x >= 0) && (point.x+d.x < x) 
    && (board[point.x+d.x][point.y+d.y]->getCaseType() == Case::candy 
    || board[point.x+d.x][point.y+d.y]->getCaseType() == Case::specialCandy)){   
        if(board[point.x][point.y]->get() == board[point.x+d.x][point.y+d.y]->get()){  
            counter++; 
            Point nextPoint = {point.x+d.x, point.y+d.y};
            bool v = CandyGroup(nextPoint, d);
            if(!checked[nextPoint.x][nextPoint.y]){
                checked[nextPoint.x][nextPoint.y] = v;
            }
        } 
    }
    if(counter >= 3){
        return true;
    }
    return false;

}

//Distingue les groupes de bonbons
//Point point : coordonné (x,y) de la case
void Board::makeCandyGroup(Point point){
    for(Point &d : FourDirections){
        if((point.y+d.y >= 0) && (point.y+d.y < y) && (point.x+d.x >= 0) && (point.x+d.x < x) 
        && (board[point.x+d.x][point.y+d.y]->getCaseType() == Case::candy 
        || board[point.x+d.x][point.y+d.y]->getCaseType() == Case::specialCandy)){   
            if(checked[point.x+d.x][point.y+d.y] 
            && (board[point.x+d.x][point.y+d.y]->get() == board[point.x][point.y]->get())){  
                Point nextPoint = {point.x+d.x, point.y+d.y};
                checked[nextPoint.x][nextPoint.y] = false;
                (pointsBlasted.back()).push_back(nextPoint);
                makeCandyGroup(nextPoint);
            } 
        }
    }             
}

//Verifie s'il y a un groupe de bonbons
void Board::CheckExplosion(){
    for(int i = 0; i < getSize(); i++){
        for(int j = 0; j < getSize(); j++){
            if(board[i][j]->getCaseType() == Case::candy || board[i][j]->getCaseType() == Case::specialCandy){
                for(Point &d : FourDirections){
                    counter = 1;
                    bool groupe = CandyGroup({i,j}, d); 
                    if(!checked[i][j]){
                        checked[i][j] = groupe;
                    }
                }
            }
        }
    }
}

// Réinitialise Checked
void Board::ResetChecked(){
    for(int i = 0; i < y; i++){
        for(int j = 0; j < x; j++){
            checked[i][j] = false;
        }
    }
}

//Explose une ligne horizontale
//Point point : point qui donne la position du bonbon qui a causé cette explosion
void Board::BlastedRow(Point point){
    for(int i = 0; i < x; i++){
        if(board[point.x][i]->getCaseType() == Case::candy || i == point.y){//applique une explosion normale sur lui même pour qu'il n'y ait pas de récursivité infinie 
            NormalBlastedPoint({point.x, i});
        }
        else if(board[point.x][i]->getCaseType() == Case::specialCandy){
            SpecialBlastedPoint({point.x, i});
        }
        else if(board[point.x][i]->getCaseType() == Case::ice){
            BlastIce({point.x, i});
        }
    }
}

//Explose une ligne verticale
//Point point : point qui donne la position du bonbon qui a causé cette explosion
void Board::BlastedColumn(Point point){
    for(int i = 0; i < y; i++){
        if(board[i][point.y]->getCaseType() == Case::candy || i == point.x){//applique une explosion normale sur lui même pour qu'il n'y ait pas de récursivité infinie
            NormalBlastedPoint({i, point.y});
        }
        else if(board[i][point.y]->getCaseType() == Case::specialCandy){
            SpecialBlastedPoint({i, point.y});
        }
        else if(board[i][point.y]->getCaseType() == Case::ice){
            BlastIce({i, point.y});
        }
    }
}

//Explose les bonbons autoure d'une case et lui meme
//Point point : coordonné (x,y) de la case
void Board::BlastedSquare(Point point){
    std::shared_ptr<Case> caseatpos = board[point.x][point.y];
    std::shared_ptr<Case> NeighborCase;
    if(caseatpos->isWrapped()){
        caseatpos->unWrap();
    }
    else{
        setCaseToNull({point.x, point.y});
    }
    
    for(Point &d : EightDirections){
        if(point.x+d.x >= 0 && point.x+d.x < x && point.y+d.y >= 0 && point.y+d.y < y){
            NeighborCase = board[point.x+d.x][point.y+d.y];
            if(NeighborCase->getCaseType() == Case::candy){
                NormalBlastedPoint({point.x+d.x, point.y+d.y});
            }
            else if(NeighborCase->getCaseType() == Case::specialCandy){
                SpecialBlastedPoint({point.x+d.x, point.y+d.y});
            }
            else if(NeighborCase->getCaseType() == Case::ice){
                BlastIce({point.x+d.x, point.y+d.y});
            }
        }
    }
}

//Remplis le vector pointsBlasted des groupes de mêmes bonbons à exploser
void Board::fillPointsBasted(){
    for(int i = 0; i < checked.size(); i++){
        for(int j = 0; j < checked[i].size(); j++){
            if(checked[i][j]){
                checked[i][j] = false;
                pointsBlasted.push_back({});
                (pointsBlasted.back()).push_back({i, j});     
                makeCandyGroup({i, j});
            }
        }
    }
}

//Crée le bonbon special "Striped Candy"
//int index : l'indice, du groupe de même bonbons qui a formé ce special bonbon, dans pointsBlasted
//int candy : le type de bonbon
void Board::MakeStripedCandy(int index, int candy){
    Point position = pointsBlasted[index].back();
    int type;
    if(cases[0].x == cases[1].x){
        type = 1;
    }
    else if(cases[0].y == cases[1].y){
        type = 2;
    }
    else{
        type = (rand() % 2) + 1;
    }
    if(board[position.x][position.y]->getCaseType() == Case::candy){
        NormalBlastedPoint(position);
    }
    else if(board[position.x][position.y]->getCaseType() == Case::specialCandy){
        SpecialBlastedPoint(position);
    }
    board[position.x][position.y]->setEntity(make_shared<StripedCandy>(candy, 0, type), Case::specialCandy);
    pointsBlasted[index].pop_back();// supprime le dernier element de la sous liste car on a crée un special bonbon dans cette case.
}

//Crée le bonbon spécial "wrapped Candy"
//int index : l'indice, du groupe de même bonbons qui a formé ce special bonbon, dans pointsBlasted
//int candy : la forme de se groupe de bonbons
void Board::MakeWrappedCandy(int index, int candy){
    Point position = pointsBlasted[index].back();
    board[position.x][position.y]->setEntity(make_shared<WrappedCandy>(candy, 1, 2), Case::specialCandy);
    pointsBlasted[index].pop_back();
}

//Crée le special bonbon "Bomb"
//int index : l'indice, du groupe de même bonbons qui a formé ce special bonbon, dans pointsBlasted
void Board::MakeBombCandy(int index){
    Point position = pointsBlasted[index].back();
    checkIce(position);
    board[position.x][position.y]->setEntity(make_shared<BombCandy>(-1, 2, 0), Case::specialCandy);
    pointsBlasted[index].pop_back();
}

//Verifie s'il y a du glaçage autoure de la case
//Point point : coordonné (x,y) de la case
void Board::checkIce(Point point){
    for(Point &d : FourDirections){ 
        if(point.x+d.y >= 0 && point.x+d.y < x && point.y+d.x >= 0 && point.y+d.x < y){
            if(board[point.x+d.y][point.y+d.x]->getCaseType() == Case::ice){
                BlastIce({point.x+d.y, point.y+d.x});
            }
        }
    }
}

//Diminue la vie du glaçage jusqu'a ce qu'il disparaît
//Point point : coordonné (x,y) de la case
void Board::BlastIce(Point point){
    board[point.x][point.y]->decreaseIceHealth();
    if(board[point.x][point.y]->get() == 0){
        setCaseToNull({point.x, point.y});
    }
}

//Enleeve les "wrapped Candy" aprés leur première exp
void Board::CleanBoard(){
    for(int i = 0; i < y; i++){
        for(int j = 0; j < x; j++){
            shared_ptr<Case> casetoCheck = board[i][j];
            if(casetoCheck->getCaseType() == Case::specialCandy ){
               if(casetoCheck->getSpecialCandy() == Case::wrapped ){ 
                    if(!(casetoCheck->isWrapped())){
                        BlastedSquare({i, j});
                    }   
                }
            }
            if(casetoCheck->getCaseType() == Case::ingredient && (i == y - 1)){
                score += 1000;
                setCaseToNull({i, j});
            } 
        }     
    }
}

//Fait disparaitre le bonbon normal
//Point point : coordonné de la case
void Board::NormalBlastedPoint(Point point){
    checkIce(point);
    setCaseToNull({point.x, point.y});
    score += 50;
}

//Fait disparaitre le special bonbon et applique leur effect
//Point point : coordonné (x,y) de la case
void Board::SpecialBlastedPoint(Point point){
    checkIce(point);
    if(board[point.x][point.y]->getSpecialCandy() == Case::striped){
        if(board[point.x][point.y]->getType() == 1){ //horizontal
            BlastedRow(point);
        }
        else if(board[point.x][point.y]->getType() == 2){ //vertical
            BlastedColumn(point);
        }
    }
    else if(board[point.x][point.y]->getSpecialCandy() == Case::wrapped){
        BlastedSquare(point);
    }
    score += 100;
}

//Fait disparaitre les groupes de mêmes bonbon
void Board::MakeExplosion(){
    fillPointsBasted();
    for(int i = 0; i < pointsBlasted.size(); i++){
        MakeSpecialCandy(i);
        for(int j = 0; j < pointsBlasted[i].size(); j++){
            
            if(board[pointsBlasted[i][j].x][pointsBlasted[i][j].y]->getCaseType() == Case::candy){
                NormalBlastedPoint({pointsBlasted[i][j].x, pointsBlasted[i][j].y});
            }
            else if(board[pointsBlasted[i][j].x][pointsBlasted[i][j].y]->getCaseType() == Case::specialCandy){
                SpecialBlastedPoint({pointsBlasted[i][j].x, pointsBlasted[i][j].y});
            }
        }
    }
    pointsBlasted.clear();
    setSCore();
    getBestScoreInFile();
}

//Crée un bonbon spécial en fonction de la forme du groupe de bonbons normaux qui explose
//int index : l'indice, du groupe de même bonbon qui va formé ce special bonbon, dans pointsBlasted
void Board::MakeSpecialCandy(int index){
    int numberOfCorners = checkCornerCandy(index);
    if(pointsBlasted[index].size() == 4){
        MakeStripedCandy(index, board[pointsBlasted[index][0].x][pointsBlasted[index][0].y]->get());
    }
    else if(pointsBlasted[index].size() == 5 || pointsBlasted[index].size() == 6){
        if(numberOfCorners == 1){
            MakeWrappedCandy(index, board[pointsBlasted[index][0].x][pointsBlasted[index][0].y]->get());
        }
        else if(numberOfCorners == 0){
            MakeBombCandy(index);
        }
    }
    else if(pointsBlasted[index].size() > 6){
        if(numberOfCorners == 0){
            MakeBombCandy(index);
        }
    }
}

//Compte le nombre de coins dans un groupe de bonbons a explosé (0 : bombe ou warped, 1 : stripped )
//int index : l'indice, du groupe de même bonbon, dans pointsBlasted
int Board::checkCornerCandy(int index){
    int corner = 0;
    int numberOfx;
    int numberOfy;
    for(int i = 0; i < pointsBlasted[index].size(); i++){
        numberOfx = 0;
        numberOfy = 0;
        for(int j = 0; j < pointsBlasted[index].size(); j++){
            if(i != j && pointsBlasted[index][i].x == pointsBlasted[index][j].x){
                numberOfx++;
            }
            else if(i != j && pointsBlasted[index][i].y == pointsBlasted[index][j].y){
                numberOfy++;
            }
        }
        if(numberOfx > 0 && numberOfy > 0){
            corner++;
        }
    }
    return corner;
}

//Trouve et explose les groupes de mêmes bonbons
void Board::Explode(){
    CheckExplosion();
    MakeExplosion();
}

//Fait descendre les cases vides dans les colones du plateau
void Board::candyFall(int i, int j){
    Point case1;
    Point case2;
    if(board[i][j]->getCaseType() == Case::empty){
        for(int k = 0; k < i; k++){
            case1 = {i-k, j};
            if(board[i-k-1][j]->getCaseType() == Case::candy || board[i-k-1][j]->getCaseType() == Case::specialCandy 
            || board[i-k-1][j]->getCaseType() == Case::ingredient){// vérifie que la case au-dessus est une case avec laquelle on peux échanger
                case2 = {i-k-1, j};
                switchCase(case1, case2); 
            }
            else if(board[i-k-1][j]->getCaseType() == Case::wall || board[i-k-1][j]->getCaseType() == Case::ice 
            || board[i-k-1][j]->getCaseType() == Case::empty){// vérifie que la case au-dessus est une case avec laquelle on peux pas échanger
                if(j-1 >= 0){
                    if(board[i-k-1][j-1]->getCaseType() == Case::candy || board[i-k-1][j-1]->getCaseType() == Case::specialCandy 
                    || board[i-k-1][j-1]->getCaseType() == Case::ingredient){ // vérifie que la case au-dessus à gauche est une case avec laquelle on peux échanger
                        case2 = {i-k-1, j-1}; 
                        switchCase(case1, case2); 
                    }
                }
                if(j+1 < x){
                    if(board[i-k-1][j+1]->getCaseType() == Case::candy || board[i-k-1][j+1]->getCaseType() == Case::specialCandy 
                    || board[i-k-1][j+1]->getCaseType() == Case::ingredient){// vérifie que la case au-dessus à droite est une case avec laquelle on peux échanger
                        case2 = {i-k-1, j+1};
                        switchCase(case1, case2); 
                    }
                }
                k=i;
            }
            usleep(100000); 
        } 
        makeNewCandy();
    }
}

//Applique les régles du jeu
//void * board : une instance de Board
void * Board::checkRules(void * board){
    Board *board1 = (Board*)board;
    bool animated = board1->animationOn;
    board1->Explode();
    while(animated){
        for(int i = 0; i < y; i++){
            for(int j = 0; j < x; j++){ 
                board1->timeToSuggest = 0;
                board1->candyFall(i, j);          
            }
        }
        board1->CleanBoard();
        board1->impossible = board1->checkImpossible();
        if(!board1->impossible){
            sleep(3);
            board1->NewCandyBoard();
            board1->Explode();
            board1->impossible = board1->checkImpossible();
        }
        
        animated = board1->isThereEmptyCase();
        if(!animated){
            board1->Explode();
            animated = board1->isThereEmptyCase();
        }
    }
    board1->animationOn = false;
    board1->haveYouWon();
    return NULL;
}

//Crée un/des nouveau(x) bonbons
void Board::makeNewCandy(){
    for(int i = 0; i < y; i++){
        if(board[0][i]->getCaseType() == Case::empty){
            int Form = rand() % 6;
            board[0][i]->setEntity(make_shared<Candy>(Form,-1,-1), Case::candy);
        }
    }
}

//Vérifie s'il y a des cases vides qui peuvent être remplis
bool Board::isThereEmptyCase() const {
    int count;
    vector<Point> lineAboveEmpty = {{0, 1}, {1, 1}, {-1, 1}};
    for(int i = 0; i < y; i++){
        for(int j = 1; j < x; j++){
            if(board[j][i]->getCaseType() == Case::empty ){
                count = 0;
                for(Point &d : lineAboveEmpty){//verifie le haut de la case pour voir s'il y a des murs
                    if(j-d.y >= 0 && j-d.y < y && i-d.x >= 0 && i-d.x < x){
                        if(board[j-d.y][i-d.x]->getCaseType() == Case::candy 
                        || board[j-d.y][i-d.x]->getCaseType() == Case::specialCandy
                        || board[j-d.y][i-d.x]->getCaseType() == Case::ingredient){
                            count++;
                        }
                    }
                }
                if(count > 0){
                    return true;
                }
            }
        }   
        if(board[0][i]->getCaseType() == Case::empty){
            return true;
        }
    }
    return false;
}

//Verifie si l'objectif est atteind
bool Board::isObjectiveDone(){
    int numberOfIce = 0;
    int numberOfCherry = 0;
    int numberOfHazelnut = 0;
    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            if(board[i][j]->getCaseType() == Case::ice){
                numberOfIce++;
            }
            if(board[i][j]->getCaseType() == Case::ingredient){
                if(board[i][j]->get() == 0){
                    numberOfCherry++;
                }
                else if(board[i][j]->get() == 1){
                    numberOfHazelnut++;
                }
            }
        }
    }
    
    if(numberOfIce == 0 && numberOfCherry == 0 && numberOfHazelnut == 0){
        return true;
    }
    return false;
}

//Vérifie si vous avez ganger ou perdu
void Board::haveYouWon(){
    if(moves >= 0 && isObjectiveDone()){
        win = 1;
    }
    else if(moves == 0){
        win = -1;
    }
}