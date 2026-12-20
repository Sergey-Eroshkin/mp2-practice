#include "tokens.h"
#include <vector>

using namespace std;


void StringParse(const std::string& s, vector<string>& parts) {
	for (int i = 0; i < s.size(); i++) {
		if (s[i] == ' ') continue;
		if (s[i] != '(' && s[i] != ')' && s[i] != '_' && s[i] != '+' &&
			s[i] != '-' && s[i] != '*' && s[i] != '/' && s[i] != '.' &&
			!(s[i] >= 'a' && s[i] <= 'z') && !(s[i] >= 'A' && s[i] <= 'Z') &&
			!(s[i] >= '0' && s[i] <= '9'))
			throw invalid_argument("Incorrect symbol");
		if (s[i] == '(') parts.push_back("(");
		else if (s[i] == ')') parts.push_back(")");
		else if (s[i] == '+' || s[i] == '-' ||
			s[i] == '*' || s[i] == '/') {
			string op = "";
			op += s[i];
			parts.push_back(op);
		}
		else {
			string tmp = "";
			while (i < s.size() && ((s[i] >= '0' && s[i] <= '9') ||
									 s[i] == '.')) {
				tmp += s[i];
				i++;
			}
			if (tmp != "") {
				parts.push_back(tmp);
				i--;
				continue;
			}
			while (i < s.size() && ((s[i] >= '0' && s[i] <= '9') ||
				   s[i] == '.' || s[i] == '_' ||
				  (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'))) {
				tmp += s[i];
				i++;
			}
			if (tmp != "") {
				parts.push_back(tmp);
				i--;
				continue;
			}
		}
	}
}

void TokenParse(const std::string& s, vector<Token*>& tokens) {
	vector<string> parts;
	StringParse(s, parts);
	bool err = 0;
	for (int i = 0; i < parts.size(); i++) {
		if (parts[i] == "(")
			tokens.push_back(new TokenLeftParenthesis(parts[i]));
		else if (parts[i] == ")")
			tokens.push_back(new TokenRightParenthesis(parts[i]));
		else if (parts[i] == "+" || parts[i] == "-" ||
			parts[i] == "*" || parts[i] == "/") {
			try { tokens.push_back(new TokenOperation(parts[i])); }
			catch (...) { err = 1; }
		}
		else if (parts[i][0] >= '0' && parts[i][0] <= '9') {
			try { tokens.push_back(new TokenConstant(parts[i])); }
			catch (...) { err = 1; }
		}
		else {
			try { tokens.push_back(new TokenVariable(parts[i])); }
			catch (...) { err = 1; }
		}
	}
	if (err) {
		for (int i = 0; i < tokens.size(); i++) delete tokens[i];
		throw invalid_argument("lexically invalid expression");
	}
}
