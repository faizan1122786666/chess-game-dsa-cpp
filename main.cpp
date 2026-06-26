
#include <iostream>
#include <string>
#include <cstdlib>
#include <windows.h>  
using namespace std;
const int board_size = 8;
#define RESET "\033[0m"
#define WHITE_PIECE "\033[1;37m"  
#define BLACK_PIECE "\033[1;31m"  
#define BOARD_BG "\033[48;5;239m"
#define BOARD_BG_ALT "\033[48;5;237m" 
class Board;
class pieces {
protected:
    bool hasMoved = false;
    char name;  
    char color; 
public:
    pieces() {}
    pieces(char name, char color) : name(name), color(color) {}
    virtual bool isValidMove(int startX, int startY, int endX, int endY) = 0; 
    char getName() const { return name; }
    char getColor() const { return color; }
    bool getHasMoved() const { return hasMoved; }
    bool isPathClear(int startRow, int startCol, int endRow, int endCol) {
        pieces* grid[8][8];
        int rowDir = (endRow - startRow) == 0 ? 0 : (endRow - startRow) / abs(endRow - startRow);
        int colDir = (endCol - startCol) == 0 ? 0 : (endCol - startCol) / abs(endCol - startCol);

        int curRow = startRow + rowDir;
        int curCol = startCol + colDir;
        while (curRow != endRow || curCol != endCol) {
            if (grid[curRow][curCol] != nullptr) {
                return false; 
            }
            curRow += rowDir;
            curCol += colDir;
        }
        return true;
    }
    void setHasMoved(bool moved) { hasMoved = moved; }
    virtual ~pieces() {}
};
class pawn : public pieces {
public:
    pieces* grid[8][8];
    pawn() {}
    
    pawn(char name, char color) : pieces(name, color) {}
    
    bool isValidMove(int startrow, int startcol, int endrow, int endcol) override {
        int direction = (color == 'W') ? 1 : -1;
        if (startcol == endcol) {
            if (endrow - startrow == direction) {
                return true;
            }
            if (!hasMoved && endrow - startrow == 2 * direction) {
                return true;
            }
        }
       
        if (abs(startcol - endcol) == 1 && endrow - startrow == direction) {
            return true;
        }
        return false;
    }
};
class rook : public pieces {
public:
    rook() {}
    rook(char name, char color) : pieces(name, color) {}
    bool isValidMove(int startrow, int startcol, int endrow, int endcol) override {
        if (startrow == endrow || startcol == endcol) {
            if (isPathClear(startrow, startcol, endrow, endcol)) {
                return true;
            }
            return false;
        }
    }
};
class knight : public pieces {
public:
    knight() {}
    knight(char name, char color) : pieces(name, color) {}
    bool isValidMove(int startrow, int startcol, int endrow, int endcol) override {
        if (abs(startrow - endrow) == 2 && abs(startcol - endcol) == 1) {
            return true;
        }
        return false;
    }
};
class bishop : public pieces {
public:
    bishop() {}
    bishop(char name, char color) : pieces(name, color) {}
    bool isValidMove(int startrow, int startcol, int endrow, int endcol) override {
        if (abs(endrow - startrow) == abs(endcol - startcol)) {
                return true;
            }
        return false;
    }
};
class king : public pieces {
public:
    king() {}
    king(char name, char color) : pieces(name, color) {}
    bool isValidMove(int startrow, int startcol, int endrow, int endcol) override {
        if (abs(startrow - endrow) <= 1 && abs(startcol - endcol) <= 1) {
            return true;
        }
        return false;
    }
};
class queen : public pieces {
public:
    queen() {}
    rook r;
    bishop b;
    queen(char name, char color) : pieces(name, color) {}
    bool isValidMove(int startrow, int startcol, int endrow, int endcol) override {
        if (startrow == endrow || startcol == endcol || abs(endrow - startrow) == abs(endcol - startcol)) {
            return true;
        }
            return false;
    }
};



class Board {
public:
    pieces* grid[board_size][board_size]; 
public:
   
