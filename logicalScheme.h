#include <vector>
#include "block.h"
#include <queue>
#include <algorithm>
#include <map>

const extern int maxWindowX = 1000,maxWindowY = 800;
const int Nmax = 100;
using namespace std;
bool visited[maxWindowX][maxWindowY];

class logicalScheme{
	
	vector<pair<int,pair<int,int> > > *adjacencyList; // prima pozitie este id bloc unde se duce, dupa id-urile conexiunilor
	
	vector<pair<pair<point,point>,vector<pair<point,point> > > > connectionPointsDrawCoordinates;
public:
	int numberOfBlocks = 0;
	vector<block> blocks;
	map<int,int> ifCycle;
	map<int,int> exceptedIds;
	void addNewBlock(block newBlock){
		numberOfBlocks++; 
		blocks.push_back(newBlock);
	}
	void addNewConnection(int idFirstBlock,int idSecondBlock,int idFirstCnntn,int idSecondCnntn){
		if(exceptedIds[idFirstBlock] || exceptedIds[idSecondBlock]) return;
		adjacencyList[idFirstBlock].push_back({idSecondBlock,{idFirstCnntn,idSecondCnntn}});
	}
	void updateNumOfBlocks(int newNumber){
		numberOfBlocks = newNumber;
	}
	void createAdjList(vector<pair<pair<int,int>,pair<int,int> > > &connections){
		adjacencyList=NULL;
		adjacencyList=new vector<pair<int,pair<int,int> > >[numberOfBlocks];
		for(int i = 0;i<connections.size();i++){
			addNewConnection(connections[i].first.first,connections[i].first.second,connections[i].second.first,connections[i].second.second);
		}
	}
	void createVisibleConnection(block& b1,block&b2,vector<block>& blocks,int indexFirstConnection, int indexSecondConnection){
		if(exceptedIds[b1.getId()] || exceptedIds[b2.getId()]) return;
		point start,end;
		vector<vector<point> > parent;
		
		start = b1.getiThCenter(indexFirstConnection);;
		end =b2.getiThCenter(indexSecondConnection);
		vector<pair<point,point> > puncte;
		bool path = bfsPath(start,end,puncte,blocks,b1.getId(),b2.getId(),indexFirstConnection,indexSecondConnection);
		connectionPointsDrawCoordinates.push_back({{start,end},puncte});
		drawPath(puncte);

		if(!path) cout<<"Nu a fost gasita nici o cale :(\n";
	}

	

	
	bool bfsPath(point start, point end, vector<pair<point, point> >& puncte, vector<block>& blocks,int idB1,int idB2,int idC1,int idC2) {

    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    vector<vector<point> > parent(maxWindowX, vector<point>(maxWindowY, {-1, -1})); 
    memset(visited, false, sizeof(visited)); 
	
	int padding = 2; 

    
    for (size_t i = 0; i < connectionPointsDrawCoordinates.size(); ++i) {
        pair<point, point> startEnd = connectionPointsDrawCoordinates[i].first;
        vector<pair<point, point> > lineSegments = connectionPointsDrawCoordinates[i].second;

        for (size_t j = 20; j < lineSegments.size() - 20; ++j) {
            int fx = lineSegments[j].first.x;
            int fy = lineSegments[j].first.y;
            int sx = lineSegments[j].second.x;
            int sy = lineSegments[j].second.y;

            if (fx == sx) { 
                for (int y = min(fy, sy) - padding; y <= max(fy, sy) + padding; ++y) {
                    for (int px = fx - padding; px <= fx + padding; ++px) {
                        if (px >= 0 && px < maxWindowX && y >= 0 && y < maxWindowY) {
                            visited[px][y] = true;
                        }
                    }
                }
            } else if (fy == sy) {
                for (int x = min(fx, sx) - padding; x <= max(fx, sx) + padding; ++x) {
                    for (int py = fy - padding; py <= fy + padding; ++py) {
                        if (x >= 0 && x < maxWindowX && py >= 0 && py < maxWindowY) {
                            visited[x][py] = true;
                        }
                    }
                }
            }
        }

        visited[startEnd.first.x][startEnd.first.y] = false;
        visited[startEnd.second.x][startEnd.second.y] = false;
    }
	
    queue<point> q;
    q.push(start);
    visited[start.x][start.y] = true;

    while (!q.empty()) {
        point current = q.front();
        q.pop();
        if (current.x == end.x && current.y == end.y) {
            point trace = end;

            
            while (!(trace.x == start.x && trace.y == start.y)) {
                point prev = parent[trace.x][trace.y];
                puncte.push_back({prev, trace});
                trace = prev;
            }

            return true;
        }

        for (int i = 0; i < 4; ++i) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];

            if (nx >= 0 && nx < maxWindowX && ny >= 0 && ny < maxWindowY && !visited[nx][ny]) {
            
                int extraMargin = 15; 
				bool intersectsBlock = false;
				for (size_t j = 0; j < blocks.size(); ++j) {
					if(exceptedIds[j]) continue;
				    if (dx[i] == 0) { 
				    	
				    	
				        if (blocks[j].isMouseInsideShape(current.x, ny) || 
				            blocks[j].isMouseInsideShape(current.x, ny + extraMargin) ||
				            blocks[j].isMouseInsideShape(current.x, ny - extraMargin)) {
				            intersectsBlock = true;
				            break;
				        }
				    } else {
					
				    	 
				        if (blocks[j].isMouseInsideShape(nx, current.y) || 
				            blocks[j].isMouseInsideShape(nx + extraMargin, current.y) ||
				            blocks[j].isMouseInsideShape(nx - extraMargin, current.y)) {
				            intersectsBlock = true;
				            break;
				        }
				    }
				}

                if (!intersectsBlock) {
                    visited[nx][ny] = true;
                    parent[nx][ny] = current; 
                    q.push({nx, ny});
                }
            }
        }
    }
    return false; 
	}
	
	
	void drawPath(vector<pair<point,point> >& puncte ) {
    setcolor(GREEN);
    int sz = puncte.size();
    for(int i = 0;i<sz;i++){
    	line(puncte[i].first.x,puncte[i].first.y,puncte[i].second.x,puncte[i].second.y);
	}
	setcolor(MAGENTA);
	for(int i = 0;i<10;i++){
    	line(puncte[i].first.x,puncte[i].first.y,puncte[i].second.x,puncte[i].second.y);
	}
    }
    void drawAllConections(){
    	for(size_t i = 0;i<connectionPointsDrawCoordinates.size();i++){
    		vector<pair<point,point> > parent = connectionPointsDrawCoordinates[i].second;
    		drawPath(parent);
		}
	}

	void remakeAllConnections(vector<pair<pair<int,int>,pair<int,int> > > &connections,vector<block>& blocks){
		connectionPointsDrawCoordinates.clear();
		
		for(int i = 0;i<connections.size();i++){
			
			
			createVisibleConnection(blocks[connections[i].first.first],blocks[connections[i].first.second],blocks,connections[i].second.first,connections[i].second.second);
			
		}
		
		drawAllConections();
	}
	
	
	void showAdjList(){
		for(int i =0;i<numberOfBlocks;i++){
			cout<<"Blocul cu id: "<<blocks[i].getId()<<" cu numele: "<<blocks[i].getName()<<"  are conectate urmatoarele blocuri:\n";
			for(int j = 0;j<adjacencyList[i].size();j++){
				cout<<"Blocul cu id: "<<blocks[adjacencyList[i][j].first].getId()<<" cu numele: "<<blocks[adjacencyList[i][j].first].getName()<<" iar conexiunile sunt: "<<
				adjacencyList[i][j].second.first<<" "<<adjacencyList[i][j].second.second<<endl;
			}
		}
	}
	
	int getNextBlockId(int currentId){
		return adjacencyList[currentId][0].first;
	}
	int getTrueId(int currentId){
		if(adjacencyList[currentId][0].second.first == 0) return adjacencyList[currentId][0].first;
		if(adjacencyList[currentId][1].second.first == 0) return adjacencyList[currentId][1].first;
		
	}
	int getFalseId(int currentId){
		if(adjacencyList[currentId][0].second.first == 1) return adjacencyList[currentId][0].first;
		if(adjacencyList[currentId][1].second.first == 1) return adjacencyList[currentId][1].first;
	}
	int findBegin(){
		for(int i = 0;i<blocks.size();i++){
			if(blocks[i].getName() == "Begin" and !exceptedIds[i])
				return i;
		}
		return -1;
	}
	int findEnd(){
		int ans = 0;
		for(int i = 0;i<blocks.size();i++){
			if(blocks[i].getName() == "End" and !exceptedIds[i])
				ans++;
		}
		return ans;
	}
	void updateBlocks(vector<block> newBlocks){
		blocks = newBlocks;
	}
	bool dfsHelper(){
		bool visited[numberOfBlocks] = {false};
		int conex=1;
		int start = findBegin();
		int end = findEnd();
		if(start == -1){
			cout<<"Nu a fost gasit blocul begin!\n";
			return false;
		}
		if(end == -1){
			cout<<"Nu a fost gasit blocul end!\n";
			return false;
		}
		dfs(start,visited);
		for(int i = 0;i<numberOfBlocks;i++){
			if(!visited[i] && !exceptedIds[i]) conex++;
		}
		cout<<"Elemente conexe: "<<conex<<endl;
		if(conex > 1){
			cout<<"Diagrama nu este complet conectata!\n";
			cout<<"Numarul de elemente conexe: "<<conex<<endl;
			return false;
		}
		
		return bfs();
		
	}
	void dfs(int source,bool visited[]){
		visited[source] = 1;
		for(int i = 0;i<adjacencyList[source].size();i++){
			if(!visited[adjacencyList[source][i].first])
				dfs(adjacencyList[source][i].first,visited);
		}
	}
	
	bool hasAllChildren(int index){
		return adjacencyList[index].size() == blocks[index].getNumOfChildren();
	}
	int numOfParents(int index){
		int ans = 0;
		for(int i = 0;i<numberOfBlocks;i++){
			for(int j=0;j<adjacencyList[i].size();j++){
				if(adjacencyList[i][j].first == index) ans++;
			}
		}
		return ans;
	}
	
	
	bool cameFromItself(vector<int> path,int node){
		for(int i = path.size()-1;i>=0;i--){
			if(path[i] == node) return true;
		}
		return false;
	}
	bool bfs(){
		int start = findBegin();
		bool visited[numberOfBlocks] ={false};
		queue<int> q;
		q.push(start);
		vector<int> bfsPath;
		while(!q.empty()){
			int currentBlock = q.front();
			q.pop();
			bfsPath.push_back(currentBlock);
			if(!hasAllChildren(currentBlock)){
				cout<<"Blocul "<<blocks[currentBlock].getName()<<" cu id: "<<blocks[currentBlock].getId()<<" nu are toate conexiunile complete,sau are prea multe\n";
				return false;
			}
			for(int i =0;i<adjacencyList[currentBlock].size();i++){
				int idNextBlock=adjacencyList[currentBlock][i].first;
				if(blocks[idNextBlock].getName() == "If"){
					if(!visited[idNextBlock]) q.push(idNextBlock);
					else if(cameFromItself(bfsPath,idNextBlock)){
						ifCycle[idNextBlock]=1;
					}
					visited[idNextBlock] = true;
					
				}
				else q.push(idNextBlock);
					
			}
		}
		return true;
		
	}
	void removeConnectionsRelatedToBlock(int blockId, vector<pair<pair<int, int>, pair<int, int>>> &connections) {
    connections.erase(remove_if(connections.begin(), connections.end(),[blockId](const pair<pair<int, int>, pair<int, int>> &connection) {return connection.first.first == blockId || connection.first.second == blockId;}),connections.end());
	}

};


