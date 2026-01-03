#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <graphics.h> // Include the graphics library
using namespace std;

const int maxWindowX = 800; // Window width
const int maxWindowY = 600; // Window height

struct point {
    double x, y;
    bool operator==(const point& other) const {
        return x == other.x && y == other.y;
    }
    bool operator!=(const point& other) const {
    return !(*this == other);
}

};

struct block {
    point topLeft, bottomRight;

    bool intersectsLine(point p1, point p2) const {
        return !(p2.x < topLeft.x || p1.x > bottomRight.x ||
                 p2.y < topLeft.y || p1.y > bottomRight.y);
    }

    bool isInside(point p) const {
        return p.x >= topLeft.x && p.x <= bottomRight.x &&
               p.y >= topLeft.y && p.y <= bottomRight.y;
    }
};
struct Node {
        point p;
        int g, h;
        point parent;
        bool operator<(const Node& other) const {
            return g + h > other.g + other.h; // Min-heap priority
        }
    };

bool visited[maxWindowX][maxWindowY];

// Heuristic function for A*
int heuristic(point a, point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

// A* Pathfinding
bool aStarPath(point start, point end, vector<pair<point, point> >& path, vector<block>& blocks) {
    memset(visited, false, sizeof(visited));

    

    priority_queue<Node> pq;
    pq.push({start, 0, heuristic(start, end), {-1, -1}});

    vector<vector<point> > parent(maxWindowX, vector<point>(maxWindowY, {-1, -1}));
    visited[(int)start.x][(int)start.y] = true;

    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();

        if (current.p == end) {
            // Trace back the path
            point trace = end;
            while (trace.x != -1 && trace.y != -1) {
                point parentPoint = parent[trace.x][trace.y];
                if (parentPoint.x != -1) {
                    path.push_back({parentPoint, trace});
                }
                trace = parentPoint;
            }
            reverse(path.begin(), path.end());
            return true;
        }

        for (int i = 0; i < 4; i++) {
            int nx = current.p.x + dx[i];
            int ny = current.p.y + dy[i];

            if (nx >= 0 && nx < maxWindowX && ny >= 0 && ny < maxWindowY && !visited[nx][ny]) {
                bool intersectsBlock = false;
                for (size_t j = 0; j < blocks.size(); j++) {
                    if (blocks[j].isInside({nx, ny})) {
                        intersectsBlock = true;
                        break;
                    }
                }

                if (!intersectsBlock) {
                    visited[nx][ny] = true;
                    parent[nx][ny] = current.p;
                    pq.push({{nx, ny}, current.g + 1, heuristic({nx, ny}, end), current.p});
                }
            }
        }
    }

    return false;
}

// Bézier curve helper function
point bezierPoint(point p0, point p1, point p2, double t) {
    double u = 1 - t;
    double tt = t * t;
    double uu = u * u;

    point result;
    result.x = uu * p0.x + 2 * u * t * p1.x + tt * p2.x;
    result.y = uu * p0.y + 2 * u * t * p1.y + tt * p2.y;

    return result;
}

void refinePath(vector<pair<point, point> >& path) {
    // Refine the path by adding intermediate points to reduce sharp angles
    vector<pair<point, point> > refinedPath;
    refinedPath.push_back(path[0]);

    for (size_t i = 1; i < path.size(); i++) {
        point prev = path[i - 1].second;
        point current = path[i].first;
        point next = path[i].second;

        point mid1 = {(prev.x + current.x) / 2, (prev.y + current.y) / 2};
        point mid2 = {(current.x + next.x) / 2, (current.y + next.y) / 2};

        refinedPath.push_back({prev, mid1});
        refinedPath.push_back({mid1, mid2});
        refinedPath.push_back({mid2, next});
    }

    path = refinedPath;
}

void smoothWithEnhancedBezier(vector<pair<point, point> >& path, vector<pair<point, point> >& smoothedPath, vector<block>& blocks) {
    if (path.size() < 3) {
        smoothedPath = path; // Not enough points for smoothing
        return;
    }

    refinePath(path); // Refine path before applying Bézier smoothing

    smoothedPath.push_back(path[0]); // Keep the start point

    for (size_t i = 1; i < path.size() - 1; i++) {
        point p0 = path[i - 1].second;
        point p1 = path[i].first;
        point p2 = path[i].second;

        // Adjust control point based on distance and angle
        double controlScale = 0.5; // Controls the distance of the curve
        point controlPoint = {(p0.x + p2.x) / 2, (p0.y + p2.y) / 2};

        // Generate Bézier curve points
        for (double t = 0; t <= 1.0; t += 0.02) { // Smaller step size for finer resolution
            point bezier = bezierPoint(p0, controlPoint, p2, t);

            // Ensure the point does not intersect any block
            bool intersects = false;
            for (size_t j = 0; j < blocks.size(); j++) {
                if (blocks[j].isInside(bezier)) {
                    intersects = true;
                    break;
                }
            }

            if (!intersects) {
                if (smoothedPath.empty() || smoothedPath.back().second != bezier) {
                    smoothedPath.push_back({smoothedPath.back().second, bezier});
                }
            }
        }
    }

    smoothedPath.push_back(path.back()); // Keep the end point
}



void drawBlocks(const vector<block>& blocks) {
    for (size_t i = 0; i < blocks.size(); i++) {
        rectangle(blocks[i].topLeft.x, blocks[i].topLeft.y, blocks[i].bottomRight.x, blocks[i].bottomRight.y);
    }
}

void drawPath(const vector<pair<point, point> >& path, int color) {
    setcolor(color);
    for (size_t i = 0; i < path.size(); i++) {
        line(path[i].first.x, path[i].first.y, path[i].second.x, path[i].second.y);
    }
}

int main() {
    initwindow(800,800);

    point start = {50, 50};
    point end = {750, 550};

    vector<block> blocks;
    blocks.push_back({{300, 300}, {400, 400}});
    blocks.push_back({{500, 100}, {600, 200}});
    blocks.push_back({{100, 450}, {200, 550}});

    vector<pair<point, point> > path;

    if (aStarPath(start, end, path, blocks)) {
        vector<pair<point, point> > smoothedPath;
        smoothWithEnhancedBezier(path, smoothedPath, blocks);

        // Draw blocks, original path, and smoothed path
        cleardevice();
        drawBlocks(blocks);
        drawPath(path, RED);
        drawPath(smoothedPath, GREEN);

        cout << "Path drawn successfully." << endl;
        getch(); // Wait for a key press
    } else {
        cout << "No path found." << endl;
    }

    closegraph();
    return 0;
}