    Board() {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                grid[i][j] = nullptr;
            }
        }
    }

    
    ~Board() {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                delete grid[i][j];
            }
        }
    }

    
    void placePiece() {
        for (int i = 0; i < 8; i++) {
            grid[1][i] = new pawn('P', 'W');
            grid[6][i] = new pawn('P', 'B');
        }

        
        grid[0][0] = new rook('R', 'W');
        grid[0][7] = new rook('R', 'W');
        grid[7][0] = new rook('R', 'B');
        grid[7][7] = new rook('R', 'B');

        
        grid[0][1] = new knight('H', 'W');
        grid[0][6] = new knight('H', 'W');
        grid[7][1] = new knight('H', 'B');
        grid[7][6] = new knight('H', 'B');

        
        grid[0][2] = new bishop('B', 'W');
        grid[0][5] = new bishop('B', 'W');
        grid[7][2] = new bishop('B', 'B');
        grid[7][5] = new bishop('B', 'B');

      
        grid[0][3] = new queen('Q', 'W');
        grid[7][3] = new queen('Q', 'B');

        
        grid[0][4] = new king('K', 'W');
        grid[7][4] = new king('K', 'B');
    }

    
    bool isValidPosition(int row, int col) const {
        if (row >= 0 && row < 8 && col >= 0 && col < 8) {
            return true;
        }
        return false;
    }

    bool isPathClear(int startRow, int startCol, int endRow, int endCol) {
        int rowDir = (endRow - startRow) ? (endRow - startRow) / abs(endRow - startRow) : 0;
        int colDir = (endCol - startCol) ? (endCol - startCol) / abs(endCol - startCol) : 0;

        int currentRow = startRow + rowDir;
        int currentCol = startCol + colDir;

       
        while (currentRow != endRow || currentCol != endCol) {
            if (grid[currentRow][currentCol] != nullptr) {
                return false; 
            }
            currentRow += rowDir;
            currentCol += colDir;
        }
        return true;
    }
   
    pieces* getPiece(int x, int y) {
        return grid[x][y];
    }

    void setPiece(int x, int y, pieces* piece) {
        grid[x][y] = piece;
    }

    void printboard() const {
        cout << "\t\t\t\t\t\t    _____ _    _ ______  _____ _____ \n\t\t\t\t\t\t   / ____| |  | |  ____|/ ____/ ____| \n\t\t\t\t\t\t  | |    | |__| | |__  | (___| (___  \n\t\t\t\t\t\t  | |    |  __  |  __|  \\___  \\___ \\ \n\t\t\t\t\t\t  | |____| |  | | |____ ____) |___) | \n\t\t\t\t\t\t   \\_____|_|  |_|______|_____/_____/ \n" << endl;
        
        const int padding = 32; 
        string pad(padding, ' '); 

        cout << endl << pad << "         a       b       c      d        e       f        g      h" << endl;
        cout << pad << "    +-------+-------+-------+-------+-------+-------+-------+-------+" << endl;

        for (int i = 7; i >= 0; i--) {
            
            cout << pad << "    |";
            for (int j = 0; j < 8; j++) {
                string bg = (i + j) % 2 == 0 ? BOARD_BG : BOARD_BG_ALT;
                cout << bg << "       " << RESET << "|";
            }
            cout << endl;
            cout << pad << " " << i + 1 << "  |";
            for (int j = 0; j < 8; j++) {
                string bg = (i + j) % 2 == 0 ? BOARD_BG : BOARD_BG_ALT;
                cout << bg;

                if (grid[i][j]) {
                    string pieceColor = (grid[i][j]->getColor() == 'W') ? WHITE_PIECE : BLACK_PIECE;
                    cout << "   " << pieceColor << grid[i][j]->getName() << RESET << bg << "   ";
                }
                else {
                    cout << "       ";
                }
                cout << RESET << "|";
            }
            cout << " " << i + 1 << endl;

        
            cout << pad << "    |";
            for (int j = 0; j < 8; j++) {
                string bg = (i + j) % 2 == 0 ? BOARD_BG : BOARD_BG_ALT;
                cout << bg << "       " << RESET << "|";
            }
            cout << endl;

            cout << pad << "    +-------+-------+-------+-------+-------+-------+-------+-------+" << endl;
        }
        cout << pad << "         a       b       c      d        e       f        g      h" << endl;
    }
};

