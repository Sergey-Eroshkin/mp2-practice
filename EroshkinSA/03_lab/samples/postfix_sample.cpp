#include <iostream>
#include <string>
#include "postfix_form.h"

using namespace std;

int main()
{
    string s;
    int mode = 1;
    do {
        try {
            if (mode == 1) {
                cout << "Insert expression: ";
                getline(cin, s);
                cout << "new s = '" << s << '\'' << endl;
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
            if (mode == 2) {
                ArithmeticExpression ae(s);
                vector<TokenVariable*> values = ae.getUniqueOperands();
                for (int i = 0; i < values.size(); i++) {
                    cout << "Insert value of " << values[i]->data << ": ";
                    cin >> values[i]->value;
                }
                cout << s << " = " << ae.compute(values) << endl;
            }
            cout << "If you want to continue working with that" <<
                " expression press 2.\nTo insert to insert " <<
                "new expression press 1.\nTo exit press 0\n";
            cin >> mode;
            if(mode == 1) getline(cin, s);
        }
        catch (exception e) {
            cout << e.what() << endl;
            break;
        }
    } while (mode != 0);
    //ArithmeticExpression ae("a - b");
    //string s = "(a1 * b_5 + 0.5) - (a / (12.25 - AA)) - ((a + b) * c)";
    return 0;
}
