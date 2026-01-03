#include <string>
#include "drawShapes.h"
using namespace std;

bool isInsideCircle(int mouseX, int mouseY, int circleX, int circleY, int radius) {
    int dx = mouseX - circleX;
    int dy = mouseY - circleY;
    return (dx * dx + dy * dy) <= (radius * radius);
}

class block{
	int id;
	string name;
	string shape;
	int numberOfConnectionsIN;
	int numberOfConnectionsOUT;
	point position;
	vector<point> shapeVertices;
	string insideText = "";
	
public:
	vector<point> connectionPoints;
	block(string name,string shape,int numberOfConnectionsIN,int numberOfConnectionsOUT,int id){
		this->name = name;
		this->shape=shape;
		this->numberOfConnectionsIN = numberOfConnectionsIN;
		this->numberOfConnectionsOUT = numberOfConnectionsOUT;
		this->id = id;
	}
	void modifyInsideText(string input){
		insideText = input;
	}
	point getPosition() {
        return position;
    }
    bool isInEditTextArea(int mouseX,int mouseY){
    	int x = position.x-mouseX;
    	int y = position.y-mouseY;
    	return x*x+y*y<=25;
	}
	void drawShape(int x,int y) {
		if(shape=="Rectangle1") drawRectangle1AndConnectionPoints(x,y,shapeVertices,connectionPoints);
		if(shape=="Rectangle2") drawRectangle2AndConnectionPoints(x,y,shapeVertices,connectionPoints);
		if(shape=="Triangle") drawEquilateralTriangleAndConnectionPoints(x,y,shapeVertices,connectionPoints,insideText);
		if(shape=="Trapezoid.1") drawIsoscelesTrapezoidAndConnectionPoints(x,y,shapeVertices,connectionPoints,insideText);
		if(shape=="Trapezoid.2") drawIsoscelesTrapezoidWithBaseDownAndConnectionPoints(x,y,shapeVertices,connectionPoints,insideText);
		if(shape=="Rhombus") drawRhombusWithVerticalSmallDiagonalAndConnectionPoints(x,y,shapeVertices,connectionPoints,insideText);
		
    }
	 void setPosition(int x, int y) {
        position.x = x;
        position.y = y;
    }
	int getId(){
		return id;
	}
	void showVertices(){
		for(int i = 0;i<shapeVertices.size();i++){
			cout<<shapeVertices[i].x<<" "<<shapeVertices[i].y<<endl;
		}
	}
	bool isMouseInsideShape(int mouseX, int mouseY) {
    int num_vertices = shapeVertices.size();
    int x = mouseX, y = mouseY;
    bool inside = false;
    const double epsilon = 1e-9;

    point p1 = shapeVertices[num_vertices - 1]; 
    for (int i = 0; i < num_vertices; i++) {
        point p2 = shapeVertices[i];

        if ((x == p1.x && y == p1.y) || (x == p2.x && y == p2.y)) {
            return true;
        }

        if (y >= min(p1.y, p2.y) && y <= max(p1.y, p2.y) && fabs(p1.y - p2.y) > epsilon) {
            double x_intersection = (y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y) + p1.x;

            if (fabs(x - x_intersection) < epsilon && x >= min(p1.x, p2.x) && x <= max(p1.x, p2.x)) {
                return true;
            }

            if (x <= x_intersection) {
                inside = !inside;
            }
        }

        if (p1.y == p2.y && y == p1.y && x >= min(p1.x, p2.x) && x <= max(p1.x, p2.x)) {
            return true;
        }

        p1 = p2;
    }

    return inside;
	}
	int isOverConnectionPoint(int mouseX,int mouseY){
		for(int i = 0;i<connectionPoints.size();i++){
			if(isInsideCircle(mouseX,mouseY,connectionPoints[i].x,connectionPoints[i].y,6))
				return i;
		}
		return -1;
	}
	bool canEdit(){
    	return name == "If" || name == "Read" || name == "Write" || name == "Expression";
	}

	string getName(){
		return name;
	}

	void showConnectionPoint(){
		cout<<"Blocul : "<<name<<" cu id: "<<id<<" are coordonatele cercului/cercurilor(centru): \n";
		for(size_t i = 0;i<connectionPoints.size();i++,cout<<"\n")
			cout<<connectionPoints[i].x<<" "<<connectionPoints[i].y<<" ";
	}
	point getiThCenter(int index){
		return connectionPoints[index];
	}
	string getInsideText(){
		return insideText;
	}
	
	int getNumOfChildren(){
		return numberOfConnectionsOUT;
	}
	
	
	bool isOutConnection(int id){
		if(name == "Begin") return id == 0;
		if(name == "If") return id==0 || id==1;
		if(name == "Write" || name == "Read" || name =="Expression") return id == 1;
		return false;
	}
	bool isInConnection(int id){
		if(name == "End") return id == 0;
		if(name == "If") return id==2;
		if(name == "Write" || name == "Read" || name =="Expression") return id == 0;
		return false;
	}
};








