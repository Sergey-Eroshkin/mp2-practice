#ifndef __POSTFIX_FORM_H__
#define __POSTFIX_FORM_H__

#include <iostream>
#include <vector>
#include <set>
#include <map>
#include "stack.h"


class ArithmeticExpression {
	std::string expression, postfix_form = "";
	vector<char> operands;
	
	bool isOperation(char) const;
	bool isOperand(char) const;
	bool correctness(const std::string&) const;
	double execute(double, double, char) const;
public:
	ArithmeticExpression(const std::string&);
	double compute(const vector<pair<char, double>>&) const;
	const vector<char>& getUniqueOperands();
	const std::string& getPostfixForm() const noexcept;
};

#endif