#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;

struct Node {
    int x, y;
    int g, h, f;

    Node(int x, int y, int g, int h) {
        this->x = x;
        this->y = y;
        this->g = g;
        this->h = h;
        this->f = g + h;
    }
};

struct Compare {
    bool operator()(Node a, Node b) {
        return a.f > b.f;
    }
};

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

int main() {

    vector<vector<int>> maze = {
        {0,0,0,0},
        {1,1,0,1},
        {0,0,0,0},
        {0,1,1,0}
    };

    int rows = maze.size();
    int cols = maze[0].size();

    priority_queue<Node, vector<Node>, Compare> pq;

    pq.push(Node(0,0,0,heuristic(0,0,3,3)));

    while(!pq.empty()) {

        Node curr = pq.top();
        pq.pop();

        cout << "Visited: " << curr.x << "," << curr.y << endl;

        if(curr.x == 3 && curr.y == 3) {
            cout << "Goal Reached" << endl;
            break;
        }

        int dx[] = {-1,1,0,0};
        int dy[] = {0,0,-1,1};

        for(int i=0;i<4;i++) {

            int nx = curr.x + dx[i];
            int ny = curr.y + dy[i];

            if(nx>=0 && ny>=0 && nx<rows && ny<cols && maze[nx][ny]==0) {

                int g = curr.g + 1;
                int h = heuristic(nx,ny,3,3);

                pq.push(Node(nx,ny,g,h));
            }
        }
    }

    return 0;
}