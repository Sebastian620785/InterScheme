#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include "dragAndDrop.h"
using namespace std;

struct variable{
	string name;
	float value;
};
vector<variable> variableVector;


int findVariable(string name){
	int index = 0;
	while(index < variableVector.size() && variableVector[index].name!=name) index++;
	return index;
}

void printTab(int numOfTabs,ofstream &fout){
	for(int i = 1;i<=numOfTabs;i++){
		fout<<"\t";
	}
}

string removeSpaces(string str)
{
    string output = "";
    for(int i = 0; i < str.length(); i++)
        if(str[i] != ' ')
            output += str[i];
    return output;
}

vector<string> processRead(string container)
{
    vector<string> output;
    for(int i = 0; i < container.length(); i++)
    {
        char c = container[i];
        string obj = "";
        do
        {
            if(strchr(" ,", c) == NULL)
                obj += c;
            i++;
            c = container[i];
        }
        while(strchr(" ,", c) == NULL);
        if(!obj.empty())
        {
            output.push_back(obj);
            obj = "";
        }
    }
    for(int i = 0; i < output.size(); i++)
        cout<<output[i]<<endl;
    return output;
}

vector<string> processWrite(string container)
{
    vector<string> output;
    for(int i = 0; i < container.length(); i++)
    {
        char c = container[i];
        string obj = "";
        int index = 0;

        if(container[i] == '"')
        {
            do
            {
                obj += c;
                i++;
                c = container[i];
            }
            while(container[i]!='"');
            obj+=container[i];
        }
        else
            do
            {
                if(strchr(" ,", c) == NULL)
                {
                    obj += c;
                    i++;
                    c = container[i];
                }
            }
            while(strchr(" ,", c) == NULL);
        if(!obj.empty())
        {
            output.push_back(obj);
            index++;
            obj = "";
        }
    }
    return output;
}
vector<string> proccesIf(string container)
{
    vector<string> output;
    container = removeSpaces(container);
    for(int i = 0; i < container.length(); i++)
    {
        char c = container[i];
        string obj = "";
        do
        {
            obj += c;
            i++;
            c = container[i];
        }
        while(strchr("<=>&|!", c) == NULL && i < container.length());
        output.push_back(obj);
        string op = "";
        if ( i < container.length())
        {
            string op = "";
            do
            {
                op += c;
                i++;
                c = container[i];
            }
            while(strchr("<=>&|!", c) != NULL && i < container.length());
            output.push_back(op);
            i--;
        }
    }
    return output;
}

void generateVariables(logicalScheme &logicScheme){
	for(int i = 0;i<logicScheme.blocks.size();i++){
		string instrType = logicScheme.blocks[i].getName();
		if(instrType == "Read"){
			vector<string> inside = processRead(logicScheme.blocks[i].getInsideText());
			for(int j = 0;j<inside.size();j++){
					int index = findVariable(inside[j]);
					if(index == variableVector.size()){
						variable newVariable = {inside[j],0};
						variableVector.push_back(newVariable);
					}
			}
		}
		else if(instrType == "Expression"){
			char *p = &logicScheme.blocks[i].getInsideText()[0];
            for(int i = 0; i < strlen(p); i++)
            {
                char e[256] = "";
                int index = 0;
                while(strchr(" =+-/*|^1234567890<>()", p[i]) == 0)
                {
                    e[index] = p[i];
                    i++;
                    index++;
                }
                e[index] = '\0';
                if(strcmp("sqrt", e) != 0 && strcmp("", e) != 0 && strcmp("abs", e) != 0 && strcmp("cos", e) != 0 && strcmp("sin", e) != 0)
                {
                    
					int index = findVariable(e);
					if(index == variableVector.size()){
						variable newVariable = {e,0};
						variableVector.push_back(newVariable);
					}
				
                }
            }
		}
	}
}


void exportVariables(ofstream &fout){
	fout<<"float ";
	for(int i = 0;i<variableVector.size()-1;i++){
		fout<<variableVector[i].name<<", ";
	}
	fout<<variableVector[variableVector.size()-1].name<<";\n";
}

int export_inst(logicalScheme &logicScheme,int id,int numOfTabs,ofstream &fout);
int exportBegin(logicalScheme &logicScheme,int id,ofstream &fout){
	fout<<"#include<bits/stdc++.h>"<<"\n";
	fout<<"using namespace std;"<<"\n";
	if(variableVector.size() != 0) exportVariables(fout);
	fout<<"\n"; 
	fout<<"int main(){"<<"\n";
	return logicScheme.getNextBlockId(id);
}

void exportEnd(ofstream &fout){
	fout<<"\treturn 0;"<<"\n";
	fout<<"}";
}

