#include "postfix_form.h"
 
bool ArithmeticExpression::isOperation(Token* t) const {
	return t->type == operation;
}

bool ArithmeticExpression::isOperand(Token* t) const {
	return t->type == variable || t->type == constant;
}

bool ArithmeticExpression::correctness(const vector<Token*>& tokens)
const noexcept {
	if (tokens.empty()) return false;
	TStack<char> braces(tokens.size());
	for (int i = 0; i < tokens.size(); i++) {
		if (tokens[i]->data == "(") braces.push('(');
		if (tokens[i]->data == ")") {
			if (!braces.isEmpty()) braces.pop();
			else return false;
		}
	}
	if (!braces.isEmpty()) return false;
	if (isOperation(tokens[0]) && tokens[0]->data != "-") return false;
	if (isOperation(tokens[tokens.size() - 1])) return false;
	for (int i = 0; i < tokens.size() - 1; i++) {
		if (tokens[i]->type == rightp && tokens[i + 1]->type == leftp)
			return false;
		if (isOperand(tokens[i]) && tokens[i + 1]->type == leftp) return false;
		if (tokens[i]->type == rightp && isOperand(tokens[i + 1]))
			return false;
		if (isOperation(tokens[i]) && isOperation(tokens[i + 1])) return false;
		if (tokens[i]->type == leftp &&
			(isOperation(tokens[i + 1]) && tokens[i + 1]->data != "-"
				|| tokens[i + 1]->type == rightp)) return false;
		if (isOperand(tokens[i]) && isOperand(tokens[i + 1])) return false;
		if (isOperation(tokens[i]) && tokens[i + 1]->type == rightp)
			return false;
	}
	return true;
}


void ArithmeticExpression::pushOperation(Token* token, TStack<Token*>& op) {
	if (isOperation(token) &&
		static_cast<TokenOperation*>(token)->priority == 2) {
		while (!op.isEmpty() && isOperation(op.top()) &&
			static_cast<TokenOperation*>(op.top())->priority == 2) {
			postfix_form.push_back(op.top());
			op.pop();
		}
		op.push(token);
	}
	if (isOperation(token) &&
		static_cast<TokenOperation*>(token)->priority == 1) {
		while (!op.isEmpty() && isOperation(op.top()) &&
			static_cast<TokenOperation*>(op.top())->priority >= 1) {
			postfix_form.push_back(op.top());
			op.pop();
		}
		op.push(token);
	}
}

ArithmeticExpression::ArithmeticExpression(const std::string& exp) :
	expression(exp) {
	vector<Token*> tmp;
	TokenParse(exp, tmp);
	if (!correctness(tmp)) {
		for (int i = 0; i < tmp.size(); i++) delete tmp[i];
		throw invalid_argument("Incorrect arithmetic expression!");
	}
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
			else if (tmp[i]->type == leftp) op.push(tmp[i]);
			else pushOperation(tmp[i], op);
		}
		i++;
	}
	while (!op.isEmpty()) {
		postfix_form.push_back(op.top());
		op.pop();
	}
}

double ArithmeticExpression::compute(vector<TokenVariable*>& values) const {
	TStack<double> ans(postfix_form.size());
	for (int i = 0; i < postfix_form.size(); i++) {
		if (postfix_form[i]->type == constant)
			ans.push(stod(static_cast<TokenConstant*>(postfix_form[i])->data));
		else if (postfix_form[i]->type == variable) {
			for (int j = 0; j < values.size(); j++) {
				if (values[j]->data == postfix_form[i]->data) {
					ans.push(values[j]->value);
					break;
				}
			}
		}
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

const string ArithmeticExpression::getPostfixForm() const noexcept {
	string s = "";
	for (int i = 0; i < postfix_form.size(); i++)
		s += postfix_form[i]->data + ' ';
	return s;                                           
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

void ArithmeticExpression::getUniqueOperandsAsStrings(vector<string>& v){
	getUniqueOperands();
	for (int i = 0; i < vars.size(); i++) {
		cout << vars[i]->data << endl;
		v.push_back(vars[i]->data);
	}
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

ArithmeticExpression::~ArithmeticExpression() {
	for (int i = 0; i < postfix_form.size(); i++) delete postfix_form[i];
}
