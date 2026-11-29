#include "postfix_form.h"

bool ArithmeticExpression::isOperation(char x) const {
	return (x == '+' || x == '-' || x == '/' || x == '*');
}

bool ArithmeticExpression::isOperand(char x) const {
	return (x >= 'a' && x <= 'z');
}

bool ArithmeticExpression::correctness(const std::string& s) const {
	TStack<char> braces(s.size());
	for (int i = 0; i < s.size(); i++) {
		if (s[i] == '(') braces.push(s[i]);
		if (s[i] == ')') {
			if (!braces.isEmpty()) braces.pop();
			else return false;
		}
	}
	if (!braces.isEmpty()) return false;
	if (isOperation(s[0]) && s[0] != '-') return false;
	if (isOperation(s[s.size() - 1])) return false;
	for (int i = 0; i < s.size() - 1; i++) {
	if (s[i] == ')' && s[i + 1] == '(') return false;
		if (isOperand(s[i]) && s[i + 1] == '(') return false;
		if (s[i] == ')' && isOperand(s[i + 1])) return false;
		if (isOperation(s[i]) && isOperation(s[i + 1])) return false;
		if (s[i] == '(' &&
			(isOperation(s[i + 1]) && s[i + 1] != '-' || s[i + 1] == ')'))
			return false;
		if (isOperand(s[i]) && isOperand(s[i + 1])) return false;
		if (isOperation(s[i]) && s[i + 1] == ')') return false;
	}
	return true;
}

ArithmeticExpression::ArithmeticExpression(const std::string& exp) : expression(exp) {
	string compressed = "";
	for (char x : exp) if (x != ' ') compressed += x;
	if (!correctness(compressed))
		throw invalid_argument("Incorrect arithmetic expression!");
	TStack<char> op(compressed.size());
	int i = 0;
	while (i < compressed.size()) {
		if (compressed[i] == ' ') continue;
		if (compressed[i] == '(' && i + 1 < compressed.size() &&
			compressed[i + 1] == '-') {
			op.push('(');
			postfix_form += '0';   // ...(-...) case
			op.push('-');
			i += 2;
			continue;
		}
		if (compressed[i] >= 'a' && compressed[i] <= 'z') {
			postfix_form += compressed[i];
		}
		else {
			if (compressed[i] == ')') {
				while (!op.isEmpty() && op.top() != '(') {
					postfix_form += op.top();
					op.pop();
				}
				assert(op.isEmpty() || (!op.isEmpty() && op.top() == '('));
				if (!op.isEmpty()) op.pop();
			}
			if (compressed[i] == '(') op.push(compressed[i]);
			if (compressed[i] == '/' || compressed[i] == '*') {
				while (!op.isEmpty() &&
					(op.top() == '*' || op.top() == '/')) {
					postfix_form += op.top();
					op.pop();
				}
				op.push(compressed[i]);
			}
			if (compressed[i] == '+' || compressed[i] == '-') {
				while (!op.isEmpty() &&
					(op.top() == '*' || op.top() == '/' ||
					 op.top() == '+' || op.top() == '-')) {
					postfix_form += op.top();
					op.pop();
				}
				op.push(compressed[i]);
			}
		}
		i++;
	}
	while (!op.isEmpty()) {
		postfix_form += op.top();
		op.pop();
	}
}

double ArithmeticExpression::compute(const vector<pair<char, double>>& value) const {
	TStack<double> ans(postfix_form.size());
	for (int i = 0; i < postfix_form.size(); i++) {
		if (postfix_form[i] == '0') ans.push(0);
		else if (postfix_form[i] >= 'a' && postfix_form[i] <= 'z') {
			for (pair<char, double> p : value) {
				if (p.first == postfix_form[i]) ans.push(p.second);
			}
		}
		else {
			double op1, op2;
			op1 = ans.top(); ans.pop();
			if (ans.isEmpty() && postfix_form[i] == '-') {
				ans.push(-op1);   // - in the beggining of the expression
				continue;
			}
			op2 = ans.top(); ans.pop();
			ans.push(execute(op1, op2, postfix_form[i]));
		}
	}
	return ans.top();
}

const string& ArithmeticExpression::getPostfixForm() const noexcept {
	return postfix_form;
}

const vector<char>& ArithmeticExpression::getUniqueOperands() {
	if (!operands.empty()) return operands;
	for (int i = 0; i < postfix_form.size(); i++) {
		if (isOperand(postfix_form[i])) {
			bool f = 0;
			for (int j = 0; j < operands.size(); j++) {
				if (operands[j] == postfix_form[i]) f = 1;
			}
			if (!f) operands.push_back(postfix_form[i]);
		}
	}
	return operands;
}

double ArithmeticExpression::execute(char op1, char op2, char operation) const {
	double res = 0.0;
	switch (operation) {
	case '+':
		res = op2 + op1;
		break;
	case '-':
		res = op2 - op1;
		break;
	case '/':
		if (op1 == 0.0)
			throw invalid_argument("Division by zero!");
		res = op2 / op1;
		break;
	case '*':
		res = op2 * op1;
		break;
	}
	return res;
}
