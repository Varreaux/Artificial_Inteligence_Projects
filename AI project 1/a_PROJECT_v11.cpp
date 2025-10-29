#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <array>
#include <cmath>
#include <chrono>
#include <thread>
#include <set>
#include <memory>

using namespace std;

// Class representing the world or grid
class World {
private:
    static const int row = 30;  // Number of rows in the grid
    static const int col = 50;  // Number of columns in the grid
    ifstream inFile;            // Input file stream

public:
    string filename;            // Name of the input file
    int arr[row][col];          // The grid representing the world
    int finalArr[row][col];     // The grid to store the final path
    int start[2];               // Start coordinates [x, y]
    int goal[2];                // Goal coordinates [x, y]
    int k;                      // Penalty constant for angle change

    // Constructor to initialize the world with penalty k
    World(int k) : k(k) {
        openInputFile(inFile);

        // Read start and goal positions from the input file
        for (int i = 0; i < 2; i++)
            inFile >> start[i];
        for (int i = 0; i < 2; i++)
            inFile >> goal[i];

        // Read the grid from the input file and initialize finalArr
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++){
                inFile >> arr[i][j];
                finalArr[i][j] = arr[i][j];  // Copy to finalArr
            }
        }
    }

    // Function to print the grid (for debugging purposes)
    void print() {
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++)
                cout << arr[i][j];
            cout << endl;
        }
        cout << endl << endl;
    }

    // Function to open the input file
    void openInputFile(ifstream& inFile) {
        cout << "Please give me name of file with extension (ex: Input1.txt):" << endl;
        cin >> filename;
        inFile.open(filename);
        while (!inFile) {
            cout << "Incorrect name -- pls confirm name and make sure it is in same directory" << endl;
            cin >> filename;
            inFile.clear();
            inFile.open(filename);
        }
    }

    // Function to close the input file
    void closeInFile() { inFile.close(); }

    // Function to mark a cell in arr as part of the path (value 4)
    void setCell(int x, int y) { arr[29 - y][x] = 4; }

    // Function to mark a cell in finalArr as part of the final path (value 4)
    void setCellFinal(int x, int y) { finalArr[29 - y][x] = 4; }

    // Function to get the value of a cell from arr
    int getCell(int x, int y) { return arr[29 - y][x]; }

};

// Class representing a cell or node in the search tree
class Cell {
public:
    int x, y;                   // Coordinates of the cell
    int action;                 // Action taken to get here (from parent)
    double g, h, f;             // Cost values: g = cost so far, h = heuristic, f = g + h
    int depth;                  // Depth of the cell in the search tree
    shared_ptr<Cell> parent;    // Pointer to the parent cell

    // Constructor for the start cell
    Cell(World& world) : parent(nullptr) {
        x = world.start[0];
        y = world.start[1];
        g = 0;
        h = calculateH(world);
        f = g + h;
        depth = 0;
        action = -1;  // No action for the starting cell
    }

    // Constructor for other cells
    Cell(World& world, shared_ptr<Cell> parent, int action, int x, int y) :
        parent(parent), action(action), x(x), y(y) {
        g = calculateG(world);              // Calculate g cost
        h = calculateH(world);              // Calculate heuristic h
        f = g + h;                          // Total cost f
        depth = parent->depth + 1;          // Increment depth
    }

    // Function to calculate the g value (cost so far)
    double calculateG(World& world) {
        double currentSteps = parent->g;
        double angleCost = 0;

        if (parent->action != -1) {
            // Define angles for each action
            int actionAngles[8] = { 0, 45, 90, 135, 180, 225, 270, 315 };
            int parentAngle = actionAngles[parent->action];
            int currentAngle = actionAngles[action];
            double degreeChange = abs(currentAngle - parentAngle);
            if (degreeChange > 180) degreeChange = 360 - degreeChange;
            // Calculate angle cost
            angleCost = world.k * (degreeChange / 180.0);
        }

        // Distance cost: 1 for straight moves, sqrt(2) for diagonal moves
        double newStep = (action % 2 == 0) ? 1 : sqrt(2);
        return currentSteps + newStep + angleCost;
    }

    // Function to calculate the h value (heuristic)
    double calculateH(World& world) {
        double dx = abs(x - world.goal[0]);
        double dy = abs(y - world.goal[1]);
        // Use Euclidean distance as the heuristic
        return sqrt(dx * dx + dy * dy);
    }
};

// Class implementing the A* pathfinding algorithm
class PathFinder {
public:

    vector<shared_ptr<Cell>> frontier;      // The priority queue (open list)
    vector<shared_ptr<Cell>> finalPath;     // The final path from start to goal
    set<pair<int, int>> closedSet;          // Set of visited positions (closed list)
    int finalDepth = 0;                     // Depth of the goal node
    int nodesGenerated = 1;                 // Number of nodes generated (starts at 1 for the root)

