#include "tokens.h"
#include <vector>

using namespace std;

void parse(const std::string& s, vector<Token*>& v) {              // ðàçáèòü íà íåñêîëüêî ôóíêöèé (êàê?...)
	std::string tmp = "";
	for (int i = 0; i < s.size();) {
		if (s[i] == '(') {
			tmp += s[i];
			v.push_back(new TokenLeftParenthesis(tmp));
			tmp = "";
			i++;
		}
		else if (s[i] == ')') {
			tmp += s[i];
			v.push_back(new TokenRightParenthesis(tmp));
			tmp = "";
			i++;
		}
		else if (s[i] == '-' || s[i] == '+' || s[i] == '*' || s[i] == '/') {
			tmp += s[i];
			v.push_back(new TokenOperation(tmp));
			tmp = "";
			i++;
		}
		else if (s[i] >= '0' && s[i] <= '9') {
			while ((i < s.size()) && ((s[i] >= '0' && s[i] <= '9')
				|| (s[i] == '.'))) {
				tmp += s[i];
				i++;
			}
			bool f = 0, err = 0;
			for (int i = 0; i < tmp.size(); i++) {       // ÷åêåð íà âàëèäíîñòü êîíñòàíòû
				if (s[i] == '.') {
					if (f) {
						err = 1;
						break;
					}
					f = 1;
					if (i == 0 || i == tmp.size() - 1) {
						err = 1;
						break;
					}
					if (!(s[i - 1] >= '0' && s[i - 1] <= '9') ||
						!(s[i + 1] >= '0' && s[i + 1] <= '9')) {
						err = 1;
						break;
					}
				}
			}
			if (err) {
				for (int i = 0; i < v.size(); i++) delete v[i];  // ??? ñîçäàíèå "îá¸ðòêè" - êëàññà   YES!!!!!
				                                                 // õðàíèëêè âåêòîðà óêàçîâ íà òîêåíû,
				                                                 // êîòîðàÿ áóäåò óäàëÿòüñÿ ñâîèì äåñòðóêòîðîì

			}
			v.push_back(new TokenConstant(tmp));
			tmp = "";
		}
		else if (s[i] == '_' || (s[i] >= 'a' && s[i] <= 'z') ||
			(s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= '0' && s[i] <= '9')) {
			while ((i < s.size()) && (s[i] == '_' ||
			   (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z') ||
				(s[i] >= '0' && s[i] <= '9'))) {
				tmp += s[i];
				i++;
			}
			v.push_back(new TokenVariable(tmp));
			tmp = "";
		}
		else {
			for (int i = 0; i < v.size(); i++) delete v[i];
			throw invalid_argument("Unknown symbol!");
		}
	}
}
