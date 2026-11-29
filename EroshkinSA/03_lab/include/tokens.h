#ifndef __TOKENS_H_
#define __TOKENS_H_

#include <iostream>
#include <vector>
#include <string>

using namespace std;

enum type_t {
	variable, constant, operation, leftp, rightp, token
};

struct Token {
	std::string data;
	type_t type = token;
	Token() = default;
	explicit Token(const std::string& s) : data(s) {}
	Token(const Token&) = default;
	Token& operator=(const Token&) = default;
	Token(Token&&) = default;
	Token& operator=(Token&&) = default;
	virtual ~Token() = default;
	virtual std::string get() const = 0;
};

void parse(const string&, vector<Token*>&);

inline ostream& operator<<(ostream& os, const Token& t) {
	os << t.get();
	return os;
}

struct TokenVariable : public Token {
	double value;
	explicit TokenVariable(const std::string& s) : Token(s), value(0.0) {
		type = variable;
	}
	std::string get() const override { return data; }
	void Input() {
		cout << "Insert value of " << data << ": ";
		cin >> value;
	}
};

struct TokenConstant : public Token {
	TokenConstant() : Token("0") {
		type = constant;
	}
	explicit TokenConstant(const std::string& s) : Token(s) {
		type = constant;
	};
	std::string get() const override { return data; }
};

struct TokenOperation : public Token {
	int priority;
	explicit TokenOperation(const std::string& s) : Token(s) {
		type = operation;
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
	std::string get() const override { return data; }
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
			throw invalid_argument(data[0] + "isn't operation!");
		}
	}
};


struct TokenLeftParenthesis : public Token {
	explicit TokenLeftParenthesis(const std::string& s) : Token(s) {
		type = leftp;
	};
	std::string get() const override { return data; }
};

struct TokenRightParenthesis : public Token {
	explicit TokenRightParenthesis(const std::string& s) : Token(s) {
		type = rightp;
	};
	std::string get() const override { return data; }
};
#endif