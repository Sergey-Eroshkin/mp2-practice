#ifndef __TOKENS_H_
#define __TOKENS_H_

#include <iostream>
#include <string>

using namespace std;

struct Token {
	string data;
	Token() = default;
	explicit Token(const string& s) : data(s) {}
	Token(const Token&) = default;
	Token& operator=(const Token&) = default;
	Token(Token&&) = default;
	Token& operator=(Token&&) = default;
	virtual ~Token() = default;
	virtual string get() const = 0;
};

ostream& operator<<(ostream& os, const Token& t) {
	os << t.get();
	return os;
}

struct TokenVariable : public Token {
	double value;
	explicit TokenVariable(const string& s) : Token(s) {}
	string get() const override { return data; }
	void Input() {
		cout << "Insert value of " << data << ": ";
		cin >> value;
	}
};

struct TokenConstant : public Token {
	explicit TokenConstant(const string& s) : Token(s) {};
	string get() const override { return data; }
};

struct TokenOperation : public Token {
	int priority;
	explicit TokenOperation(const string& s) : Token(s) {
		switch (s[0]) {
		case '+':
			priority = 1;
			break;
		case '-':
			priority = 1;
			break;
		case '*':
			priority = 2;
			break;
		case '/':
			priority = 2;
			break;
		default:
			priority = 0;
			throw invalid_argument(to_string(data[0]) + "isn't operation!");
		}
	}
	string get() const override { return data; }
	int get_priority() const { return priority; }
	double execute(double a, double b){
		switch (data[0]) {
		case '+':
			return a + b;
		case '-':
			return a - b;
		case '*':
			return a * b;
		case '/':
			if (b == 0.0) throw invalid_argument("Division by zero");
			else return a / b;
		default:
			throw invalid_argument(to_string(data[0]) + "isn't operation!");
		}
	}
};


struct TokenLeftParenthesis : public Token {
	explicit TokenLeftParenthesis(const string& s) : Token(s) {};
	string get() const override { return data; }
};

struct TokenRightParenthesis : public Token {
	explicit TokenRightParenthesis(const string& s) : Token(s) {};
	string get() const override { return data; }
};
#endif