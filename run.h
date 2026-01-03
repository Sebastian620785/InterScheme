#include <string>
#include <iostream>
#include "conversion.h"

using namespace std;



void splitExp(string inside,string &var,string &expression){
	inside = removeSpaces(inside);
    string delimiter = "=";
    int pos = inside.find(delimiter);
    var = inside.substr(0, pos);
    inside.erase(0, pos + delimiter.length());
    expression = inside.substr(0, inside.length());
}

int executeBlock(string &instrType,block& executedBlock,logicalScheme& logicScheme,vector<block >& blockItems,vector<menuItem> &menu,vector<pair<point,point> > &menuItems,vector<pair<pair<int,int>,pair<int,int> > >& connections){
	instrType = executedBlock.getName();
	if(instrType == "Begin"){
		cout<<"Execution started\n";
		return logicScheme.getNextBlockId(executedBlock.getId());
	}
	else if(instrType == "End")
		cout<<"Execution stopped\n";
	else if(instrType == "Read"){
		vector<string> inside = processRead(executedBlock.getInsideText());
		for(int i = 0;i<inside.size();i++){
			variable newVariable;
			newVariable.name = inside[i];
			string input = getInput();
			newVariable.value = stof(input);
			variableVector.push_back(newVariable);
		}
		redrawEverythingFromMemory(blockItems,menu,menuItems,logicScheme,connections);	
		return logicScheme.getNextBlockId(executedBlock.getId());
	}else if(instrType == "Write"){
		vector<string> inside = processWrite(executedBlock.getInsideText());
		for(int i = 0;i<inside.size();i++){
			if(inside[i][0] != '"'){
				variable newVariable;
				newVariable.name = "output";
				newVariable.value = postfixExprEval(convertToVec(infixToPostfix(inside[i])));
				cout<<newVariable.value;
				
			}
			else{
				string sub = inside[i].substr(1, inside[i].length()-2);
                cout<<sub;
			}
		}
		cout<<endl;
		return logicScheme.getNextBlockId(executedBlock.getId());
	}else if(instrType == "Expression"){
		string var,expression,inside = executedBlock.getInsideText();
		splitExp(inside,var,expression);
		int index = findVariable(var);
		if(index == variableVector.size()){
			variable newVariable = {var,0};
			variableVector.push_back(newVariable);
		}
		float val = postfixExprEval(convertToVec(infixToPostfix(expression)));
		variableVector[index].value = val;
		return logicScheme.getNextBlockId(executedBlock.getId());
	}
	else if(instrType == "If"){
		string insideText = executedBlock.getInsideText();
		vector<string> inside = proccesIf(insideText);
		float result1,result2;
        float operand1 = postfixExprEval(convertToVec(infixToPostfix(inside[0])));
        float operand2 = postfixExprEval(convertToVec(infixToPostfix(inside[2])));
		string op = inside[1];
		if(op == "<")
            result1 = MaiMic(operand1, operand2);
        else if(op == ">")
            result1 = MaiMare(operand1, operand2);
        else if(op == "==")
            result1 = Egal(operand1, operand2);
        else if(op == "!=")
            result1 = Diferit(operand1, operand2);
        else if(op == "<=")
            result1 = MaiMic(operand1, operand2) || Egal(operand1, operand2);
        else if(op == ">=")
            result1 = MaiMare(operand1, operand2) || Egal(operand1, operand2);
        if(inside.size()>3)
        {
            
            operand1 = postfixExprEval(convertToVec(infixToPostfix(inside[4])));
            operand2 = postfixExprEval(convertToVec(infixToPostfix(inside[6])));
            op = inside[5];
            string op2 = inside[3];
            if(op == "<")
                result2 = MaiMic(operand1, operand2);
            else if(op == ">")
                result2 = MaiMare(operand1, operand2);
            else if(op == "==")
                result2 = Egal(operand1, operand2);
            else if(op == "!=")
                result2 = -Egal(operand1, operand2);
            else if(op == "<=")
                result2 = MaiMic(operand1, operand2) || Egal(operand1, operand2);
            else if(op == ">=")
                result2 = MaiMare(operand1, operand2) || Egal(operand1, operand2);
            if(op2 == "&&")
                result1 = result1 && result2;
            else
                result1 = result1 || result2;
        }
       
        if(result1 == 1){
            return logicScheme.getTrueId(executedBlock.getId());
        }
        else{
            return logicScheme.getFalseId(executedBlock.getId());
        }
	}
	
}

void run(logicalScheme& logicScheme,vector<block >& blockItems,vector<menuItem> &menu,vector<pair<point,point> > &menuItems,vector<pair<pair<int,int>,pair<int,int> > >& connections){
	int Index = logicScheme.findBegin();
	string instrType = "Begin";
	variableVector.clear();
	while(instrType != "End"){
		Index = executeBlock(instrType,logicScheme.blocks[Index],logicScheme,blockItems,menu,menuItems,connections);
	}
	
}
