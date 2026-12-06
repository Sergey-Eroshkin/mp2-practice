#include <iostream>
#include <string>
#include "postfix_form.h"

using namespace std;

int main()
{
    try {
        string s;
        cout << "Insert expression: ";
        getline(cin, s);
        ArithmeticExpression ae(s);
        cout << "Original expression: " << s << '\n';
        cout << "Postfix form: " << ae.getPostfixForm() << '\n';
        vector<TokenVariable*> values = ae.getUniqueOperands();
        for (int i = 0; i < values.size(); i++) {
            cout << "Insert value of " << values[i]->data << ": ";
            cin >> values[i]->value;
        }
        cout << s << " = " << ae.compute(values) << endl;
    }
    catch (exception e) {
        cout << e.what() << endl;
    }
    //ArithmeticExpression ae("a - b");
    //string s = "(a1 * b_5 + 0.5) - (a / (12.25 - AA)) - ((a + b) * c)";
    return 0;
}
