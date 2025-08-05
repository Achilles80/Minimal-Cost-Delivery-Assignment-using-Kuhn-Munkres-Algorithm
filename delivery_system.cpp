#include <bits/stdc++.h>

using namespace std;
#define INF1 INT_MAX
const int INF = numeric_limits<int>::max();

// Graph structure using adjacency list
unordered_map<string, vector<pair<string, int>>> graph;

// Function to add edges to the graph
void addEdge(string u, string v, int weight) {
    graph[u].push_back({v, weight});
    graph[v].push_back({u, weight});
}

// Dijkstra’s Algorithm to compute shortest path
int shortestPath(const string& src, 
    const string& dest,
    const unordered_map<std::string, vector<pair<string, int>>>& graph) {

std::priority_queue<pair<int, string>, 
vector<std::pair<int, string>>, 
greater<pair<int, string>>> pq;

std::unordered_map<string, int> dist;
std::unordered_map<string, string> parent;

for (const auto& node : graph) {
dist[node.first] = numeric_limits<int>::max();
}

dist[src] = 0;
pq.push({0, src});
parent[src] = src;

while (!pq.empty()) {
int wt = pq.top().first;
std::string node = pq.top().second;
pq.pop();

if (node == dest) {
break;
}

if (graph.find(node) == graph.end()) {
continue;
}

for (const auto& edge : graph.at(node)) {
string v = edge.first;
int edgeW = edge.second;

if (dist[node] + edgeW < dist[v]) {
dist[v] = dist[node] + edgeW;
parent[v] = node;
pq.push({dist[v], v});
}
}
}

for (auto& pair : dist) {
if (pair.second == numeric_limits<int>::max()) {
pair.second = -1;
}
}
return dist[dest];
}

// Step 1: Row Reduction
void reduceRows(vector<vector<int>> &costMatrix, int size) {
    for (int i = 0; i < size; i++) {
        int rowMin = *min_element(costMatrix[i].begin(), costMatrix[i].end());
        for (int j = 0; j < size; j++)
            costMatrix[i][j] -= rowMin;
    }
}

// Step 2: Column Reduction
void reduceCols(vector<vector<int>> &costMatrix, int size) {
    for (int j = 0; j < size; j++) {
        int colMin = INF1;
        for (int i = 0; i < size; i++)
            colMin = min(colMin, costMatrix[i][j]);
        for (int i = 0; i < size; i++)
            costMatrix[i][j] -= colMin;
    }
}

// Step 3: Cover all zeroes with a minimum number of lines
int findMinimumCoverLines(vector<vector<int>> &costMatrix, int size, vector<int> &rowCover, vector<int> &colCover) {

    vector<int> starInRow(size, -1);
    vector<int> starInCol(size, -1);
    
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (costMatrix[i][j]==0 && starInRow[i] == -1 && starInCol[j] == -1) {
                starInRow[i] = j;
                starInCol[j] = i;
            }
        }
    }
    
    fill(colCover.begin(), colCover.end(), 0);
    fill(rowCover.begin(), rowCover.end(), 0);
    
    for (int j = 0; j < size; j++) {
        if (starInCol[j] != -1) {
            colCover[j] = 1;
        }
    }
    
    int coverCount = 0;
    
    bool done = false;
    vector<int> primeInRow(size, -1);
    
    while (!done) {
        int i = -1, j = -1;
        for (int row = 0; row < size; row++) {
            if (rowCover[row] == 0) {
                for (int col = 0; col < size; col++) {
                    if (colCover[col] == 0 && costMatrix[row][col]==0) {
                        i = row;
                        j = col;
                        break;
                    }
                }
                if (i != -1) break;
            }
        }
        
        if (i == -1) {
            done = true;
            continue;
        }
        
        primeInRow[i] = j;
        
        if (starInRow[i] == -1) {
            int r = i, c = j;
            vector<pair<int, int>> path;
            path.push_back({r, c});
            
            while (true) {
                int starRow = starInCol[c];
                if (starRow == -1) break;
                
                r = starRow;
                c = starInRow[r];
                path.push_back({r, c});
                
                c = primeInRow[r];
                path.push_back({r, c});
            }
            
           
            for (auto &p : path) {
                int r = p.first, c = p.second;
                if (starInRow[r] == c) {
                    starInRow[r] = -1;
                    starInCol[c] = -1;
                } else {
                    starInRow[r] = c;
                    starInCol[c] = r;
                }
            }
            
            fill(rowCover.begin(), rowCover.end(), 0);
            fill(colCover.begin(), colCover.end(), 0);
            fill(primeInRow.begin(), primeInRow.end(), -1);
            
    
            for (int col = 0; col < size; col++) {
                if (starInCol[col] != -1) {
                    colCover[col] = 1;
                }
            }
        } 
        else {
            int starCol = starInRow[i];
            rowCover[i] = 1;
            colCover[starCol] = 0;
        }
    }
    
    // Count the number of covered lines
    for (int i = 0; i < size; i++) {
        coverCount += rowCover[i] + colCover[i];
    }
    
    return coverCount;
}
// Step 4: Adjust the matrix if the number of lines < size
void adjustMatrix(vector<vector<int>> &costMatrix, int size, vector<int> &rowCover, vector<int> &colCover) {
    int minUncovered = INF1;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (!rowCover[i] && !colCover[j]) {
                minUncovered = min(minUncovered, costMatrix[i][j]);
            }
        }
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (!rowCover[i] && !colCover[j]) 
                costMatrix[i][j] -= minUncovered;
            if (rowCover[i] && colCover[j]) 
                costMatrix[i][j] += minUncovered;
        }
    }
}

