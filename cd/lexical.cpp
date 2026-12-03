#include <bits/stdc++.h>
using namespace std;
bool checkIdentifier(string,vector<string>&,vector<string>&);
bool isNum(string,vector<string>&);
int main(){
	unordered_set<string> st={"int","double","float",".","return"};
	unordered_set<string> oper={"+","-","*","/","%","=","==",};
	unordered_set<string> seperator={"(",")","{","}",":",",",";"};
string item_name;
ifstream nameFileout;
vector<string> identifier;
vector<string> keyword;
vector<string> opera;
vector<string> num;
vector<string> sep;
nameFileout.open("input.c");

cout<<"--------- valid tokens are : ----------"<<endl;

while (nameFileout >> item_name)
{
    if(st.find(item_name)!=st.end()) keyword.push_back(item_name);
    else if(seperator.find(item_name)!=seperator.end()) sep.push_back(item_name);
    else if(oper.find(item_name) != oper.end()) opera.push_back(item_name);
    else if(isNum(item_name,num)){}
    else if(!checkIdentifier(item_name,identifier,sep)) cout<<"error it is not an valid identifier  "<<item_name<<endl;
}
nameFileout.close();
	cout<<"============= identifier ==============="<<endl;
	for(auto it : identifier) cout<<it<<endl;
	cout<<"============= keyword =================="<<endl;
	for(auto it : keyword) cout<<it<<endl;
	cout<<"============ operator =================="<<endl;
	for(auto it : opera) cout<<it<<endl;
	cout<<"============ literal number ===================="<<endl;
	for(auto it : num) cout<<it<<endl;
	cout<<"============ seperator ===================="<<endl;
	for(auto it : sep) cout<<it<<endl;
	return 0;
}

bool checkIdentifier(string s,vector<string>& ident,vector<string>& key){
	if(s.size()<=0 || !(s[0]>='a' && s[0]<='z' || s[0]>='A' && s[0] <='Z' || s[0] =='_')) return false;
	for(auto it : s){
		if(!(it>='a' && it<='z' || it>='A' && it <='Z' || it =='_')) return false;
	}
	if(s[s.size()-1]==';'){
		ident.push_back(s.substr(0,s.size()-1));
		key.push_back(";");
	}
	ident.push_back(s);
	return true;
}

bool isNum(string s,vector<string>& num){
	for(auto it : s){
		if(!(it>='0' && it<='9' || it=='.')) return false;
	}
	num.push_back(s);
	return true;
}




