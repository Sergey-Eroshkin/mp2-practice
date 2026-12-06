#include <iostream>
#include <string>
#include "postfix_form.h"

using namespace std;

int main()
{
    /*try {
        string s;
        cout << "Insert expression: ";
        getline(cin, s);
        ArithmeticExpression one(s);
        cout << "Original expression: " << s << '\n';
        cout << "Postfix form: " << one.getPostfixForm() << '\n';
        vector<char> ops = one.getUniqueOperands();
        vector<pair<char, double>> values(ops.size());
        for (int i = 0; i < ops.size(); i++) {
            values[i].first = ops[i];
            cout << "Insert value of " << ops[i] << ": ";
            cin >> values[i].second;
        }
        cout << s << " = " << one.compute(values) << endl;
    }
    catch (exception e) {
        cout << e.what() << endl;
    }*/
    ArithmeticExpression ae("(a1 * b_5 + 0.5) - (a / (12.25 - AA)) - ((a + b) * c)");
    //string s = "(a1 * b_5 + 0.5) - (a / (12.25 - AA)) - ((a + b) * c)";
    return 0;
}