// Step 5: Find Optimal Assignment using Alternating Paths (Hungarian Matching)
bool findMatching(int u, vector<vector<int>> &costMatrix, int size, vector<int> &rowMatch, vector<int> &colMatch, vector<bool> &visited) {
    for (int v = 0; v < size; v++) {
        if (costMatrix[u][v] == 0 && !visited[v]) {
            visited[v] = true;
            if (colMatch[v] == -1 || findMatching(colMatch[v], costMatrix, size, rowMatch, colMatch, visited)) {
                rowMatch[u] = v;
                colMatch[v] = u;
                return true;
            }
        }
    }
    return false;
}
// Hungarian Algorithm
vector<int> hungarianAlgorithm(vector<vector<int>> &costMatrix, int size) {
    reduceRows(costMatrix, size);
    reduceCols(costMatrix, size);

    vector<int> rowCover(size, 0), colCover(size, 0);
    while (findMinimumCoverLines(costMatrix, size, rowCover, colCover) < size) {
        adjustMatrix(costMatrix, size, rowCover, colCover);
    }

    vector<int> rowMatch(size, -1), colMatch(size, -1);
    for (int i = 0; i < size; i++) {
        vector<bool> visited(size, false);
        findMatching(i, costMatrix, size, rowMatch, colMatch, visited);
    }

    return rowMatch;
}

int main() {
    // Step 1: Create the Graph
    addEdge("A", "B", 5); addEdge("A", "C", 10);
    addEdge("B", "C", 3); addEdge("B", "D", 8);
    addEdge("C", "D", 2); addEdge("C", "E", 4);
    addEdge("D", "E", 6); addEdge("D", "F", 7);
    addEdge("E", "F", 3);

    // Step 2: Define Delivery Personnel and Locations
    vector<string> deliveryMen;
    unordered_map<string, string> deliveryLocations;

    int numDrivers;
    cout << "Enter the number of delivery drivers: ";
    cin >> numDrivers;

    for (int i = 0; i < numDrivers; i++) {
        string location;
        string driverID = "D" + to_string(i + 1); 

        cout << "Enter current location of " << driverID << ": ";
        cin >> location;

        deliveryMen.push_back(driverID);
        deliveryLocations[driverID] = location;
    }

    

    // Step 3: Take User Input for Orders
    int numOrders;
    cout << "Enter number of orders: ";
    cin >> numOrders;

    vector<tuple<string, string, int>> orders;
    for (int i = 0; i < numOrders; i++) {
        string pickup, drop;
        int prepTime;
        cout << "Enter pickup location for order O" << i + 1 << ": ";
        cin >> pickup;
        cout << "Enter drop location for order O" << i + 1 << ": ";
        cin >> drop;
        cout << "Enter preparation time (minutes) for order O" << i + 1 << ": ";
        cin >> prepTime;
        orders.push_back({pickup, drop, prepTime});
    }

    // Step 4: Compute Cost Matrix
    int n = deliveryMen.size(), m = orders.size();
    int size = max(n, m);
    vector<vector<int>> costMatrix(size, vector<int>(size, 1e9));

    int threshold = 10;

    for (int i = 0; i < n; i++) {
        string dman = deliveryMen[i];
        string dLocation = deliveryLocations[dman];

        for (int j = 0; j < m; j++) {
            string pickup = get<0>(orders[j]);
            string drop = get<1>(orders[j]);
            int prepTime = get<2>(orders[j]);

            int travelToPickup = shortestPath(dLocation, pickup,graph);
            int travelToDrop = shortestPath(pickup, drop,graph);
            int waitingTime = abs(prepTime - travelToPickup);
            cout << "Travel to Pickup: "<< "D"<<i+1 << " O"<< j+1 << " " << travelToPickup << endl;
            cout << "Waiting Time: " << "D" <<i+1 << " O"<< j+1 << " " << waitingTime << endl;
            cout << "Travel to Drop: " << "D"<<i+1 << " O"<< j+1 << " " << travelToDrop << endl;


            int totalCost = travelToPickup + waitingTime + travelToDrop;
            costMatrix[i][j] = totalCost;
        }
    }

    // Step 5: Solve Assignment Problem using Hungarian Algorithm
    cout << '\n';
    cout<< "Cost Matrix\n";
    for(int i=0;i<size;i++){
        for(int j=0;j<size;j++){
            cout<<costMatrix[i][j]<<" ";
        }
        cout<<endl;
    }
    vector<int> assignment = hungarianAlgorithm(costMatrix, size);

    // Step 6: Print Optimal Assignments
    cout << "\nOptimal Assignments:\n";
    for (int i = 0; i < n; i++) {
        if (assignment[i] != -1 && assignment[i] < m && costMatrix[i][assignment[i]] != INF) {
            cout << deliveryMen[i] << " -> O" << assignment[i] + 1 << endl;
        }
        
    }
    for(int i=0;i<m;i++){
        bool check = true;
        for(int j=0;j<n;j++){
            if ((i)!=assignment[j]){
                continue;
            }

            else{
                check= false;
            }
        }

        if(check){
            cout << "O" << i+1 << " was not assigned due to shortage of drivers\n";
        }
    }

    return 0;
}
