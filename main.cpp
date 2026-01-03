#include <iostream>
#include <graphics.h>
#include <wingdi.h>
#include <vector>
#include "run.h"
#include "save.h"
#include "import.h"
using namespace std;

int counterId = 0;
bool isDragging = false;

block* draggingBlock = NULL;
block* blockAddedToScreen = NULL;
vector<pair<point,point> > menuItems;
vector<block > blockItems;
vector<pair<pair<int,int>,pair<int,int> > > connections;

vector<menuItem> menu;
bool recentChange = false;
int currentFirstPointIndex = -1;
int currentFirstPointBlockId = -1;
int currentSecondPointIndex = -1;
int main(){
	initwindow(maxWindowX,maxWindowY);
	menu = createMenuItems(menuItems);
	logicalScheme logicScheme;
	for (size_t i = 0; i < menuItems.size(); ++i) {
    	menu[i].drawMenuItem();
	}
   
    while (true) {
    int mouseX = mousex();
    int mouseY = mousey();

    bool menuItemClicked = false;
    bool blockClicked = false;

    if (ismouseclick(WM_LBUTTONDOWN)) {
        clearmouseclick(WM_LBUTTONDOWN);

        for (size_t i = 0; i < menuItems.size(); i++) {
            int topLeftX = menuItems[i].first.x;
            int topLeftY = menuItems[i].first.y;
            int bottomRightX = menuItems[i].second.x;
            int bottomRightY = menuItems[i].second.y;

            if (mouseX >= topLeftX && mouseX <= bottomRightX && mouseY >= topLeftY && mouseY <= bottomRightY) {
                cout << "Element din meniu apasat: " << i << endl;
                menuItemClicked = true;
                if(i == 3){
                	string inputFile = getInput();
                	importFromFile(blockItems,connections,inputFile,logicScheme);
                	cleardevice();
                	for (size_t i = 0; i < menuItems.size(); ++i) {
        			menu[i].drawMenuItem();
	    			}
    				for (size_t j = 0; j < blockItems.size(); ++j) {
	    			blockItems[j].drawShape(blockItems[j].getPosition().x, blockItems[j].getPosition().y);
    				}
    				counterId = blockItems.size();
                	logicScheme.updateNumOfBlocks(blockItems.size());
                	cout<<connections.size()<<endl;
                	redrawEverything(blockItems,menu,menuItems,logicScheme,connections);
				}
                if(i == 4){
                	logicScheme.updateBlocks(blockItems);
                	logicScheme.createAdjList(connections);
                	string outputFile = getInput();
                	save(logicScheme,connections,outputFile);
                	redrawEverythingFromMemory(blockItems,menu,menuItems,logicScheme,connections);
				}
                if(i == 8){
                	logicScheme.updateBlocks(blockItems);
                	logicScheme.createAdjList(connections);
   					if(!logicScheme.dfsHelper()) cout<<"Eroare la rulare!\n";
                	else run(logicScheme,blockItems,menu,menuItems,connections);
				}
				if(i == 9){
					logicScheme.updateBlocks(blockItems);
                	logicScheme.createAdjList(connections);
                	string outputFile = getInput();
                	redrawEverythingFromMemory(blockItems,menu,menuItems,logicScheme,connections);
					exportToFile(logicScheme,outputFile);
				}
                addBlockToScreen(i, counterId, logicScheme, blockItems, isDragging, draggingBlock, mouseX, mouseY,blockAddedToScreen,connections);
                
                break;
            }
        }
		
        if (!menuItemClicked) {
            
            for (size_t i = 0; i < blockItems.size(); i++) {
            	if(logicScheme.exceptedIds[blockItems[i].getId()]) {
            		continue;
				}
                bool pointClicked = false;
				point start,end;
                
                for (size_t j = 0; j < blockItems[i].connectionPoints.size(); j++) {
                    int circleX = blockItems[i].connectionPoints[j].x;
                    int circleY = blockItems[i].connectionPoints[j].y;
                    int radius = 5;

                    if (isInsideCircle(mouseX, mouseY, circleX, circleY, radius)) {
                        cout << "Punct de conexiune  " << j 
                             << " atins pe blocul cu ID: " << blockItems[i].getId() << endl;

                        if (currentFirstPointIndex == -1) {
                        	start = {mouseX,mouseY};
                            currentFirstPointIndex = j;
                            currentFirstPointBlockId = blockItems[i].getId();
                        } else {
                        	end = {mouseX,mouseY};
                            currentSecondPointIndex = j;
                            if(currentFirstPointBlockId != i){
                            	if(blockItems[currentFirstPointBlockId].isOutConnection(currentFirstPointIndex)&&blockItems[i].isInConnection(currentSecondPointIndex)){
                            	logicScheme.createVisibleConnection(blockItems[currentFirstPointBlockId], blockItems[i], blockItems,currentFirstPointIndex,currentSecondPointIndex);
								connections.push_back({{currentFirstPointBlockId,i},{currentFirstPointIndex,currentSecondPointIndex}});
								}
								else{
									cout<<"Punctele de conexiune nu au fost ales corect!";
								}
                            }
                            currentFirstPointIndex = -1;
                            currentFirstPointBlockId = -1;
                            currentSecondPointIndex = -1;
                        }

                        pointClicked = true;
                        blockClicked = true;
                        break;
                    }
                }

                if (pointClicked) break;

                
                if (blockItems[i].isMouseInsideShape(mouseX, mouseY)) {
                	if(blockItems[i].isInEditTextArea(mouseX,mouseY) && blockItems[i].canEdit()){
                		string newText = getInput();
        				blockItems[i].modifyInsideText(newText);
        				redrawEverythingFromMemory(blockItems,menu,menuItems,logicScheme,connections);
        				blockClicked = true;
					}
                    else{
                    	cout << "A fost apasat blocul cu ID: " << blockItems[i].getId() << " si nume: " << blockItems[i].getName() << endl;
                    prepareForDragAndDrop(blockItems[i], isDragging, draggingBlock, mouseX, mouseY);
                    blockClicked = true;
					}
                    
                }
                if(blockClicked){
                	currentFirstPointIndex = -1;
				    currentFirstPointBlockId = -1;
					currentSecondPointIndex = -1;
					
				}
            }
        }
	
	
	
    }
    
    
	dragAndDrop(isDragging, draggingBlock, blockItems, menu, menuItems,logicScheme,connections,blockAddedToScreen);
    
	if(ismouseclick(WM_RBUTTONDOWN)){
		clearmouseclick(WM_RBUTTONDOWN);
		for (size_t i = 0; i < blockItems.size(); i++){
			if (blockItems[i].isMouseInsideShape(mouseX, mouseY)) {
                    cout << "Se va elimina blocul cu ID: " << blockItems[i].getId() << " si nume: " << blockItems[i].getName() << endl;
                    blockItems[i].setPosition(0,0);
                    logicScheme.exceptedIds[blockItems[i].getId()] = 1;
                    logicScheme.removeConnectionsRelatedToBlock(blockItems[i].getId(),connections);
                    redrawEverything(blockItems,menu,menuItems,logicScheme,connections);
					}
                    
                }
	}
	
    delay(5); 
}

    
	
	return 0;
}




