#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <vector>

    class Piece{
        protected:
            int row,col;
            bool isRed;
            float radius=30.f;
        public:
            Piece(int r,int c, bool red){
                row=r;
                col=c;
                isRed=red;
            }

            virtual ~Piece(){}

            int getRow() const{
                return row;
            }

            int getCol() const{
                return col;
            }

            bool getRed() const{
                return isRed;
            }

            void setPosition(int r,int c){
                row=r;
                col=c;
            }

            virtual bool canMove(int targetR,int targetC, Piece* board[8][8])=0;

            virtual void draw(sf::RenderWindow& window)=0;
    };

    class Pawn : public Piece{
        public:
            Pawn(int r, int c, bool red):Piece(r,c,red){};

            bool canMove(int targetR,int targetC, Piece* grid[8][8])override{
                int diffR=targetR-row;
                int diffC=std::abs(targetC-col);

                int allowedDirection;
                if(isRed){
                    allowedDirection=-1;
                }
                else{
                    allowedDirection=1;
                }

                if(diffR == allowedDirection && diffC == 1){
                    return true;
                }

                if(diffR==(2*allowedDirection) && diffC==2){
                    int midR=(row + targetR)/2;
                    int midC=(col + targetC)/2;

                    if(grid[midR][midC] != nullptr){
                        if(grid[midR][midC]->getRed() != isRed){
                            return true;
                        }
                    }
                }

                return false;
            }

            void draw(sf::RenderWindow& window) override{
                sf::CircleShape shape(radius);
                if(isRed){
                    shape.setFillColor(sf::Color(200,0,0));
                }
                else{
                    shape.setFillColor(sf::Color(0,0,200));
                }
                shape.setPosition({col* 80.f + 10.f, row* 80.f + 10.f});
                window.draw(shape);
            }
    };

    class King : public Piece{
        public:
            King(int r, int c, bool red):Piece(r,c,red){};

            bool canMove(int targetR,int targetC, Piece* grid[8][8])override{
                int diffR=std::abs(targetR-row);
                int diffC=std::abs(targetC-col);

                if(diffR == 1 && diffC == 1){
                    return true;
                }

                if(diffR==2 && diffC==2){
                    int midR=(row + targetR)/2;
                    int midC=(col + targetC)/2;

                    if(grid[midR][midC]!= nullptr){
                        if(grid[midR][midC]->getRed() != isRed){
                            return true;
                        }
                    }
                }

                return false;
            }

            void draw(sf::RenderWindow& window) override{
                sf::CircleShape shape(radius);
                if(isRed){
                    shape.setFillColor(sf::Color(200,0,0));
                }
                else{
                    shape.setFillColor(sf::Color(0,0,200));
                }
                shape.setPosition({col* 80.f + 10.f, row* 80.f + 10.f});
                window.draw(shape);

                sf::CircleShape crown(15.f);
                crown.setFillColor(sf::Color(255,215,0));
                crown.setPosition({(col*80.f) + 25.f, (row*80.f) + 25.f});
                window.draw(crown);
            }
    };

    class Board{
        private:
            Piece* grid[8][8];
            std::vector<Piece*> pieces;
            Piece* selectedPiece=nullptr;
            bool RedTurn=true;

            void checkPromotion(int row,int col){
                Piece* p = grid[row][col];

                if(p==nullptr){
                    return;
                }

                bool shouldPromote= false;

                if(p->getRed() ==true && row==0){
                    shouldPromote=true;
                }

                if(p->getRed() == false && row==7){
                    shouldPromote=true;
                }

                if(shouldPromote){
                    bool color = p->getRed();

                    for(int i=0;i<pieces.size();i++){
                        if(pieces[i]==p){
                            pieces.erase(pieces.begin()+i);
                            break;
                        }
                    }

                    delete p;

                    King* k= new King(row,col,color);
                    grid[row][col]=k;
                    pieces.push_back(k);

                    std::cout<<"Piece at"<<row<<","<<col<<" has been promoted to a King"<<std::endl;
                }

            }

        public:
            Board(){
                for(int i=0;i<8;i++){
                    for(int j=0;j<8;j++){
                        grid[i][j]=nullptr;
                    }
                }
            }
            void setUp(){
                
                for(auto p: pieces) {
                    delete p;
                }
                pieces.clear();

                for(int r = 0; r < 8; r++) {
                    for(int c = 0; c < 8; c++) {
                      grid[r][c] = nullptr; 
                    }
                }

                for(int r=0;r<8;r++){
                    for(int c=0;c<8;c++){
                        grid[r][c]=nullptr;
                        if((r+c)%2!=0){
                            if(r<3){
                                Piece* p=new Pawn(r,c,false);
                                pieces.push_back(p);
                                grid[r][c]=p;
                            }
                            else if(r>4){
                                Piece* p=new Pawn(r,c,true);
                                pieces.push_back(p);
                                grid[r][c]=p;
                            }
                        }
                    }
                }
            }
            void draw(sf::RenderWindow& window){
                float tileSize = 80.f;

                for(int r=0;r<8;r++){

                    for(int c=0;c<8;c++){

                    sf::RectangleShape square(sf::Vector2f({tileSize, tileSize}));
                    square.setPosition({c*tileSize, r*tileSize});

                    if((r+c)%2==0){
                        square.setFillColor(sf::Color(235,235,208));
                    }
                    else{
                        square.setFillColor(sf::Color(0,0,0));
                    }
                    window.draw(square);
                    }  
                }
                for(auto& p : pieces){
                        if(p) p->draw(window);
                    }
            }

            bool canJumpagain(Piece* p){
                int r=p->getRow();
                int c=p->getCol();

                int dr[]={-2,-2,2,2};
                int dc[]={-2,2,-2,2};

                for(int i=0;i<4;i++){
                    int targetR=r+dr[i];
                    int targetC=c+dc[i];

                    if(targetR>=0 && targetR <8 && targetC>=0 && targetC<8){
                        if(grid[targetR][targetC]==nullptr){
                            if(p->canMove(targetR,targetC,grid)){
                                return true;
                            }
                        }
                    }
                }
                return false;
            }
            
            void handleSelection(int row,int col){

                if(row<0 || row>7 || col<0 || col>7){
                    return;
                }

                if(selectedPiece==nullptr){
                    Piece* p=grid[row][col];
                    if(p != nullptr && p->getRed()==RedTurn){
                        selectedPiece=p;
                        std::cout<<"Selected Piece is at"<<row<<","<<col<<std::endl;
                    }
                }
                else{
                    if (grid[row][col]==nullptr){
                        if(selectedPiece->canMove(row,col,grid)){
                           
                            bool wasJump=(std::abs(row-selectedPiece->getRow())==2);
                            
                            if(wasJump){

                                int midR=(row+selectedPiece->getRow())/2;
                                int midC=(col+selectedPiece->getCol())/2;

                                Piece* captured=grid[midR][midC];
                                if(captured!=nullptr){
                                    grid[midR][midC]=nullptr;

                                    for(auto it=pieces.begin(); it!=pieces.end(); ++it){
                                        if(*it==captured){
                                            delete *it;
                                            pieces.erase(it);
                                            break;
                                        }
                                    }
                                }
                            }

                            grid[selectedPiece->getRow()][selectedPiece->getCol()]=nullptr;
                            grid[row][col]=selectedPiece;

                            selectedPiece->setPosition(row,col);

                            if(wasJump){
                                while(canJumpagain(selectedPiece)){
                                    int r=selectedPiece->getRow();
                                    int c=selectedPiece->getCol();

                                    int dr[]={-2,-2,2,2};
                                    int dc[]={-2,2,-2,2};

                                    bool jumpFound=false;
                                    for(int i=0;i<4;i++){
                                        int tR = r + dr[i];
                                        int tC = c + dc[i];

                                        if(tR>=0 && tR<8 && tC>=0 && tC<8){
                                            if(grid[tR][tC]==nullptr && selectedPiece->canMove(tR,tC,grid)){
                                                int mR=(r+tR)/2;
                                                int mC=(c+tC)/2;
                                                Piece* cap = grid[mR][mC];

                                                if(cap!=nullptr){
                                                    grid[mR][mC] = nullptr;
                                                    for (auto it = pieces.begin(); it != pieces.end(); ++it) {
                                                        if (*it == cap) {
                                                            delete *it;
                                                            pieces.erase(it);
                                                            break;
                                                        }
                                                    }
                                                }

                                                grid[selectedPiece->getRow()][selectedPiece->getCol()]=nullptr;
                                                grid[tR][tC]=selectedPiece;
                                                selectedPiece->setPosition(tR,tC);

                                                jumpFound=true;
                                                std::cout<<"Multi-Jump Activated"<<std::endl;
                                                break;
                                            }
                                        }
                                    }
                                    if(!jumpFound){
                                        break;
                                    }
                                }
                            }

                            checkPromotion(row,col);

                            selectedPiece=nullptr;
                            RedTurn=!RedTurn;
                            std::cout<<"Piece has been moved to"<<row<<","<<col<<std::endl;
                            checkWinCondition();
                        }
                        else{
                            selectedPiece=nullptr;
                        }

                            
                    }
                    else{
                        if(grid[row][col]==nullptr){
                            std::cout<<"Invalid move, please select a valid destination."<<std::endl;
                        }
                        else if(grid[row][col]->getRed()==RedTurn){
                            selectedPiece=grid[row][col];
                        }
                        else{
                            std::cout<<"Invalid move, you cannot capture your own piece."<<std::endl;
                        }
                    }
                }
            }

            bool canMoveAnywhere(bool isRed) {
                for (Piece* p : pieces) {

                    if (p->getRed() == isRed) {

                        for (int r = 0; r < 8; r++) {
                            for (int c = 0; c < 8; c++) {
                                if (p->canMove(r, c, grid)) {
                                    return true;
                                }
                            }
                        }
                    }
                }
                return false;
            }

            void checkWinCondition() {

                if (!canMoveAnywhere(RedTurn)) {
                    std::cout << "\n===============================" << std::endl;
                    if (RedTurn) {
                        std::cout << "  BLUE WINS BY BLOCKADING RED! " << std::endl;
                    } else {
                        std::cout << "  RED WINS BY BLOCKADING BLUE! " << std::endl;
                    }
                    std::cout << "===============================\n" << std::endl;
                    
                }
            }

            ~Board(){
                for(auto p: pieces){
                    delete p;
                }
            }
    };

    

    int main(){
        sf::RenderWindow window(sf::VideoMode({640,640}),"Checkers Project");

        Board b;
        b.setUp();

        while(window.isOpen()){
                while(const std::optional event = window.pollEvent()){
                    if(event->is<sf::Event::Closed>()){
                        window.close();
                    }
                    if(auto mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()){
                        if(mouseEvent->button == sf::Mouse::Button::Left){
                            int col=mouseEvent->position.x/80;
                            int row=mouseEvent->position.y/80;

                            std::cout<<"Clicked on row"<<row<<","<<col<<std::endl;

                            if(row >=0 && row < 8 && col >=0 && col < 8){
                                b.handleSelection(row,col);
                            }
                        }
                    }
                }
                window.clear();
                b.draw(window);
                window.display();
        }
            return 0;
    }