class bst_node{
public:
    char piece_key;
    char color;
    bst_node* left;
    bst_node* right;
public:
    bst_node(){}
    bst_node(char piece, char color)
    {
        this->piece_key = piece;
        this->color = color;
        left = NULL;
        right = NULL;
    }
};
class captured_pieces_bst {      
public:
    bst_node* root;
public:
    captured_pieces_bst()
    {
        this->root = NULL;
    }

    bool is_empty()
    {
        if (root == NULL)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    
    void insertion(bst_node* newnode) {
        if (root == NULL) {
            root = newnode;
        }
        else {
            bst_node* rptr = root;
            bst_node* bptr = NULL;
            while (rptr != NULL) {
                bptr = rptr;
                if (rptr->piece_key < newnode->piece_key ||
                    (rptr->piece_key == newnode->piece_key && rptr->color < newnode->color)) {
                    rptr = rptr->right;
                }
                else {
                    rptr = rptr->left;
                }
            }
            if (bptr->piece_key > newnode->piece_key ||
                (bptr->piece_key == newnode->piece_key && bptr->color > newnode->color)) {
                bptr->left = newnode;
            }
            else {
                bptr->right = newnode;
            }
        }
    }

    bool search(char piece_key, char color) {
        bst_node* rptr = root;
        while (rptr != NULL) {
            if (rptr->piece_key == piece_key && rptr->color == color) {
                return true; 
            }
            else if (rptr->piece_key < piece_key ||
                (rptr->piece_key == piece_key && rptr->color < color)) {
                rptr = rptr->right;
            }
            else {
                rptr = rptr->left;
            }
        }
        return false;
    }

    void inorder(bst_node* root)
    {
        if (root != NULL)
        {
         
            inorder(root->left);
            cout << " ";
            cout << root->piece_key;
            cout << " ";
            inorder(root->right);
        }
    }

    bst_node* findMax(bst_node* root)
    {
        if (root == nullptr)
            return nullptr;

        bst_node* rptr = root;
        bst_node* bptr = root;
        while (rptr != nullptr)
        {
            bptr = rptr;
            rptr = rptr->right;
        }
        return bptr;
    }

    bst_node* inorderPredessor(bst_node* root)
    {
        return findMax(root->left);
    }

    bst_node* getParent(int _key, bst_node* root)
    {
        if (root == nullptr) 
            return nullptr;

        if (_key < root->piece_key && root->left != nullptr)
        {
            if (root->left->piece_key == _key)
                return root;
            else
                return getParent(_key, root->left); 
        }

        if (_key > root->piece_key && root->right != nullptr)
        {
            if (root->right->piece_key == _key)
                return root;
            else
                return getParent(_key, root->right); 
        }

        return nullptr;
    }

    bool deletion(int _key)
    {
        bst_node* parent;
        bst_node* nodetoDelete;
        bool left = false;
        if (root == nullptr)
            return false;

        if (root->piece_key == _key) 
        {
            parent = nullptr;
            nodetoDelete = root;
        }
        else
        {
            parent = getParent(_key, this->root);
            if (parent == nullptr)
                return false;
            if (parent->left != nullptr && parent->left->piece_key == _key)
            {
                nodetoDelete = parent->left;
                left = true;
            }
            else
                nodetoDelete = parent->right;
        }

      
        if (nodetoDelete->left == nullptr && nodetoDelete->right == nullptr)
        {
            if (parent != nullptr)
            {
                if (left)
                    parent->left = nullptr;
                else
                    parent->right = nullptr;
            }
            else 
            {
                root = nullptr;
            }
            return true;
        }

      
        if (nodetoDelete->left != nullptr && nodetoDelete->right == nullptr)
        {
            nodetoDelete->piece_key = nodetoDelete->left->piece_key;
            nodetoDelete->right = nodetoDelete->left->right;
            nodetoDelete->left = nodetoDelete->left->left;
            return true;
        }
        if (nodetoDelete->left == nullptr && nodetoDelete->right != nullptr) 
        {
            nodetoDelete->piece_key = nodetoDelete->right->piece_key;
            nodetoDelete->left = nodetoDelete->right->left;
            nodetoDelete->right = nodetoDelete->right->right;
            return true;
        }


        if (nodetoDelete->left != nullptr && nodetoDelete->right != nullptr)
        {
            bst_node* predessor = inorderPredessor(nodetoDelete);
            deletion(predessor->piece_key);
            nodetoDelete->piece_key = predessor->piece_key;
            return true;
        }
    }

    void display_pieces_by_color(bst_node* root, char capturing_Color) {
        if (root == nullptr)
            return;
        display_pieces_by_color(root->left, capturing_Color);
        if (root->color == capturing_Color) {
            cout << root->color << root->piece_key << " ";
        }
        display_pieces_by_color(root->right, capturing_Color);
    }
};

class queue_node {
public:
    string turn;
    queue_node* next;
    queue_node(string turn) {
        this->turn = turn;
        this->next = NULL;
    }
};
class players_turn_queue {
public:
    queue_node* front;
    queue_node* rear;
    players_turn_queue()
    {
        this->front = NULL;
        this->rear = NULL;
    }
    bool is_empty()
    {
        if (front == NULL && rear == NULL)
        {
            return true;
        }
        else
            return false;
    }
    void insert_at_tail(queue_node* newnode)
    {
        if (is_empty()) {
            front = rear = newnode;
        }
        else {
            rear->next = newnode;
            rear = newnode;
        }
    }
    string next_turn() {
        if (!is_empty()) {
            front = front->next;
            return front->turn;
        }
    }

