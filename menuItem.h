#include <string>
#include <vector>
#include <graphics.h>
#include <wingdi.h>
using namespace std;
struct point{
	int x,y;
};
class menuItem{
	
	int left,right,top,bottom;
	string name;
public:
	
	menuItem(string name,int left,int right,int top,int bottom){
		this->name = name;
		this->left = left;
		this->right = right;
		this->top = top;
		this->bottom = bottom;
	}
	
	void drawMenuItem() {
	setcolor(WHITE);
    rectangle(left, top, right, bottom);
    int textX = (left + right) / 2;
    int textY = (top + bottom) / 2;

    
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);


    char nameBuffer[100];
    strncpy(nameBuffer, name.c_str(), sizeof(nameBuffer) - 1);
    nameBuffer[sizeof(nameBuffer) - 1] = '\0';

    outtextxy(textX - textwidth(nameBuffer) / 2, textY - textheight(nameBuffer) / 2, nameBuffer);
}


};

vector<menuItem> createMenuItems(vector<pair<point, point> >& menuItems) {
    vector<menuItem> menu;
    int left = 10, top = 10, width = 100, height = 50;

    vector<string> itemNames;
	itemNames.push_back("Begin");
	itemNames.push_back("End");
	itemNames.push_back("If Statement");
	itemNames.push_back("Import");
	itemNames.push_back("Save");
	itemNames.push_back("Write");
	itemNames.push_back("Read");
	itemNames.push_back("Expression");
	itemNames.push_back("Run");
	itemNames.push_back("Export");
	

    for (int i = 0; i < itemNames.size(); i++) {
        int itemTop = top + i * (height + 10);
        menuItem newItem(itemNames[i], left, left + width, itemTop, itemTop + height);
        menu.push_back(newItem);

        menuItems.push_back({{left, itemTop}, {left + width, itemTop + height}});
    }
    return menu;
}