int exportRead(logicalScheme &logicScheme,int id,int numOfTabs,ofstream &fout){
	vector<string> inside = processRead(logicScheme.blocks[id].getInsideText());
	for(int i = 0;i<inside.size();i++){
		printTab(numOfTabs,fout);
		fout<<"cin>>"<<inside[i]<<";\n";
	}
	return logicScheme.getNextBlockId(id);
}

int exportWrite(logicalScheme &logicScheme,int id,int numOfTabs,ofstream &fout){
	vector<string> inside = processWrite(logicScheme.blocks[id].getInsideText());
	for(int i = 0;i<inside.size();i++){
		printTab(numOfTabs,fout);
		fout<<"cout<<"<<inside[i]<<";\n";
	}
	return logicScheme.getNextBlockId(id);
}

int exportIf(logicalScheme &logicScheme,int id,int numOfTabs,ofstream &fout){
	printTab(numOfTabs,fout);
	fout<<"if("<<logicScheme.blocks[id].getInsideText()<<"){"<<"\n";
	int nextId = logicScheme.getTrueId(id);
	while((logicScheme.numOfParents(nextId) == 1 ) && logicScheme.blocks[nextId].getName()!="End" ){
		nextId = export_inst(logicScheme,nextId,numOfTabs+1,fout);
		
	}
	printTab(numOfTabs,fout);
	fout<<"}\n";
	nextId = logicScheme.getFalseId(id);
	while((logicScheme.numOfParents(nextId) == 1) && logicScheme.blocks[nextId].getName()!="End" ){
		printTab(numOfTabs,fout);
		fout<<"else{\n";
		do{
			nextId = export_inst(logicScheme,nextId,numOfTabs+1,fout);
		}while(logicScheme.numOfParents(nextId) == 1);
		printTab(numOfTabs,fout);
		fout<<"}\n";
	}
	return nextId;
	
}

int exportCycleIf(logicalScheme& logicScheme,int id,int numOfTabs,ofstream &fout){
	printTab(numOfTabs,fout);
	fout<<"while("<<logicScheme.blocks[id].getInsideText()<<"){\n";
	int nextId = logicScheme.getTrueId(id);
	while(nextId!=id){
		nextId = export_inst(logicScheme,nextId,numOfTabs+1,fout);
	}
	printTab(numOfTabs,fout);
	fout<<"}\n";
	nextId = logicScheme.getFalseId(id);
	return nextId;
}
int exportExpression(logicalScheme &logicScheme,int id,int numOfTabs,ofstream &fout){
	printTab(numOfTabs,fout);
	fout<<logicScheme.blocks[id].getInsideText()<<";\n";
	return logicScheme.getNextBlockId(id);
}

int export_inst(logicalScheme &logicScheme,int id,int numOfTabs,ofstream &fout)
{

    int next_index;
	string instrType = logicScheme.blocks[id].getName();
    if(instrType == "Begin")
    {
        next_index = exportBegin(logicScheme, id,fout);
		cout<<"exported begin\n";
    }

    else if(instrType == "Read")
    {	
    	 
        next_index = exportRead(logicScheme, id,numOfTabs,fout);
		cout<<"exported read\n";
    }

    else if(instrType == "If")
    {
		if(logicScheme.ifCycle[id]) next_index = exportCycleIf(logicScheme,id,numOfTabs,fout);
		else next_index = exportIf(logicScheme, id,numOfTabs,fout);
		cout<<"exported if or while\n";

    }

    else if(instrType == "Expression")
    {
		next_index = exportExpression(logicScheme,id,numOfTabs,fout);
		cout<<"exported exp\n";

    }

    else if(instrType == "Write")
    {

        next_index = exportWrite(logicScheme,id,numOfTabs,fout);

        cout<<"exported write"<<endl;

    }

    else if(instrType == "End")
    {

        exportEnd(fout);
		cout<<"exported End\n";
    }

    return next_index;
}
void exportToFile(logicalScheme &logicScheme,string fileName){
	variableVector.clear();
	if(!logicScheme.dfsHelper()){
		 cout<<"Eroare la rulare!\n";
		 return;
	}
	generateVariables(logicScheme);
	int numOfTabs = 1;
	int startIndex = logicScheme.findBegin();
	int numOfEnd = logicScheme.findEnd();
	if(numOfEnd>1){
		cout<<"Nu putem avea mai multe blocuri end la exportare!\n";
		return;
	}
	ofstream fout(fileName);
	do{
		startIndex = export_inst(logicScheme,startIndex,numOfTabs,fout);
		if(logicScheme.blocks[startIndex].getName()=="End"){
			export_inst(logicScheme,startIndex,numOfTabs,fout);
			break;
		}
	}while(true);
	fout.close();
}
