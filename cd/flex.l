%{
#include <stdio.h>
#include <math.h>
%}
DIGIT [0-9]
ID [a-z][a-z0-9]*
%%

{DIGIT}+ {
printf( "An integer: %s (%d)\n", yytext,
atoi( yytext ) );
}
{DIGIT}+"."{DIGIT}* {
printf( "A float: %s (%g)\n", yytext,
atof( yytext ) );
}
if|then|begin|end|procedure|function|void|int|double|float {
printf( "A keyword: %s\n", yytext );
}

{ID} printf( "An identifier: %s\n", yytext );
"+"|"-"|"*"|"/"|">"|"<"|"=="|"=" printf( "An operator: %s\n", yytext );
"{"[\^{}}\n]*"}"|";"|":" {printf("seperator : %s\n",yytext);}
[ \t\n]+
. printf( "Unrecognized character: %s\n", yytext );
%%


int yywrap(){}
int main(){
	FILE *fp=fopen("intput_2.c","r");
	yyin=fp;
	yylex();
	fclose(fp);
	return 0;
}

