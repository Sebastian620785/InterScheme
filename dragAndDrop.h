#include "menuItem.h"
#include "logicalScheme.h"
#include "userInput.h"
void prepareForDragAndDrop(block& newBlock, bool& isDragging, block*& draggingBlock, int mouseX, int mouseY) {
    newBlock.setPosition(mouseX, mouseY);
    isDragging = true;
    draggingBlock = &newBlock;
}
void redrawEverything(vector<block>& blockItems,vector<menuItem>& menu,vector<pair<point,point> >& menuItems,logicalScheme &logicScheme,vector<pair<pair<int,int>,pair<int,int> > > &connections){
	cleardevice();
    for (size_t i = 0; i < menuItems.size(); ++i) {
        menu[i].drawMenuItem();
	    }
    for (size_t j = 0; j < blockItems.size(); ++j) {
	    if(!logicScheme.exceptedIds[blockItems[j].getId()])blockItems[j].drawShape(blockItems[j].getPosition().x, blockItems[j].getPosition().y);
    }
    logicScheme.remakeAllConnections(connections,blockItems);
}
void redrawEverythingFromMemory(vector<block>& blockItems,vector<menuItem>& menu,vector<pair<point,point> >& menuItems,logicalScheme &logicScheme,vector<pair<pair<int,int>,pair<int,int> > > &connections){
	cleardevice();
    for (size_t i = 0; i < menuItems.size(); ++i) {
        menu[i].drawMenuItem();
	    }
    for (size_t j = 0; j < blockItems.size(); ++j) {
	    if(!logicScheme.exceptedIds[blockItems[j].getId()])blockItems[j].drawShape(blockItems[j].getPosition().x, blockItems[j].getPosition().y);
    }
    logicScheme.drawAllConections();
    
}
void dragAndDrop(bool& isDragging, block*& draggingBlock, vector<block>& blockItems,vector<menuItem>& menu,vector<pair<point,point> >& menuItems,logicalScheme &logicScheme,vector<pair<pair<int,int>,pair<int,int> > > &connections, block*& blockAddedToScreen) {
    if (isDragging && draggingBlock) {
        int mouseX = mousex();
        int mouseY = mousey();
        draggingBlock->setPosition(mouseX, mouseY);
        cleardevice();
        for (size_t i = 0; i < menuItems.size(); ++i) {
            menu[i].drawMenuItem();
        }

        for (size_t j = 0; j < blockItems.size(); ++j) {
            if(!logicScheme.exceptedIds[blockItems[j].getId()]) blockItems[j].drawShape(blockItems[j].getPosition().x, blockItems[j].getPosition().y);
        }
		
        delay(30);  
    }

    if (ismouseclick(WM_LBUTTONUP)) {
    	if(blockAddedToScreen){
		string userInput = getInput();
		//cout<<userInput<<endl;
		blockAddedToScreen->modifyInsideText(userInput);	
		redrawEverything(blockItems,menu,menuItems,logicScheme,connections);
		cout<<userInput<<endl;
		blockAddedToScreen = NULL;	
	}
    	logicScheme.remakeAllConnections(connections,blockItems);
        clearmouseclick(WM_LBUTTONUP);
        isDragging = false;
        draggingBlock = NULL;  
    }
}




void addBlockToScreen(int i,int &counterId,logicalScheme& logicScheme,vector<block >& blockItems,bool &isDragging,block* &draggingBlock, int mouseX, int mouseY,block* &blockClicked,vector<pair<pair<int,int>,pair<int,int> > > &connections ){
	if (i == 0){  
        block newBlock("Begin", "Rectangle1", 0, 1, counterId++);
        logicScheme.addNewBlock(newBlock);
        blockItems.push_back(newBlock);
        block& addedBlock = blockItems.back();
        prepareForDragAndDrop(addedBlock, isDragging, draggingBlock, mouseX, mouseY);
        blockClicked = NULL;
    }
    if(i==2){
        block newBlock("If", "Triangle", 1, 2, counterId++);
        logicScheme.addNewBlock(newBlock);
    	blockItems.push_back(newBlock);
    	block& addedBlock = blockItems.back();
        prepareForDragAndDrop(addedBlock, isDragging, draggingBlock, mouseX, mouseY);
       	blockClicked = &blockItems.back(); 
                    	
	}
	if(i==6){
    	block newBlock("Read", "Trapezoid.1", 1, 1, counterId++);
        logicScheme.addNewBlock(newBlock);
        blockItems.push_back(newBlock);
        block& addedBlock = blockItems.back();
        prepareForDragAndDrop(addedBlock, isDragging, draggingBlock, mouseX, mouseY);
		blockClicked = &blockItems.back();                 	
	}
	if(i==5){
        block newBlock("Write", "Trapezoid.2", 1, 1, counterId++);
        logicScheme.addNewBlock(newBlock);
        blockItems.push_back(newBlock);
        block& addedBlock = blockItems.back();
        prepareForDragAndDrop(addedBlock, isDragging, draggingBlock, mouseX, mouseY);
		blockClicked = &blockItems.back();                         	
	}
	if(i==7){
    	block newBlock("Expression", "Rhombus", 1, 1, counterId++);
        logicScheme.addNewBlock(newBlock);
        blockItems.push_back(newBlock);
        block& addedBlock = blockItems.back();
        prepareForDragAndDrop(addedBlock, isDragging, draggingBlock, mouseX, mouseY);
		blockClicked = &blockItems.back();      	
	}
	if (i == 1){  
    block newBlock("End", "Rectangle2", 1, 0, counterId++);
    logicScheme.addNewBlock(newBlock);
    blockItems.push_back(newBlock);
    block& addedBlock = blockItems.back();
    prepareForDragAndDrop(addedBlock, isDragging, draggingBlock, mouseX, mouseY);
	}
	
	
    
}

