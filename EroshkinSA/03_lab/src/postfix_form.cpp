#include "postfix_form.h"
 
bool ArithmeticExpression::isOperation(Token* t) const {
	return t->type == operation;
}

bool ArithmeticExpression::isOperand(Token* t) const {
	return t->type == variable || t->type == constant;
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
	vector<Token*> tmp;
	parse(s, tmp);
	if (isOperation(tmp[0]) && tmp[0]->data != "-") return false;
		if (isOperation(tmp[tmp.size() - 1])) return false;
		for (int i = 0; i < tmp.size() - 1; i++) {
		if (tmp[i]->type == rightp && tmp[i + 1]->type == leftp) return false;
			if (isOperand(tmp[i]) && tmp[i + 1]->type == leftp) return false;
			if (tmp[i]->type == rightp && isOperand(tmp[i + 1])) return false;
			if (isOperation(tmp[i]) && isOperation(tmp[i + 1])) return false;
			if (tmp[i]->type == leftp &&
				(isOperation(tmp[i + 1]) && tmp[i + 1]->data != "-" || tmp[i + 1]->type == rightp))
				return false;
			if (isOperand(tmp[i]) && isOperand(tmp[i + 1])) return false;
			if (isOperation(tmp[i]) && tmp[i + 1]->type == rightp) return false;
		}
		return true;
}

ArithmeticExpression::ArithmeticExpression(const std::string& exp) : expression(exp) {
	string compressed = "";
	for (char x : exp) if (x != ' ') compressed += x;
	if (!correctness(compressed))
		throw invalid_argument("Incorrect arithmetic expression!");
	vector<Token*> tmp;
	parse(compressed, tmp);
	TStack<Token*> op(tmp.size());
	int i = 0;
	while (i < tmp.size()) {
		if (tmp[i]->type == leftp && i + 1 < tmp.size() &&
			isOperation(tmp[i + 1]) && tmp[i + 1]->data == "-") {
			op.push(tmp[i]);
			TokenConstant* zero = new TokenConstant;
			postfix_form.push_back(zero);
			op.push(tmp[i + 1]);
			i += 2;
			continue;
		}

		if (isOperand(tmp[i])) {
			postfix_form.push_back(tmp[i]);
		}
		else {
			if (tmp[i]->type == rightp) {
				while (!op.isEmpty() && op.top()->type != leftp) {
					postfix_form.push_back(op.top());
					op.pop();
				}
				if (!op.isEmpty()) op.pop();
			}

			if (tmp[i]->type == leftp) op.push(tmp[i]);
			
			if (isOperation(tmp[i]) &&
				static_cast<TokenOperation*>(tmp[i])->priority == 2) {
				while (!op.isEmpty() && isOperation(op.top()) &&
					static_cast<TokenOperation*>(op.top())->priority == 2) {
					postfix_form.push_back(op.top());
					op.pop();
				}
				op.push(tmp[i]);
			}

			if (isOperation(tmp[i]) &&
				static_cast<TokenOperation*>(tmp[i])->priority == 1) {
				while (!op.isEmpty() && isOperation(op.top()) &&
					static_cast<TokenOperation*>(op.top())->priority >= 1) {
					postfix_form.push_back(op.top());
					op.pop();
				}
				op.push(tmp[i]);
			}
		}
		i++;
	}
	while (!op.isEmpty()) {
		postfix_form.push_back(op.top());
		op.pop();
	}

	for (int i = 0; i < postfix_form.size(); i++) cout << *postfix_form[i] << endl;
}

double ArithmeticExpression::compute() const {
	TStack<double> ans(postfix_form.size());
	for (int i = 0; i < postfix_form.size(); i++) {
		if (postfix_form[i]->type == constant)
			ans.push(stod(static_cast<TokenConstant*>(postfix_form[i])->data));
		else if (postfix_form[i]->type == variable)
			ans.push(static_cast<TokenVariable*>(postfix_form[i])->value);
		else {
			double op1, op2;
			op1 = ans.top(); ans.pop();
			if (ans.isEmpty() && isOperation(postfix_form[i]) &&
				postfix_form[i]->data == "-") {
				ans.push(-op1);
				continue;
			}
			op2 = ans.top(); ans.pop();
			ans.push(execute(op1, op2,
				static_cast<TokenOperation*>(postfix_form[i])));
		}
	}
	return ans.top();
}

const vector<Token*>& ArithmeticExpression::getPostfixForm() const noexcept {
	return postfix_form;
}

const vector<TokenVariable*>& ArithmeticExpression::getUniqueOperands() {
	if (!vars.empty()) return vars;
	for (int i = 0; i < postfix_form.size(); i++) {
		if (postfix_form[i]->type == variable) {
			bool f = 0;
			for (int j = 0; j < vars.size(); j++) {
				if (vars[j]->data == postfix_form[i]->data) f = 1;
			}
			if (!f)
				vars.push_back(static_cast<TokenVariable*>(postfix_form[i]));
		}
	}
	return vars;
}

double ArithmeticExpression::execute(double a, double b, TokenOperation* op)
const {
	double res = 0.0;
	switch (op->data[0]) {
	case '+':
		res = b + a;
		break;
	case '-':
		res = b - a;
		break;
	case '/':
		if (a == 0.0)
			throw invalid_argument("Division by zero!");
		res = b / a;
		break;
	case '*':
		res = b * a;
		break;
	}
	return res;
}
