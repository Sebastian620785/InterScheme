#include <fstream>

void importFromFile(vector<block >& blockItems,vector<pair<pair<int,int>,pair<int,int> > > &connections,string file,logicalScheme &logicScheme){
	ifstream in(file);
	logicScheme.exceptedIds.clear();
	blockItems.clear(),connections.clear();
	int numOfBlocks;
	int numOfConnections;
	in>>numOfBlocks;
	for(int i = 0;i<numOfBlocks;i++){
		string name,inside="";
		int centerX,centerY;
		in>>name>>centerX>>centerY;
		char x;in>>x;
		do{
			in.get(x);
			inside+=x;
		}while(int(x)!=39);
		
		if(name == "Begin"){
			block newBlock("Begin", "Rectangle1", 0, 1, i);
			blockItems.push_back(newBlock);
		}
		else if(name == "End"){
			block newBlock("End", "Rectangle2", 1, 0, i);
			blockItems.push_back(newBlock);
		}else if(name == "If"){
			block newBlock("If", "Triangle", 1, 2, i);
			blockItems.push_back(newBlock);
		}else if(name == "Expression"){
			block newBlock("Expression", "Rhombus", 1, 1, i);
			blockItems.push_back(newBlock);
		}else if(name == "Read"){
			block newBlock("Read", "Trapezoid.1", 1, 1, i);
			blockItems.push_back(newBlock);
		}else if(name == "Write"){
			block newBlock("Write", "Trapezoid.2", 1, 1, i);
			blockItems.push_back(newBlock);
		}
		blockItems[i].setPosition(centerX,centerY);
		if(inside.length()>1){
			blockItems[i].modifyInsideText(inside.substr(0,inside.length()-1));
		}
	}
	in>>numOfConnections;
	for(int i = 0;i<numOfConnections;i++){
		int id1,id2,idc1,idc2;
		in>>id1>>id2>>idc1>>idc2;
		connections.push_back({{id1,id2},{idc1,idc2}});
	}
	int numOfExcepted;
	in>>numOfExcepted;
	for(int i = 0;i<numOfExcepted;i++){
		int x; in>>x;
		logicScheme.exceptedIds[x]=1;
	}
	in.close();
}

