#include <string>
using namespace std;

class menuItem{
	string name;
	int left,right,top,bottom;
public:
	menuItem(string name,int left,int right,int top,int bottom){
		this->name = name;
		this->left = left;
		this->right = right;
		this->top = top;
		this->bottom = bottom;
	}
	void drawMenuItem(){
		// deseneaza dreptunghiul, sa puna textul cu numele lui
	}
	bool isWithinBounds(int userX,int userY){
		return userX>= left && userX<=right && userY >= bottom && userY<=top;
	}
};