    void enqueue(string player) {
        queue_node* newnode = new queue_node(player);
        if (is_empty()) {
            front = rear = newnode;
        }
        else {
            rear->next = newnode;
            rear = newnode;
        }
    }

    string dequeue() {
        if (is_empty()) {
            return "None";
        }
        queue_node* temp = front;
        string player = temp->turn;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
        return player;
    }

    string getFront() {
        return front ? front->turn : "None";
    }

    void rotate() {
        if (!is_empty()) {
            string currentPlayer = dequeue();
            enqueue(currentPlayer);
        }
    }
};

class stack_node {
public:
    string source;
    string destination;
    stack_node* next;
    
    stack_node(string src, string des)
	 {
        this->source = src;
        this->destination = des;
        this->next = NULL;
    }
};
class prev_move_stack {
public:
    stack_node* headptr;
    prev_move_stack() {
        this->headptr = NULL;
    }
    bool is_empty() {
        if (headptr == NULL) {
            return true;
        }
        return false;
    }
    void push(stack_node* newnode) {
        newnode->next = headptr;
        headptr = newnode;
    }

    stack_node* pop() {
        if (!is_empty())
		 {
            stack_node* rptr = headptr;
            headptr = rptr->next;
            return rptr;
            delete rptr;
        }
        else {
            return nullptr;
        }
    }
};

class Game {
    private:
        
        Board b1;
        captured_pieces_bst tree;
        prev_move_stack s1;
        players_turn_queue q1;
    public:
        Game() {
            q1.enqueue("White");
            q1.enqueue("Black");
            resetGame();
        }
        void resetGame() {
        b1 = Board();
        s1 = prev_move_stack();
        q1 = players_turn_queue();
        q1.enqueue("White");
        q1.enqueue("Black");
        b1.placePiece();
    }

        void menu() {
            system("cls");
            cout << "\n\n\t\t\t\t    _____ _    _ ______  _____ _____ \n\t\t\t\t   / ____| |  | |  ____|/ ____/ ____| \n\t\t\t\t  | |    | |__| | |__  | (___| (___  \n\t\t\t\t  | |    |  __  |  __|  \\___  \\___ \\ \n\t\t\t\t  | |____| |  | | |____ ____) |___) | \n\t\t\t\t   \\_____|_|  |_|______|_____/_____/ \n" << endl;
            cout << "\n\t\t\t\t 1. New Game\n";
            cout << "\t\t\t\t 2. Exit\n";
        }

        void start() {
            string choice;
            while (true) {
                menu();
                cout << "Select an option (1-2): ";
                cin >> choice;

                if (choice == "1") {
                	resetGame();
                    startNewGame();
                }
                else if (choice == "2") {
                    break; 
                }
                else {
                    cout << "Invalid option. Please choose again." << endl;
                }
            }
        }

        void warning() {
            system("color 4");
            Sleep(300);
            system("color 7");
        }

