#ifndef __POSTFIX_FORM_H__
#define __POSTFIX_FORM_H__

#include <iostream>
#include <vector>
#include <set>
#include <map>
#include "stack.h"
#include "tokens.h"

class ArithmeticExpression {
	std::string expression;
	vector<Token*> postfix_form;
	vector<TokenVariable*> vars;

	bool isOperation(Token*) const;
	bool isOperand(Token*) const;
	bool correctness(const vector<Token*>&) const noexcept;
	double execute(double, double, TokenOperation*) const;
	void pushOperation(Token*, TStack<Token*>&);
public:
	ArithmeticExpression(const std::string&);
	double compute() const;
	const vector<TokenVariable*>& getUniqueOperands();
	const vector<Token*>& getPostfixForm() const noexcept;
	~ArithmeticExpression();
};

#endif