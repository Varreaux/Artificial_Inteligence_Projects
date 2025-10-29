#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

string filename;
ifstream inFile;
vector<vector<int>> board(9, vector<int>(9));
vector<vector<int>> rowConstraints(9, vector<int>(8));
vector<vector<int>> colConstraints(8, vector<int>(9));
vector<vector<vector<int>>> domains(9, vector<vector<int>>(9, vector<int>()));


void openInputFile() {      //function to open the input file
    cout << "Please give me name of file with extension (ex: Input1.txt):" << endl;
    cin >> filename;
    inFile.open(filename);
    while (!inFile) {       //error handling: will keep looping till you get the name right
        cout << "Incorrect name -- pls confirm name and make sure it is in same directory" << endl;
        cin >> filename;
        inFile.clear();
        inFile.open(filename);
    }
}

void createBoard(ifstream& inFile, vector<vector<int>>& board){
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++){
                inFile >> board[i][j];  //fill the board
            }
        }
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 8; j++){
                inFile >> rowConstraints[i][j];     //add row constraints
            }
        }
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 9; j++){
                inFile >> colConstraints[i][j];     //add col constraints
            }
        }
}

bool isComplete(){      //check to see if all cells have been assigned
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) return false;
        }
    }
    return true;
}

bool isValueConsistent(int row, int col, int val) { //make sure the chosen val works given the rules.
    
    for (int j = 0; j < 9; j++)if (board[row][j] == val) return false; //no same val in row
    for (int i = 0; i < 9; i++)if (board[i][col] == val) return false; //col

    int innerGridRow = (row / 3) * 3, innerGridCol = (col / 3) * 3;
    for (int i = innerGridRow; i < innerGridRow + 3; i++) {
        for (int j = innerGridCol; j < innerGridCol + 3; j++)
            if (board[i][j] == val) return false; //check inner block for same val
    }

    // consistency of Kropki -- ROW
    if(col!=8 && rowConstraints[row][col]==2 && board[row][col+1]!=0){      //if black dot with the cell after it
        if(val*2!=board[row][col+1] && val!=board[row][col+1]*2)return false;
    }
    if(col!=0 && rowConstraints[row][col-1]==2 && board[row][col-1]!=0){    //if black dot with the cell before it
        if(val*2!=board[row][col-1] && val!=board[row][col-1]*2)return false;
    }
    if(col!=8 && rowConstraints[row][col]==1 && board[row][col+1]!=0){      //if white dot with the cell after it
        if(val+1!=board[row][col+1] && val-1!=board[row][col+1])return false;
    }
    if(col!=0 && rowConstraints[row][col-1]==1 && board[row][col-1]!=0){    //if white dot with the cell before it
        if(val+1!=board[row][col-1] && val-1!=board[row][col-1])return false;
    }
    
    // consistency of Kropki -- COL
    if(row!=8 && colConstraints[row][col]==2 && board[row+1][col]!=0){      //if black dot with the cell after it
        if(val*2!=board[row+1][col] && val!=board[row+1][col]*2)return false;
    }
    if(row!=0 && colConstraints[row-1][col]==2 && board[row-1][col]!=0){    //if black dot with the cell before it
        if(val*2!=board[row-1][col] && val!=board[row-1][col]*2)return false;
    }
    if(row!=8 && colConstraints[row][col]==1 && board[row+1][col]!=0){      //if white dot with the cell after it
        if(val+1!=board[row+1][col] && val-1!=board[row+1][col])return false;
    }
    if(row!=0 && colConstraints[row-1][col]==1 && board[row-1][col]!=0){    //if white dot with the cell before it
        if(val+1!=board[row-1][col] && val-1!=board[row-1][col])return false;
    }

    return true;
}


vector<int> getDomain(int row, int col) {   //gets the possible values in the domain of the cell
    vector<int> domain;
    for (int i = 1; i <= 9; i++) {
        if (isValueConsistent(row, col, i)) domain.push_back(i); //if the value is consistent then add to domain
    }
    return domain;
}

void getAllDomains() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                domains[i][j] = getDomain(i, j); // Calculate possible values
            }
        }
    }
}