        bool movePiece(string from, string to) {
           
            int startcol = from[0] - 'a';  
            int startrow = from[1] - '1';  
            int endcol = to[0] - 'a';
            int endrow = to[1] - '1';

            if (!b1.isValidPosition(startrow, startcol) || !b1.isValidPosition(endrow, endcol)) {
                cout << "Invalid position!" << endl;
                warning();
                return false;
            }

            
            pieces* src_piece = b1.grid[startrow][startcol];
            if (!src_piece) {
                cout << "No piece at source position!" << endl;
                warning();
                return false;
            }

           
            string curplayer = q1.getFront();
            if (src_piece->getColor() != curplayer[0]) {
                cout << "Invalid Move. Move piece of your color only!" << endl;
                warning();
                return false;
            }
           
            if (src_piece->getName() == 'K' && abs(startcol - endcol) > 1) {
                if (!castling()) {
                    return false;
                }
                return true; 
            }
            
            if (!src_piece->isValidMove(startrow, startcol, endrow, endcol)) {
                cout << "Invalid move for " << src_piece->getName() << "!" << endl;
                warning();
                return false;
            }

        
            pieces* des_piece = b1.getPiece(endrow, endcol);
            if (des_piece != nullptr && des_piece->getColor() != curplayer[0]) {
                tree.insertion(new bst_node(des_piece->getName(), des_piece->getColor()));
            }
            
            b1.grid[endrow][endcol] = src_piece;
            b1.grid[startrow][startcol] = nullptr;
            
            
            if (src_piece->getName() == 'P' && (endrow == 0 || endrow == 7)) {
                
                promote(startcol);
                return true;
            }

            return true;
        }

        bool castling() {
            
            string currentplayer = q1.getFront();
            char color = currentplayer[0];

            
            int row = (color == 'W') ? 0 : 7;
            pieces* king = b1.grid[row][4]; 

            if (!king || king->getName() != 'K') {
                cout << "King is missing at position (" << row << ", 4)!" << endl;
                return false;
            }

            if (king->getColor() != color) {
                cout << "The colors of king an player: " << king->getColor() << color << endl;
                cout << "It's not your king!" << endl;
                return false;
            }

        
            int dir_for_castling;
            cout << "Enter the direction for castling:(1-2)\n 1. Kingside\n 2. Queenside\n ";
            cin >> dir_for_castling;

            if (dir_for_castling == 1) {
                
                if (b1.grid[row][5] == nullptr && b1.grid[row][6] == nullptr) {
                    pieces* rook = b1.grid[row][7]; 
                    if (rook && rook->getName() == 'R' && rook->getColor() == color) {
                    
                        if (rook->getColor() == color && !rook->getHasMoved()) {
                            
                            b1.grid[row][6] = king;
                            b1.grid[row][5] = rook;
                            b1.grid[row][7] = nullptr; 
                            b1.grid[row][4] = nullptr; 
                            
                            king->setHasMoved(true);
                            rook->setHasMoved(true);
                            return true;
                        }
                    }
                }
            }
            else if (dir_for_castling == 2) { 
            
                if (b1.grid[row][3] == nullptr && b1.grid[row][2] == nullptr && b1.grid[row][1] == nullptr) {
                    pieces* rook = b1.grid[row][0]; 
                    if (rook && rook->getName() == 'R' && rook->getColor() == color) {
                        
                        if (rook->getColor() == color && !rook->getHasMoved()) {
                
                            b1.grid[row][2] = king;
                            b1.grid[row][3] = rook;
                            b1.grid[row][0] = nullptr; 
                            b1.grid[row][4] = nullptr; 
                    
                            king->setHasMoved(true);
                            rook->setHasMoved(true);
                            return true;
                        }
                    }
                }
            }
            cout << "Castling is not possible." << endl;
            return false;
        }

        bool promote(int startcol) {
           
            int choice;
            string currentplayer = q1.getFront();
            char color = currentplayer[0];
            int row = (color == 'W') ? 0 : 7;
            pieces* pawn = b1.grid[row][startcol];
            if (pawn && pawn->getName() == 'P' && pawn->getColor() == color) {
        
                cout << "Pawn promoted at (" << row << ", " << startcol << ")\n";
                cout << "In which piece you want to promote your pawn? (1-4) \n1. Rook\n2. Bishop\n3. Knight\n4. Queen\n";
                cin >> choice;

        
                while (choice < 1 || choice > 4) {
                    cout << "Invalid choice. Please select between 1 and 4:\n";
                    cin >> choice;
                }

                
                delete pawn;
                b1.grid[row][startcol] = nullptr;
        
                switch (choice) {
                case 1:
                    b1.grid[row][startcol] = new rook('R', color);
                    break;
                case 2:
                    b1.grid[row][startcol] = new bishop('B', color);
                    break;
                case 3:
                    b1.grid[row][startcol] = new knight('H', color);
                    break;
                case 4:
                    b1.grid[row][startcol] = new queen('Q', color);
                    break;
                }
                return true;
            }

            return false;
        }

