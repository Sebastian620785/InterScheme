#include <string>
using namespace std;

class block{
	int id;
	string name;
	string shape;
	int numberOfConnections;
	int *isConnected;
	pair<int,int> *connectionPoints;
public:
	//get id - o alta functie din alta parte
	block(string name,string shape,int numberOfConnections){
		this->name = name;
		this->shape=shape;
		this->numberOfConnections = numberOfConnections;
		isConnected = new int[numberOfConnections]{0};
		connectionPoints = new pair<int,int>[numberOfConnections];
	}
	void drawShape(){
		// switch(shape) ... 
	}
	void drawConnectionPoints(){
		// deseneaza punctele de conexiune
	}
};

