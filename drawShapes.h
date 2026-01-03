#include <graphics.h>
#include <wingdi.h>
#include <cmath>
#include <vector>
using namespace std;

int factor = 80;
void drawRectangle1AndConnectionPoints(int x,int y, vector <point> & shapeVertices,vector<point>& connectionPoints){
	setcolor(BLUE);  
    rectangle(x - 50, y - 25, x + 50, y + 25);  
    setcolor(WHITE); 
	char nameBuffer[] = "Begin";
	settextstyle(SANS_SERIF_FONT, 0, 0); 
    setusercharsize(1, factor, 1, factor);
    outtextxy(x - textwidth(nameBuffer) / 2, y - textheight(nameBuffer) / 2,nameBuffer);
    setcolor(RED);  
    circle(x, y + 30, 5);
	connectionPoints.clear();
	connectionPoints.push_back({x,y+30}); 
    shapeVertices.clear();
    shapeVertices.push_back({x-50,y-25});
    shapeVertices.push_back({x-50,y+25});
    shapeVertices.push_back({x+50,y-25});
    shapeVertices.push_back({x+50,y+25});
	 
}
void drawRectangle2AndConnectionPoints(int x,int y,vector<point> & shapeVertices,vector<point>& connectionPoints){
	setcolor(BLUE);  
    rectangle(x - 50, y - 25, x + 50, y + 25);  
    setcolor(WHITE); 
	char nameBuffer[] = "End"; 
	//settextstyle(8, 0, 1);
	settextstyle(SANS_SERIF_FONT, 0, 0); 
    setusercharsize(1, factor, 1, factor);
    outtextxy(x - textwidth(nameBuffer) / 2, y - textheight(nameBuffer) / 2,nameBuffer);
    setcolor(RED);  
    circle(x, y - 30, 5);
    connectionPoints.clear();
	connectionPoints.push_back({x,y-30});
	shapeVertices.clear();
    shapeVertices.push_back({x-50,y-25});
    shapeVertices.push_back({x-50,y+25});
    shapeVertices.push_back({x+50,y-25});
    shapeVertices.push_back({x+50,y+25}); 
}

void drawIsoscelesTrapezoidAndConnectionPoints(int x, int y,vector<point> & shapeVertices,vector<point>& connectionPoints,string insideText) {
    int baseLarge = 140; // Lungimea bazei mari
    int baseSmall = 60;  // Lungimea bazei mici
    int height = 60;     // Înal?imea trapezului

    // Coordonatele col?urilor trapezului
    int x1 = x - baseLarge / 2; // Stânga sus
    int y1 = y - height / 2;
    
    int x2 = x + baseLarge / 2; // Dreapta sus
    int y2 = y - height / 2;
    
    int x3 = x + baseSmall / 2; // Dreapta jos
    int y3 = y + height / 2;
    
    int x4 = x - baseSmall / 2; // Stânga jos
    int y4 = y + height / 2;

    // Desenare trapez
    setcolor(BLUE);
    line(x1, y1, x2, y2); // Baza mare
    line(x2, y2, x3, y3); // Latura dreapta
    line(x3, y3, x4, y4); // Baza mica
    line(x4, y4, x1, y1); // Latura stânga
	
	shapeVertices.clear();
    shapeVertices.push_back({x1,y1});
    shapeVertices.push_back({x2,y2});
    shapeVertices.push_back({x3,y3});
    shapeVertices.push_back({x4,y4});
	
    // Adaugare puncte de conexiune
    setcolor(RED);
    circle(x1+(x2-x1)/2,y1-5, 5);
    circle(x3+(x4-x3)/2,y3+5, 5);
	connectionPoints.clear();
	connectionPoints.push_back({x1+(x2-x1)/2,y1-5});
	connectionPoints.push_back({x3+(x4-x3)/2,y3+5});
    setcolor(WHITE);
    char nameBuffer[100];
    string concatenatedString = "Read "+insideText;
    strcpy(nameBuffer, concatenatedString.c_str());
    settextstyle(SANS_SERIF_FONT, 0, 0); 
    setusercharsize(1, factor, 1, factor);
    outtextxy(x - textwidth(nameBuffer) / 2, y - textheight(nameBuffer) / 2,nameBuffer);
}
void drawEquilateralTriangleAndConnectionPoints(int x, int y,vector<point> & shapeVertices,vector<point>& connectionPoints, string insideText) {
    int side = 130; // Lungimea laturii triunghiului
    float height = side * sqrt(3) / 2; // Înal?imea triunghiului echilateral
    
    // Coordonatele vârfurilor triunghiului
    int x1 = x - side / 2;
    int y1 = y + height / 3;
    
    int x2 = x + side / 2;
    int y2 = y + height / 3;
    
    int x3 = x;
    int y3 = y - 2 * height / 3;

    // Desenare triunghi
    setcolor(BLUE);
    line(x1, y1, x2, y2);
    line(x2, y2, x3, y3);
    line(x3, y3, x1, y1);
	shapeVertices.clear();
    shapeVertices.push_back({x1,y1});
    shapeVertices.push_back({x2,y2});
    shapeVertices.push_back({x3,y3});
    // Adaugare puncte de conexiune
    setcolor(RED);
    circle(x1-5, y1, 5);
    circle(x2+5, y2, 5);
    circle(x3, y3-5, 5);
	connectionPoints.clear();
	connectionPoints.push_back({x1-5,y1});
	connectionPoints.push_back({x2+5,y2});
	connectionPoints.push_back({x3,y3-5});
    // Calculul centrului triunghiului
    int centerX = (x1 + x2 + x3) / 3;
    int centerY = (y1 + y2 + y3) / 3;

    char nameBuffer[100];
    string concatenatedString = "If "+insideText;
    strcpy(nameBuffer, concatenatedString.c_str());

    int textWidth = textwidth(nameBuffer);    // La?imea textului
    int textHeight = textheight(nameBuffer); // Înal?imea textului
    setcolor(WHITE);
    settextstyle(SANS_SERIF_FONT, 0, 0); 
    setusercharsize(1, factor, 1, factor);
    outtextxy(centerX - textWidth / 2, centerY - textHeight / 2, nameBuffer);
}