        bool check() {
            string currentplayer = q1.getFront();
            char color = currentplayer[0];
            int kingRow = (color == 'W') ? 7 : 0;
            int kingCol = 4; 

            pieces* king = b1.grid[kingRow][kingCol];
            if (king == nullptr || king->getName() != 'K') {
                cout << "King is missing!" << endl;
                return false;
            }
        
            char opponentColor = (color == 'W') ? 'B' : 'W';
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    pieces* p = b1.grid[i][j];
                    if (p && p->getColor() == opponentColor && p->isValidMove(i, j, kingRow, kingCol)) {
                        return true; 
                    }
                }
            }
            return false; 
        }

        bool checkmate() {
            if (!check()) {
                return false; 
            }

    
            string currentplayer = q1.getFront();
            char color = currentplayer[0];

            
            int kingRow = (color == 'W') ? 7 : 0;
            int kingCol = 4;

        
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    pieces* p = b1.grid[i][j];
                    if (p && p->getColor() == color) {
                        
                        if (p->isValidMove(i, j, kingRow, kingCol)) {
                            return false; 
                        }
                    }
                }
            }

            return true; 
        }

        bool king_capture(char king_color) {
            if (tree.search('K', king_color)) {
                return true;
            }
            return false; 
        }

        bool stalemate() {
            string currentplayer = q1.getFront();
            char color = currentplayer[0];

    
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    pieces* p = b1.grid[i][j];
                    if (p && p->getColor() == color) {
            
                        for (int endRow = 0; endRow < 8; endRow++) {
                            for (int endCol = 0; endCol < 8; endCol++) {
                                if (p->isValidMove(i, j, endRow, endCol)) {
                                    return false; 
                                }
                            }
                        }
                    }
                }
            }
            return true; 
        }

    
        void startNewGame() {
            char endgame;
            string currentplayer, source_position, destination_position;
            stack_node* Previous_move;
            b1.placePiece();

            while (true) {
                system("cls");
                currentplayer = q1.getFront();
                b1.printboard();
                cout << "\nTO EXIT THE GAME PRESS (E) else press any key:";
                cin >> endgame;
                if (endgame == 'E' || endgame == 'e') {
                    menu();
                    break;
                }
                else {
                    cout << endl << "Player turn: " << currentplayer << endl;

                    Previous_move = s1.pop();
                    if (Previous_move == nullptr) {
                        cout << "No previous move\n";
                    }
                    else {
                        cout << "Previous move was from " << Previous_move->source << " to " << Previous_move->destination << endl;
                    }

                    cout << "White piece captures: ";
                    tree.display_pieces_by_color(tree.root, 'B');
                    cout << "\nBlack piece captures: ";
                    tree.display_pieces_by_color(tree.root, 'W');

                    cout << "\nEnter your source and destination move (row, column): ";
                    cin >> source_position >> destination_position;
                    s1.push(new stack_node(source_position, destination_position));

                
                    if (movePiece(source_position, destination_position)) {
                        q1.rotate();
                    }
                    else {
                        cout << "Invalid move. Try again." << endl;
                    }
                    if (check()) {
                        cout << "Check!" << endl;
                    }

                    if (checkmate()) {
                        cout << "Checkmate! " << currentplayer << " wins!" << endl;
                        menu();
                        break;  
                    }
                    if (king_capture(currentplayer[0] == 'W' ? 'B' : 'W')) {
                        cout << "King is captured " << currentplayer << " wins!" << endl;
                        menu();
                        break;
                    }

                    if (stalemate()) {
                        cout << "Stalemate! It's a draw." << endl;
                        menu();
                        break;  
                    }

                    Sleep(2000);  
                }
            }
        }
    };

int main() {
    Game game;
    game.start();
    return 0;
}