int CountOfUnassignedNeighbors(int row, int col) { //num of empty neighbors in row/col/innergrid
    int unassignedNeighbors = 0;
    for (int i = 0; i < 9; i++) if (i != row && board[i][col] == 0) unassignedNeighbors++; //check col
    for (int j = 0; j < 9; j++)if (j != col && board[row][j] == 0) unassignedNeighbors++; //check row
    
    int innerGridRow = (row / 3) * 3, innerGridCol = (col / 3) * 3;
    for (int i = innerGridRow; i < innerGridRow + 3; i++) {
        for (int j = innerGridCol; j < innerGridCol + 3; j++) {
            //to avoid double counting avoid row and col again --> (i != row && j != col))
            if ((board[i][j] == 0 && (i != row && j != col))) unassignedNeighbors++;
        }
    }
    return unassignedNeighbors;
}


vector<int> selectUnassignedVariable() { //select next cell based on heuristics (mrv & degree)
    int minMRV = 10; // more than max domain size
    vector<pair<int,int>> cellsMinMRV;

    for (int i = 0; i < 9; i++) {       //starting with MRV
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                vector<int> domain = getDomain(i, j);
                if ((int)domain.size() < minMRV) {
                    minMRV = (int)domain.size();
                    cellsMinMRV = {make_pair(i, j)};
                    cellsMinMRV.push_back(make_pair(i, j));
                }
                else if ((int)domain.size() == minMRV) {
                     cellsMinMRV.push_back(make_pair(i, j));
                }
            }
        }
    }

    vector<int> finalRowCol;
    if((int)cellsMinMRV.size()>1){       //more than one cell with lowest MRV -- Applying degree heuristic
        int maxDegree = -1;
        for(auto cell : cellsMinMRV){
            int degree = CountOfUnassignedNeighbors(cell.first, cell.second);
            if (degree > maxDegree) {
                finalRowCol = {cell.first, cell.second};
                maxDegree = degree;
            }
        }
    }
    else{
        finalRowCol = {cellsMinMRV[0].first,cellsMinMRV[0].second};
    }

    return finalRowCol;
}

bool inference(int row, int col, int val) {
    for (int j = 0; j < 9; j++) {   //deletes the val from domain of other cell in ROW
        if (board[row][j] == 0) {   //if a domain ends up empty then this is not a viable assignment
            domains[row][j].erase(remove(domains[row][j].begin(), domains[row][j].end(), val), domains[row][j].end());
            if (domains[row][j].empty()) return false;
        }
    }

    for (int i = 0; i < 9; i++) {   //deletes the val from domain of other cell in COL
        if (board[i][col] == 0) {
            domains[i][col].erase(remove(domains[i][col].begin(), domains[i][col].end(), val), domains[i][col].end());
            if (domains[i][col].empty()) return false;
        }
    }

    int innerGridRow = (row / 3) * 3, innerGridCol = (col / 3) * 3;     //deletes the val from domain of other cell in INNER GRID
    for (int i = innerGridRow; i < innerGridRow + 3; i++) {
        for (int j = innerGridCol; j < innerGridCol + 3; j++){
            if (board[i][j] == 0 && (i != row && j != col)){
                domains[i][j].erase(remove(domains[i][j].begin(), domains[i][j].end(), val), domains[i][j].end());
                if (domains[i][j].empty()) return false;
            }
        }
    }

    return true;
}



bool backtrack() {      //backtrack algo to solve sudoku
    
    if (isComplete()) return true;  // is sudoku done?
    
    vector<int> unassignedCell = selectUnassignedVariable();    //select unassigne cell using heuristics
    int row = unassignedCell[0], col = unassignedCell[1];


    for (int val : domains[row][col]) {        //try every value for that cell from 1 to 9
        if (isValueConsistent(row, col, val)) {
            board[row][col] = val;
            
            vector<vector<vector<int>>> oldDomains = domains; // Save current domains
            if (inference(row, col, val)) {     //forward checking to make sure assingment is future proof
                if (backtrack()) return true;   //will only return true when all cells are filled
            }
            domains = oldDomains;   //in case forward checking or normal assingment fails - need to revert to prior domains
            board[row][col] = 0;    //assingnment no good -- resets previous cell to 0
        }
    }
    return false;       
}


void createOutputFile() {       //function to generate the output file
    ofstream outFile;
    outFile.open("Output_for_" + filename);
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++){
            outFile << board[i][j] << " ";
        }
        outFile << endl;
    }
}

int main () {
    openInputFile();
    createBoard(inFile,board);
    getAllDomains();
    if (!backtrack())cout << "Puzzel is not solvable...\nNo output file can be generated." << endl;
    else {
        inFile.close();
        cout << "Puzzel solved. Please look at output file." << endl;
        createOutputFile();
    }
    return 0;
}