void drawIsoscelesTrapezoidWithBaseDownAndConnectionPoints(int x, int y,vector<point> & shapeVertices,vector<point>& connectionPoints,string insideText) {
    int baseLarge = 140; // Lungimea bazei mari (jos)
    int baseSmall = 60;  // Lungimea bazei mici (sus)
    int height = 60;     // Înal?imea trapezului

    // Coordonatele col?urilor trapezului
    int x1 = x - baseSmall / 2; // Stânga sus
    int y1 = y - height / 2;

    int x2 = x + baseSmall / 2; // Dreapta sus
    int y2 = y - height / 2;

    int x3 = x + baseLarge / 2; // Dreapta jos
    int y3 = y + height / 2;

    int x4 = x - baseLarge / 2; // Stânga jos
    int y4 = y + height / 2;

    // Desenare trapez
    setcolor(BLUE);
    line(x1, y1, x2, y2); // Baza mica
    line(x2, y2, x3, y3); // Latura dreapta
    line(x3, y3, x4, y4); // Baza mare
    line(x4, y4, x1, y1); // Latura stânga
	shapeVertices.clear();
    shapeVertices.push_back({x1,y1});
    shapeVertices.push_back({x2,y2});
    shapeVertices.push_back({x3,y3});
    shapeVertices.push_back({x4,y4});
    // Adaugare puncte de conexiune
    setcolor(RED);
    circle(x1+(x2-x1)/2,y1-5, 5);
    circle(x3+(x4-x3)/2,y3+5, 5);
	connectionPoints.clear();
	connectionPoints.push_back({x1+(x2-x1)/2,y1-5});
	connectionPoints.push_back({x3+(x4-x3)/2,y3+5});


    // Text central
    setcolor(WHITE);
    char nameBuffer[100];
    string concatenatedString = "Write "+insideText;
    strcpy(nameBuffer, concatenatedString.c_str()); 
    settextstyle(SANS_SERIF_FONT, 0, 0); 
    setusercharsize(1, factor, 1, factor); 
    outtextxy(x - textwidth(nameBuffer) / 2, y - textheight(nameBuffer) / 2,nameBuffer);
}
void drawRhombusWithVerticalSmallDiagonalAndConnectionPoints(int x, int y,vector<point> & shapeVertices,vector<point>& connectionPoints,string insideText) {
    int diagSmall = 90;  // Lungimea diagonalei mici (verticala)
    int diagLarge = 140; // Lungimea diagonalei mari (orizontala)

    // Coordonatele col?urilor rombului
    int x1 = x; // Vârful superior
    int y1 = y - diagSmall / 2;

    int x2 = x + diagLarge / 2; // Vârful dreapta
    int y2 = y;

    int x3 = x; // Vârful inferior
    int y3 = y + diagSmall / 2;

    int x4 = x - diagLarge / 2; // Vârful stânga
    int y4 = y;

    // Desenare romb
    setcolor(BLUE);
    line(x1, y1, x2, y2); // Linia de la vârf superior la dreapta
    line(x2, y2, x3, y3); // Linia de la dreapta la vârf inferior
    line(x3, y3, x4, y4); // Linia de la vârf inferior la stânga
    line(x4, y4, x1, y1); // Linia de la stânga la vârf superior
	shapeVertices.clear();
    shapeVertices.push_back({x1,y1});
    shapeVertices.push_back({x2,y2});
    shapeVertices.push_back({x3,y3});
    shapeVertices.push_back({x4,y4});
    // Adaugare puncte de conexiune
    setcolor(RED);
    circle(x1, y1-5, 5); // Vârful superior
    //circle(x2, y2, 5); // Vârful dreapta
    circle(x3, y3+5, 5); // Vârful inferior
    //circle(x4, y4, 5); // Vârful stânga
	connectionPoints.clear();
	connectionPoints.push_back({x1,y1-5});
	connectionPoints.push_back({x3,y3+5});
    // Text central
    setcolor(WHITE);
    char nameBuffer[100];
    string concatenatedString = insideText;
    strcpy(nameBuffer, concatenatedString.c_str()); 
    settextstyle(SANS_SERIF_FONT, 0, 0); 
    setusercharsize(1, factor, 1, factor);
    outtextxy(x - textwidth(nameBuffer) / 2, y - textheight(nameBuffer) / 2,nameBuffer);
}






