#include <iostream>
#include <cctype>
#include <string>
#include <cstring>
using namespace std;

#define LETTER 0
#define DIGIT 1
#define UNKNOWN 99
#define EOF_TOKEN -1

#define INT_LIT 10
#define IDENT 11
#define ASSIGN_OP 20
#define ADD_OP 21
#define SUB_OP 22
#define MULT_OP 23
#define DIV_OP 24
#define LEFT_PAREN 25
#define RIGHT_PAREN 26

int charClass;
char lexeme[100];
char nextChar;
int lexLen;
int token;
int nextToken;
string input = "x=(t+3-w)";
int currentIndex = 0;

void addChar();
void getChar();
void getNonBlank();
int lex();
int lookup(char ch);

int lookup(char ch) {
    switch (ch) {
        case '(':
            addChar();
            nextToken = LEFT_PAREN;
            break;
        case ')':
            addChar();
            nextToken = RIGHT_PAREN;
            break;
        case '+':
            addChar();
            nextToken = ADD_OP;
            break;
        case '-':
            addChar();
            nextToken = SUB_OP;
            break;
        case '*':
            addChar();
            nextToken = MULT_OP;
            break;
        case '/':
            addChar();
            nextToken = DIV_OP;
            break;
        case '=':
            addChar();
            nextToken = ASSIGN_OP;
            break;
        default:
            addChar();
            nextToken = UNKNOWN;
            break;
    }
    return nextToken;
}

void addChar() {
    if (lexLen <= 98) {
        lexeme[lexLen++] = nextChar;
        lexeme[lexLen] = '\0';
    } else {
        cout << "Error - lexeme is too long" << endl;
    }
}

void getChar() {
    if (currentIndex < input.length()) {
        nextChar = input[currentIndex++];
        if (isalpha(nextChar))
            charClass = LETTER;
        else if (isdigit(nextChar))
            charClass = DIGIT;
        else
            charClass = UNKNOWN;
    } else {
        charClass = EOF_TOKEN;
    }
}

void getNonBlank() {
    while (isspace(nextChar))
        getChar();
}

int lex() {
    lexLen = 0;
    getNonBlank();

    switch (charClass) {
        case LETTER:
            addChar();
            getChar();
            while (charClass == LETTER || charClass == DIGIT) {
                addChar();
                getChar();
            }
            nextToken = IDENT;
            break;

        case DIGIT:
            addChar();
            getChar();
            while (charClass == DIGIT) {
                addChar();
                getChar();
            }
            nextToken = INT_LIT;
            break;

        case UNKNOWN:
            lookup(nextChar);
            getChar();
            break;

        case EOF_TOKEN:
            nextToken = EOF_TOKEN;
            strcpy(lexeme, "EOF");
            break;
    }

    cout << "Next token is: " << nextToken << ", Next lexeme is " << lexeme << endl;
    return nextToken;
}

int main() {
    cout << "Processing the expression: " << input << endl;
    currentIndex = 0;
    getChar();

    do {
        lex();
    } while (nextToken != EOF_TOKEN);

    return 0;
}

1.	Preprocessor Directives and Definitions

#define LETTER 0
#define DIGIT 1
#define UNKNOWN 99
#define EOF_TOKEN -1
#define INT_LIT 10
#define IDENT 11
#define ASSIGN_OP 20
#define ADD_OP 21
#define SUB_OP 22
#define MULT_OP 23
#define DIV_OP 24
#define LEFT_PAREN 25
#define RIGHT_PAREN 26

o	#define statements define constants that are used to recognize different types of characters (for example, letters, digits, unknown characters, or end-of-file) and assign unique integer values for token types (for example, integer literals, identifiers, operators).
o	Token Types:
•	INT_LIT (10): Integer literal.
•	IDENT (11): Identifier (usually a variable).
•	ADD_OP (21), SUB_OP (22) operators.________________________________________
2.	Global Variables

int charClass;
char lexeme[100];
char nextChar;
int lexLen;
int token;
int nextToken;
string input = "x=(t+3-w)";
int currentIndex = 0;

•charClass: Stores the class of the current character (whether it's a letter, digit, or unknown).
• lexeme[]: An array to store the current token as a string.
•nextChar: Contains the current character being read.
•lexLen: Keeps track of the length of the current lexeme.
• token: Preserves the existing token type.
• nextToken: Contains the token type of the next token.
• input: A string of the expression to process ("x=(t+3-w)").
• currentIndex: Refers to the current index in the input string.________________________________________


3. Helper Functions
a. addChar()
void addChar() {
    if (lexLen <= 98) {
        lexeme[lexLen++] = nextChar;
        lexeme[lexLen] = '\0';
    } else {
        cout << "Error - lexeme is too long" << endl;
    }
}

•	This function adds the current character (nextChar) to the lexeme string (lexeme[]).
•	If the lexeme's length exceeds 98 characters, it raises an error.

b. getChar()
void getChar() {
    if (currentIndex < input.length()) {
        nextChar = input[currentIndex++];
        if (isalpha(nextChar))
            charClass = LETTER;
        else if (isdigit(nextChar))
            charClass = DIGIT;
        else
            charClass = UNKNOWN;
    } else {
        charClass = EOF_TOKEN;
    }
}

•	getChar() reads the next character from the input string.
•	It classifies the character as either a letter, digit, or unknown symbol. If the character is the end of the string, it sets charClass to EOF_TOKEN.

c. getNonBlank()
cpp
CopyEdit
void getNonBlank() {
    while (isspace(nextChar))
        getChar();
}
•	This function skips over any whitespace (spaces, tabs, etc.) by repeatedly calling getChar() until a non-whitespace character is encountered.
________________________________________


4. lookup(char ch) Function

int lookup(char ch) {
    switch (ch) {
        case '(':
            addChar();
            nextToken = LEFT_PAREN;
            break;
        case ')':
            addChar();
            nextToken = RIGHT_PAREN;
            break;
        case '+':
            addChar();
            nextToken = ADD_OP;
            break;
        case '-':
            addChar();
            nextToken = SUB_OP;
            break;
        case '*':
            addChar();
            nextToken = MULT_OP;
            break;
        case '/':
            addChar();
            nextToken = DIV_OP;
            break;
        case '=':
            addChar();
            nextToken = ASSIGN_OP;
            break;
        default:
            addChar();
            nextToken = UNKNOWN;
            break;
    }
    return nextToken;
}

•.lookup() processes certain symbols which are parentheses or operators.
• If the character is an operator or parenthesis, it appends it to the current lexeme and sets the appropriate token type (ADD_OP for +, LEFT_PAREN for ()).________________________________________


5. The lex() Function
int lex() {
    lexLen = 0;
    getNonBlank();

    switch (charClass) {
        case LETTER:
            addChar();
            getChar();
            while (charClass == LETTER || charClass == DIGIT) {
                addChar();
                getChar();
            }
            nextToken = IDENT;
            break;

        case DIGIT:
            addChar();
            getChar();
            while (charClass == DIGIT) {
                addChar();
                getChar();
            }
            nextToken = INT_LIT;
            break;

        case UNKNOWN:
            lookup(nextChar);
            getChar();
            break;

        case EOF_TOKEN:
            nextToken = EOF_TOKEN;
            strcpy(lexeme, "EOF");
            break;
    }

    cout << "Next token is: " << nextToken << ", Next lexeme is " << lexeme << endl;
    return nextToken;
}
