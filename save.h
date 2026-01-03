#include <fstream>


void save(logicalScheme &logicScheme,vector<pair<pair<int,int>,pair<int,int> > >& connections,string file){
	ofstream out(file);
	out<<logicScheme.numberOfBlocks<<endl;
	for(int i = 0;i<logicScheme.blocks.size();i++){
		out<<logicScheme.blocks[i].getName()<<" "<<logicScheme.blocks[i].getPosition().x<<" "<<logicScheme.blocks[i].getPosition().y<<"\n";
		string insideText = logicScheme.blocks[i].getInsideText();
		if(insideText.length() == 0) out<<"''\n";
		else out<<"'"<<insideText<<"'"<<"\n";
	}
	out<<connections.size()<<"\n";
	for(int i = 0;i<connections.size();i++){
		out<<connections[i].first.first<<" "<<connections[i].first.second<<" "<<connections[i].second.first<<" "<<connections[i].second.second<<"\n";
	}
	int sz = 0;
	for(auto i =logicScheme.exceptedIds.begin();i!=logicScheme.exceptedIds.end();i++)
		if(i->second) cout<<i->second<<endl,sz++;
	out<<sz<<endl;
	for(auto i =logicScheme.exceptedIds.begin();i!=logicScheme.exceptedIds.end();i++)
		if(i->second) out<<i->first<<endl;
}