    // Function to perform the A* search
    vector<shared_ptr<Cell>> Search(World& world) {
        frontier.emplace_back(make_shared<Cell>(world));  // Place the root node in the frontier

        while (!frontier.empty()) {
            // Sort the frontier based on f value (lowest f at the end)
            sort(frontier.begin(), frontier.end(), [](const shared_ptr<Cell>& a, const shared_ptr<Cell>& b) {
                return a->f > b->f;
            });
            shared_ptr<Cell> cell = frontier.back();      // Get the node with lowest f
            frontier.pop_back();                          // Remove it from the frontier

            // Check if the cell has already been visited
            pair<int, int> cellPos(cell->x, cell->y);
            if (closedSet.find(cellPos) != closedSet.end()) {
                continue;  // Skip if already visited
            }
            closedSet.insert(cellPos);  // Mark the cell as visited

            // Update the cell in the grid
            if (world.getCell(cell->x, cell->y) != 2 && world.getCell(cell->x, cell->y) != 5) {
                world.setCell(cell->x, cell->y);  // Mark as part of the path
            }

            // Check if goal has been reached
            if (cell->x == world.goal[0] && cell->y == world.goal[1]) {
                finalDepth = cell->depth;            // Record the depth of the goal node
                shared_ptr<Cell> temp = cell;
                // Trace back the path from goal to start
                while (temp != nullptr) {
                    finalPath.push_back(temp);
                    temp = temp->parent;
                }
                reverse(finalPath.begin(), finalPath.end());  // Reverse to get path from start to goal
                return finalPath;
            }
            // Expand the current cell to generate successors
            Expand(cell, world);
        }

        cout << "No path found!" << endl;
        return vector<shared_ptr<Cell>>{};
    }

    // Function to expand a cell (generate successors)
    void Expand(shared_ptr<Cell> cell, World& world) {
        int action = 0;
        // Check and add neighboring cells in all 8 directions

        // Move East
        if (cell->x < 49) {
            if (world.getCell(cell->x + 1, cell->y) == 0 || world.getCell(cell->x + 1, cell->y) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x + 1, cell->y));
        }
        action++;

        // Move Northeast
        if (cell->x < 49 && cell->y < 29) {
            if (world.getCell(cell->x + 1, cell->y + 1) == 0 || world.getCell(cell->x + 1, cell->y + 1) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x + 1, cell->y + 1));
        }
        action++;

        // Move North
        if (cell->y < 29) {
            if (world.getCell(cell->x, cell->y + 1) == 0 || world.getCell(cell->x, cell->y + 1) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x, cell->y + 1));
        }
        action++;

        // Move Northwest
        if (cell->x > 0 && cell->y < 29) {
            if (world.getCell(cell->x - 1, cell->y + 1) == 0 || world.getCell(cell->x - 1, cell->y + 1) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x - 1, cell->y + 1));
        }
        action++;

        // Move West
        if (cell->x > 0) {
            if (world.getCell(cell->x - 1, cell->y) == 0 || world.getCell(cell->x - 1, cell->y) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x - 1, cell->y));
        }
        action++;

        // Move Southwest
        if (cell->x > 0 && cell->y > 0) {
            if (world.getCell(cell->x - 1, cell->y - 1) == 0 || world.getCell(cell->x - 1, cell->y - 1) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x - 1, cell->y - 1));
        }
        action++;

        // Move South
        if (cell->y > 0) {
            if (world.getCell(cell->x, cell->y - 1) == 0 || world.getCell(cell->x, cell->y - 1) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x, cell->y - 1));
        }
        action++;

        // Move Southeast
        if (cell->x < 49 && cell->y > 0) {
            if (world.getCell(cell->x + 1, cell->y - 1) == 0 || world.getCell(cell->x + 1, cell->y - 1) == 5)
                frontier.emplace_back(make_shared<Cell>(world, cell, action, cell->x + 1, cell->y - 1));
        }
    }

};

int main() {

    int k;
    cout << "Please give me k value: ";
    cin >> k;
    World world(k);                          // Create the world with the given k
    PathFinder path;                         // Create a PathFinder object
    vector<shared_ptr<Cell>> solution = path.Search(world);  // Perform A* search

    world.closeInFile();                     // Close the input file
    ofstream outFile;

    outFile.open("Output_k"+to_string(k)+"__"+world.filename);   // Open the output file
    outFile << path.finalDepth << endl;          // Write the final depth

    set<pair<int, int>> uniquePositions = path.closedSet;
    for (const auto& cell : path.frontier)
        uniquePositions.insert({ cell->x, cell->y });
    path.nodesGenerated = uniquePositions.size();  
    outFile << path.nodesGenerated << endl;        

    if (solution.empty()) {                        // Check if no solution was found
        outFile << "No path found!";               // Write message to output file
        outFile.close();
        return 0;
    } else {
        // Write the sequence of actions to the output file
        for (const auto& cell : solution) {
            if (cell->action == -1) continue;      // Skip the start cell
            outFile << cell->action << " ";
        }
        outFile << endl;

        // Write the f values of the cells along the path
        for (const auto& cell : solution) {
            outFile << cell->f << " ";
            if (cell->action == -1) continue;      // Skip the start cell
            if (cell->x == world.goal[0] && cell->y == world.goal[1]) continue;  // Skip the goal cell
            world.setCellFinal(cell->x, cell->y);  // Mark the path on finalArr
        }
        outFile << endl;

        // Write the final grid to the output file
        for (int i = 0; i < 30; i++) {
            for (int j = 0; j < 50; j++)
                outFile << world.finalArr[i][j] << " ";
            outFile << endl;
        }
    }
    outFile.close();
    cout << "DONE - please check the output file." << endl;

    return 0;
}
