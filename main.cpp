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
Template has been used for FileManager
*/

//forward declaration of classes
class Manager;
class CBoard;
class Piece;
class Pawn;
class Rook;
class Bishop;
class Knight;
class Queen;
class King;

//Abstract class Piece
class Piece
{
    char pieceColor;
public:
    Piece(char pc) : pieceColor(pc) {} //inline constructor
    ~Piece() {}
    
    char getColor() {
        return pieceColor;
    }

    //first step to check legal move
    bool IsLegalMove(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) {
        Piece* tempDest = gameBoard[drow][dcol];
        if ((tempDest == 0) || (pieceColor != tempDest->getColor())) {
            return finalCheck(prow, pcol, drow, dcol, gameBoard);
        }
        return false;
    }

    //Pure virtual functions
    virtual bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) = 0;
    virtual char getPiece() = 0;
};
 

//class Pawn
class Pawn : public Piece
{
public:
    Pawn(char PieceColor) : Piece(PieceColor) {}  
    ~Pawn() {}

    virtual char getPiece() {
        return 'P';
    }

    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) {
        Piece* tempDest = gameBoard[drow][dcol];
        if (tempDest == 0) {
            // Destination square is unoccupied
            if (pcol == dcol) {
                if (getColor() == 'W') {
                    if (drow == prow + 1) {
                        return true;
                    }
                } 
                else {
                    if (drow == prow - 1) {
                        return true;
                    }
                }
            }
        } 
        else {
            // Destination has piece of opposite color
            if ((pcol == dcol + 1) || (pcol == dcol - 1)) {
                if (getColor() == 'W') {
                    if (drow == prow + 1) {
                        return true;
                    }
                } 
                else {
                    if (drow == prow - 1) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
};

//class Rook
class Rook : public Piece
{
public:
    Rook(char PieceColor) : Piece(PieceColor) {}
    ~Rook() {}

    virtual char getPiece() {
        return 'R';
    }
    
    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) {
        if (prow == drow) {
            int divCol = (dcol - pcol > 0) ? 1 : -1;
            for (int ccol = pcol + divCol; ccol !=  dcol; ccol = ccol + divCol) {
                if (gameBoard[prow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        } 
        else if (dcol == pcol) {          
            int divRow = (drow - prow > 0) ? 1 : -1;
            for (int crow = prow + divRow; crow !=  drow; crow = crow + divRow) {
                if (gameBoard[crow][pcol] != 0) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
};

//class Bishop
class Bishop : public Piece
{
public:
    Bishop(char PieceColor) : Piece(PieceColor) {}
    ~Bishop() {}

    virtual char getPiece() {
        return 'B';
    }

    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) {
        if ((dcol - pcol == drow - prow) || (dcol - pcol == prow - drow)) {
            int divRow = (drow - prow > 0) ? 1 : -1;
            int divCol = (dcol - pcol > 0) ? 1 : -1;
            int crow;
            int ccol;
            for (crow = prow + divRow, ccol = pcol + divCol;
                crow !=  drow;
                crow = crow + divRow, ccol = ccol + divCol)
            {
                if (gameBoard[crow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
};

//class Knight
class Knight : public Piece
{
public:
    Knight(char PieceColor) : Piece(PieceColor) {}
    ~Knight() {}

    virtual char getPiece() {
        return 'N';
    }

    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) {
        if ((pcol == dcol + 1) || (pcol == dcol - 1)) {
            if ((prow == drow + 2) || (prow == drow - 2)) {
                return true;
            }
        }
        if ((pcol == dcol + 2) || (pcol == dcol - 2)) {
            if ((prow == drow + 1) || (prow == drow - 1)) {
                return true;
            }
        }
        return false;
    }
};

//class Queen
class Queen : public Piece
{
public:
    Queen(char PieceColor) : Piece(PieceColor) {}
    ~Queen() {}

    virtual char getPiece() {
        return 'Q';
    }

    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) {
        if (prow == drow) {
            
            int divCol = (dcol - pcol > 0) ? 1 : -1;
            for (int ccol = pcol + divCol; ccol !=  dcol; ccol = ccol + divCol) {
                if (gameBoard[prow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        } 
        
        else if (dcol == pcol) { 
            int divRow = (drow - prow > 0) ? 1 : -1;
            for (int crow = prow + divRow; crow !=  drow; crow = crow + divRow) {
                if (gameBoard[crow][pcol] != 0) {
                    return false;
                }
            }
            return true;
        } 
        
        else if ((dcol - pcol == drow - prow) || (dcol - pcol == prow - drow)) {
            int divRow = (drow - prow > 0) ? 1 : -1;
            int divCol = (dcol - pcol > 0) ? 1 : -1;
            int crow;
            int ccol;
            for (crow = prow + divRow, ccol = pcol + divCol;
                crow !=  drow;
                crow = crow + divRow, ccol = ccol + divCol)
            {
                if (gameBoard[crow][ccol] != 0) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
};

//class King
class King : public Piece
{
public:
    King(char PieceColor) : Piece(PieceColor) {}
    ~King() {}

    virtual char getPiece() {
        return 'K';
    }

    bool finalCheck(int prow, int pcol, int drow, int dcol, Piece* gameBoard[8][8]) {
        int iDelta = drow - prow;
        int jDelta = dcol - pcol;
        if (((iDelta >= -1) && (iDelta <= 1)) &&
            ((jDelta >= -1) && (jDelta <= 1)))
        {
            return true;
        }
        return false;
    }
};

//class CBoard
class CBoard
{
public:
    CBoard() {
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                mainBoard[i][j] = 0;
            }
        }
        //Placing of black pieces
        for (int j = 0; j < 8; ++j) {
            mainBoard[6][j] = new Pawn('B');
        }
        mainBoard[7][0] = new Rook('B');
        mainBoard[7][1] = new Knight('B');
        mainBoard[7][2] = new Bishop('B');
        mainBoard[7][3] = new King('B');
        mainBoard[7][4] = new Queen('B');
        mainBoard[7][5] = new Bishop('B');
        mainBoard[7][6] = new Knight('B');
        mainBoard[7][7] = new Rook('B');

        //Placing of white pieces
        for (int j = 0; j < 8; ++j) {
            mainBoard[1][j] = new Pawn('W');
        }
        mainBoard[0][0] = new Rook('W');
        mainBoard[0][1] = new Knight('W');
        mainBoard[0][2] = new Bishop('W');
        mainBoard[0][3] = new King('W');
        mainBoard[0][4] = new Queen('W');
        mainBoard[0][5] = new Bishop('W');
        mainBoard[0][6] = new Knight('W');
        mainBoard[0][7] = new Rook('W');
    }
    ~CBoard() {
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                delete mainBoard[i][j];
                mainBoard[i][j] = 0;
            }
        }
    }

    void design() {
        using namespace std;
        const int sw = 4;
        const int sh = 3;
        for (int i = 0; i < 8*sh; ++i) {
            int sr = i/sh;
            //designing of sidebar
            if (i % 3 == 1) {
                cout << '-' << 8-sr << '-';
            } 
            else {
                cout << "---";
            }
            //designing the main board
            for (int j = 0; j < 8*sw; ++j) {
                int sc = j/sw;
                if (((i % 3) == 1) && ((j % 4) == 1 || (j % 4) == 2) && mainBoard[7-sr][sc] != 0) {
                    if ((j % 4) == 1) {
                        cout << mainBoard[7-sr][sc]->getColor();
                    } 
                    else {
                        cout << mainBoard[7-sr][sc]->getPiece();
                    }
                } 
                else {
                    if ((sr + sc) % 2 == 1) {
                        cout << '*';
                    } 
                    else {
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
                    int sc = j/sw;
                    if ((j % 4) == 1) {
                        cout << (sc + 1);
                    } 
                    else {
                        cout << '-';
                    }
                }
                cout << endl;
            } 
            else {
                for (int j = 1; j < 9*sw; ++j) {
                    cout << '-';
                }
                cout << endl;
            }
        }
    }

    bool isInCheck(char PieceColor) {
        // Finding the king
        int kr;
        int kc;
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (mainBoard[i][j] != 0) {
                    if (mainBoard[i][j]->getColor() == PieceColor) {
                        if (mainBoard[i][j]->getPiece() == 'K') {
                            kr = i;
                            kc = j;
                        }
                    }
                }
            }
        }
        // Checking opponent's pieces and see if any can take over the king
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (mainBoard[i][j] != 0) {
                    if (mainBoard[i][j]->getColor() != PieceColor) {
                        if (mainBoard[i][j]->IsLegalMove(i, j, kr, kc, mainBoard)) {
                            return true;
                        }
                    }
                }
            }
        }

        return false;
    }

    bool CanMove(char PieceColor) {
        // Running through all pieces
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (mainBoard[i][j] != 0) {
                    if (mainBoard[i][j]->getColor() == PieceColor) {
                        for (int mr = 0; mr < 8; ++mr) {
                            for (int mc = 0; mc < 8; ++mc) {
                                if (mainBoard[i][j]->IsLegalMove(i, j, mr, mc, mainBoard)) {
                                    // checking whether king is in check
                                    Piece* qpTemp = mainBoard[mr][mc];
                                    mainBoard[mr][mc] = mainBoard[i][j];
                                    mainBoard[i][j] = 0;
                                    bool bCanMove = !isInCheck(PieceColor);
                                    // Undoing the move
                                    mainBoard[i][j] = mainBoard[mr][mc];
                                    mainBoard[mr][mc] = qpTemp;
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

    Piece* mainBoard[8][8];
};


//class Filemanager
//using template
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
        else if(w==0) {
            winner = "Draw";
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

//class Manager
class Manager
{
    CBoard mqgameBoard;
    char playerTurn;
    FileManager<string> fobj;
public:
    Manager() : playerTurn('W') {}
    ~Manager() {}

    void Start() {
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
        do {
            GetNextMove(mqgameBoard.mainBoard);
            AlternateTurn();
        } 
        while (!IsGameOver());
        mqgameBoard.design();
    }

    void GetNextMove(Piece* gameBoard[8][8]) {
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

            mqgameBoard.design();

            // Get input and convert to coordinates
            cout << playerTurn << "'s Move: ";
            int startMove;
            fflush(stdin);
            MoveInput : {cin >> startMove; }
            if (cin.fail()) {
                cin.clear(); 
                cin.ignore(512, '\n');
                cout << "Input a valid Start Move : ";
                goto MoveInput;
            }
            int startRow = (startMove / 10) - 1;
            int startCol = (startMove % 10) - 1;

            cout << "To: ";
            int endMove;
            cin >> endMove;
            fflush(stdin);
            int endRow = (endMove / 10) - 1;
            int endCol = (endMove % 10) - 1;

            // Checking that the indices are in range and
            // the source and destination are different
            if ((startRow >= 0 && startRow <= 7) &&
                (startCol >= 0 && startCol <= 7) &&
                (endRow >= 0 && endRow <= 7) &&
                (endCol >= 0 && endCol <= 7)) {
               
                Piece* checkPiece = gameBoard[startRow][startCol];
                
                if ((checkPiece != 0) && (checkPiece->getColor() == playerTurn)) {
                    // Checking that the destination is a valid destination
                    if (checkPiece->IsLegalMove(startRow, startCol, endRow, endCol, gameBoard)) {
                        // Making the move
                        Piece* qpTemp = gameBoard[endRow][endCol];
                        gameBoard[endRow][endCol] = gameBoard[startRow][startCol];
                        gameBoard[startRow][startCol] = 0;
                        // Making sure that the current player is not in check
                        if (!mqgameBoard.isInCheck(playerTurn)) {
                            delete qpTemp;
                            bValidMove = true;
                        } 
                        else { // Undoing the last move
                            gameBoard[startRow][startCol] = gameBoard[endRow][endCol];
                            gameBoard[endRow][endCol]     = qpTemp;
                        }
                    }
                }
            }
            if (!bValidMove) {
                cout << "Invalid Move!" << endl;
            }
        } while (!bValidMove);
    }

    void AlternateTurn() {
        playerTurn = (playerTurn == 'W') ? 'B' : 'W';
    }

    bool IsGameOver() {
        // Checking that the current player can move
        // If not, a stalemate or checkmate
        bool bCanMove(false);
        bCanMove = mqgameBoard.CanMove(playerTurn);
        if (!bCanMove) {
            if (mqgameBoard.isInCheck(playerTurn)) {
                AlternateTurn();
                cout << "Checkmate, " << playerTurn << " Wins!" << std::endl;
                if(playerTurn == 'W') {
                    fobj.setWinner(1);
                    fobj.writeWinner(); 
                }
                else {
                    fobj.setWinner(2);
                    fobj.writeWinner();
                }
            } 
            else {
                cout << "Stalemate!" << endl;
                fobj.setWinner(0);
                fobj.writeWinner();
            }
        }
        return !bCanMove;
    }
    
};

int main() {
    Manager Game;
    Game.Start();
    return 0;
}