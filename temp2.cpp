#include <iostream>
#include <stdlib.h>
#include <fstream>
using namespace std;
/*
Piece class is an abstract class
In the class piece function finalcheck and getPiece are two pure virtual function
All the pieces like pawn, rook etc are inherited classes of Piece
Manager class is the friend class of FileManager class
Operator overloading is shown in the FileManager class by overloading << operator
Overloading is done by friend function
inline constructor has been used for most of the classes

*/

//forward declaration of classes
class Manager;
class Board;
class Piece;
class Pawn;
class Rook;
class Bishop;
class Knight;
class Queen;
class King;

//Parent class of all the pieces
class Piece {
    char pcolor;
    public :
    Piece () {}  //default constructor
    Piece(char pc) : pcolor(pc) {}  //inline constructor
    char getColor() {
        return pcolor;
    }

    bool canMove(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) {
        Piece* dest = board[drow][dcol];
        if((dest==0) || (dest->getColor() != pcolor)) {
            return finalCheck(prow, pcol, drow, dcol, board);
        }
        else return false;
    }

    virtual bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) = 0; //pure virtual functions
    virtual char getPiece()=0;  //pure virtual function

};
//Rules for Pawns
class Pawn : public Piece {
    public :
    Pawn(){}
    Pawn(char pc) : Piece(pc) {}
    ~Pawn() {}
    char getPiece() {
        return 'P';
    }
    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) {
        Piece* dest[drow][dcol];
        if(dest==0) {
            //when destinaion path is blank these conditions will be checked
            if(dcol==pcol) {
                if(getColor()=='W' && drow==prow+1) {
                    return true;
                }
                else if(getColor()=='B' && drow == prow-1) {
                    return true;
                }
                else return false;
            }
            else return false;
        }

        else {
            //Destination square has different color piece
            if(getColor()=='W' && drow==prow+1 && (dcol==dcol-1 || dcol==pcol+1)) {
                return true;
            }
            else if(getColor()=='B' && drow==prow-1 && (dcol==dcol-1 || dcol==pcol+1)) {
                return true;
            }
            else return false;
        }
    }

};
//Rules for Rooks
class Rook : public Piece {
    public :
    Rook(){}
    Rook(char pc) : Piece(pc) {} //inline constructor
    char getPiece() {
        return 'R';
    }
    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) { 
        if(drow == prow) {
            int div = (dcol - pcol > 0) ? 1 : -1;
            int ccol;
            for (ccol = pcol + div; ccol !=  dcol; ccol = ccol + div) {
                if (board[prow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        }
        else if(dcol==pcol) {
            int div = (drow-prow > 0) ? 1 : -1;
            int crow;
            for(crow = prow+div; crow != drow; crow = crow + div) {
                if(board[crow][pcol] != 0) {
                    return false;
                }
            }
            return true;
        }
        else return false;
    }
};
//Rools for Bishop
class Bishop : public Piece {
    public :
    Bishop() {}
    Bishop(char pc) : Piece(pc) {}
    char getPiece() {
        return 'B';
    }
    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) {
        if((drow-prow == dcol-pcol) || (prow-drow == pcol-dcol) ) {
            int rowDiv = (dcol - pcol > 0) ? 1 : -1;
            int colDiv = (drow-prow > 0) ? 1 : -1;
            int ccol;
            int crow;
            for(ccol = colDiv + pcol, crow = rowDiv + prow; crow != drow && ccol != dcol; ccol = ccol+colDiv, crow = crow+rowDiv) {
                if(board[crow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        }
        else return false;
    }
};
//Rules for Knight
class Knight : public Piece {
    public :
    Knight() {} 
    Knight(char pc) : Piece(pc) {}
    char getPiece() {
        return 'N';
    }
    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) {
        if((dcol==pcol+1 || dcol==pcol-1) && (drow==prow+2 || drow==prow-2)) {
            return true;
        }
        else if((dcol==pcol+2 || dcol==pcol-2) && (drow==prow+1 || drow==prow-1)) {
            return true;
        }
        else return false;
    }
};
//Rules for queen
class Queen : public Piece {
    public :
    Queen() {}
    Queen(char pc) : Piece(pc) {}
    char getPiece() {
        return 'Q';
    }
    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) {
       if(drow == prow) {
            int div = (dcol - pcol > 0) ? 1 : -1;
            int ccol;
            for (ccol = pcol + div; ccol !=  dcol; ccol = ccol + div) {
                if (board[prow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        }
        else if(dcol==pcol) {
            int div = (drow-prow > 0) ? 1 : -1;
            int crow;
            for(crow = prow+div; crow != drow; crow = crow + div) {
                if(board[crow][pcol] != 0) {
                    return false;
                }
            }
            return true;
        } 
        else if((drow-prow == dcol-pcol) || (prow-drow == pcol-dcol) ) {
            int rowDiv = (dcol - pcol > 0) ? 1 : -1;
            int colDiv = (drow-prow > 0) ? 1 : -1;
            int ccol;
            int crow;
            for(ccol = colDiv + pcol, crow = rowDiv + prow; crow != drow && ccol != dcol; ccol = ccol+colDiv, crow = crow+rowDiv) {
                if(board[crow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        }
        else return false;
    }
};
//Rules for King
class King : public Piece {
    public :
    King() {}
    King(char pc) : Piece(pc) {}
    char getPiece() {
        return 'K';
    }
    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* board[8][8]) {
        int rowDiv = drow-prow;
        int colDiv = dcol-pcol;
        if((rowDiv==1 || rowDiv == -1) && (colDiv==1 || colDiv==-1)) {
            return true;
        }
        else return false;
    }
};
//Main Board designing
class Board {
    public :
    Piece* initialBoard[8][8];
    Board() {
        int i, j;
        for(i=0; i<8; i++) {
            for(j=0; j<8; j++) {
                initialBoard[i][j] = 0;
            }
        }
         //Placing white pieces
        for(j=0; j<8; j++) {
            initialBoard[1][j] = new Pawn('W'); //Placing of white pawns
        }
        //Placing of other pieces
        initialBoard[0][0] = new Rook('W');
        initialBoard[0][1] = new Bishop('W');
        initialBoard[0][2] = new Knight('W');
        initialBoard[0][3] = new King('W');
        initialBoard[0][4] = new Queen('W');
        initialBoard[0][5] = new Knight('W');
        initialBoard[0][1] = new Bishop('W');
        initialBoard[0][0] = new Rook('W');

        //Placing black pieces
        for(j=0; j<8; j++) {
        initialBoard[6][j] = new Pawn('B'); //Placing of black pawns
        }
        //Placing other pieces
        initialBoard[7][0] = new Rook('B');
        initialBoard[7][1] = new Bishop('B');
        initialBoard[7][2] = new Knight('B');
        initialBoard[7][3] = new King('B');
        initialBoard[7][4] = new Queen('B');
        initialBoard[7][5] = new Knight('B');
        initialBoard[7][6] = new Bishop('B');
        initialBoard[7][7] = new Rook('B');  
    }
    ~Board() { //Destructor
        int i, j;
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                delete initialBoard[i][j];
                initialBoard[i][j] = 0;
            }
        }
    }
    void design() {
        const int sw = 4;
        const int sh = 3;
        for (int i = 0; i < 8*sh; ++i) {
            int k = i/sh;
            if (i % 3 == 1) {
                cout << '-' << 8-k << '-';
            } else {
                cout << "---";
            }
            // designing the chess board
            for (int j = 0; j < 8*sw; ++j) {
                int l = j/sw;
                if (((i % 3) == 1) && ((j % 4) == 1 || (j % 4) == 2) && initialBoard[7-k][l] != 0) {
                    if ((j % 4) == 1) {
                        cout << initialBoard[7-k][l]->getColor();
                    } else {
                        cout << initialBoard[7-k][l]->getPiece();
                    }
                } else {
                    if ((k + l) % 2 == 1) {
                        cout << '*';
                    } else {
                        cout << ' ';
                    }
                }
            }
            cout << endl;
        }
        // designing the bottom border with numbers
        for (int i = 0; i < sh; ++i) {
            if (i % 3 == 1) {
                cout << "---";
                for (int j = 0; j < 8*sw; ++j) {
                    int l = j/sw;
                    if ((j % 4) == 1) {
                        cout << (l + 1);
                    } else {
                        cout << '-';
                    }
                }
                cout << endl;
            } else {
                for (int j = 1; j < 9*sw; ++j) {
                    cout << '-';
                }
                cout << endl;
            }
        }
    }

    bool isCheck(char pc) {
        // Finding the king for check
        int kr;
        int kc;
        int i,j;
        for (i = 0; i < 8; ++i) {
            for (j = 0; j < 8; ++j) {
                if (initialBoard[i][j] != 0) {
                    if (initialBoard[i][j]->getColor() == pc) {
                        if (initialBoard[i][j]->getPiece() == 'K') {
                            kr = i;
                            kc = j;
                        }
                    }
                }
            }
        }
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (initialBoard[i][j] != 0) {
                    if (initialBoard[i][j]->getColor() != pc) {
                        if (initialBoard[i][j]->canMove(i, j, kr, kc, initialBoard)) {
                            return true;
                        }
                    }
                }
            }
        }

        return false;
    }
    bool moveCheck(char pColor) {
        // Running through all pieces
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (initialBoard[i][j] != 0) {
                    if (initialBoard[i][j]->getColor() == pColor) {
                        for (int mrow = 0; mrow < 8; ++mrow) {
                            for (int mcol = 0; mcol < 8; ++mcol) {
                                if (initialBoard[i][j]-> canMove(i, j, mrow, mcol, initialBoard)) {
                                    // Making move and checking whether king is in check
                                    Piece* temp = initialBoard[mrow][mcol];
                                    initialBoard[mrow][mcol] = initialBoard[i][j];
                                    initialBoard[i][j] = 0;
                                    bool bCanMove = !isCheck(pColor);
                                    // Undoing the move
                                    initialBoard[i][j] = initialBoard[mrow][mcol];
                                    initialBoard[mrow][mcol] = temp;
                                    if (bCanMove) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return false;
    }
};

//class File for file management
//Template Concept
template <typename T>
class FileManager {
    T player1;
    T player2;
    T winner;
    public :
    FileManager() {} 
    void setWinner(int w) {
        if(w == 1) {
            winner = "Player White";
        }
        else if(w == 2) {
            winner = "Player Black";
        }
    }
    void setPlayer(T p1, T p2) {
        player1 = p1;
        player2 = p2;
    }
    //for file management
    void writeInFile() {
        ofstream fout;
        fout.open("data.txt", std::ios_base::app);
        fout << endl << endl << "Player White : " << player1 << endl;
        fout << "Player Black : " << player2 << endl;
        fout << "Winner : ";
        fout.close();
    }
    void writeWinner() {
        ofstream fout;
        fout.open("data.txt", std::ios_base::app);
        fout << winner << endl;
    }

    //Operator overloading
    friend ostream& operator <<(ostream& out, FileManager& fob) {
        out << endl << "Details of the game : " << endl;
        out << "Player White : " << fob.player1 << endl;
        out << "Player Black : " << fob.player2 << endl;
        return out;
    }
    friend class Manager;
};

class Manager
{
    Board gameBoard;
    char playerTurn;
    FileManager<string> fobj;

    public:
    Manager() : playerTurn('W') {}
    ~Manager() {}

    void start() {
        //File management part
        cout<<endl<<endl<<"      Welcome to Chess Game"<<endl<<endl<<endl;
        string p1, p2;
        cout << "Enter name of the players : " << endl;
        cout << "Player White : ";
        fflush(stdin);
        getline(cin, p1);
        cout << "Player Black : ";
        fflush(stdin);
        getline(cin, p2);
        fflush(stdin);
        
        fobj.setPlayer(p1, p2);
        fobj.writeInFile();
        cout << fobj << endl;
        char decision;
        cout << "Do you want to start the game?(y/n)" << endl;
        cin >> decision;
        fflush(stdin);

        if(decision == 'y' || decision == 'Y') {
            do {
                getNextMove(gameBoard.initialBoard);
                alternateTurn();
            } 
            while (!isGameOver());
            gameBoard.design();
        }
        else {
            cout << "Game terminated!" << endl;
            exit(0);
        }
    }
        

    void getNextMove(Piece* GameBoard[8][8]) {
        bool bValidMove  = false;
        do {
            system ("cls");
            cout<<endl<<endl<<"      Welcome to Chess Game"<<endl<<endl<<endl;
            cout<<" Symbols Used in the Game "<<endl<<endl;
            cout<<" WP = White pawn &  BP = Black pawn"<<endl;
            cout<<" WN = White Knight & BN = Black Knight"<<endl;
            cout<<" WB = White Bishop & BB = Black Bishop"<<endl;
            cout<<" WR = White Rook & BR = Black Rook"<<endl;
            cout<<" WQ = White Queen & BQ = Black Queen"<<endl;
            cout<<" WK = White King & BK =Black King"<<endl;
            cout<<"Rule for move is :"<<endl;
            cout<<"Move by typing row & column to another valid location using row & column"<<endl;
            cout <<"For Example : 21 31" << endl<<endl<<endl;
            gameBoard.design();
            //Showing player turn
            cout << playerTurn << "'s Move: ";
            
            int startMove;
            MoveInput : {   
            cin >> startMove;
            }
            if (cin.fail()) {
                cin.clear(); 
                cin.ignore(512, '\n');
                cout << "Input a valid Start Move : " << endl;
                goto MoveInput;
            }
            
            int startRow = (startMove / 10) - 1;
            int startCol = (startMove % 10) - 1;

            cout << "To: ";
            int endMove;
            EndMove : {
            cin >> endMove;
            }
            if (cin.fail()) {
                cin.clear(); 
                cin.ignore(512, '\n');
                cout << "Input a valid End Move : " << endl;
                goto EndMove;
            }
            int endRow = (endMove / 10) - 1;
            int endCol = (endMove % 10) - 1;

            if ((startRow >= 0 && startRow <= 7) &&
                (startCol >= 0 && startCol <= 7) &&
                (endRow >= 0 && endRow <= 7) &&
                (endCol >= 0 && endCol <= 7)) {
                
                Piece* checkPiece = GameBoard[startRow][startCol];
                if ((checkPiece != 0) && (checkPiece->getColor() == playerTurn)) {
                    // Destination check
                    if (checkPiece->canMove(startRow, startCol, endRow, endCol, GameBoard)) {
                        Piece* sTemp = GameBoard[endRow][endCol];
                        GameBoard[endRow][endCol] = GameBoard[startRow][startCol];
                        GameBoard[startRow][startCol] = 0;
                        // Checking for check
                        if (!gameBoard.isCheck(playerTurn)) {
                            delete sTemp;
                            bValidMove = true;
                        } else {
                            GameBoard[startRow][startCol] = GameBoard[endRow][endCol];
                            GameBoard[endRow][endCol] = sTemp;
                        }
                    }
                }
            }
            if (!bValidMove) {
                cout << "Invalid Move!" << endl;
            }
        } while (!bValidMove);
    }

    void alternateTurn() {
        playerTurn = (playerTurn == 'W') ? 'B' : 'W';
    }

    bool isGameOver() {
        bool bCanMove(false);
        bCanMove = gameBoard.moveCheck(playerTurn);
        if (!bCanMove) {
            if (gameBoard.isCheck(playerTurn)) {
                alternateTurn();
                cout << "Checkmate, " << playerTurn << " Wins!" << endl;
                if(playerTurn == 'W') {
                    fobj.setWinner(1);
                    fobj.writeWinner(); 
                }
                else {
                    fobj.setWinner(2);
                    fobj.writeWinner();
                }
            } else {
                cout << "Stalemate!" << endl;
            }
        }
        return !bCanMove;
    }
};

int main() {
    Manager gamePlay;
    gamePlay.start();
    return 0;
}