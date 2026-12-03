#include <iostream>
#include <stack>
#include <map>
#include <fstream>
#include <cmath>

static void reverseStack(std::stack<char> &st) {
    std::stack<char> temp;
    while (!st.empty()) {
        temp.push(st.top());
        st.pop();
    }
    st = temp;
}
static void setColorStack(std::stack<char> &st, int size) {
    std::string pattern = "roygbv";

    std::stack<char> colorStack;

    for (int i = 0; i < size; ++i) {
        for (auto it = pattern.rbegin(); it != pattern.rend(); ++it) {
            colorStack.push(*it);
        }
    }
    st = colorStack;
}

static void popNumber(std::stack<char> &st, int numPops) {
    for (int i = 0; i < numPops; ++i) {
        st.pop();
    }
}

int main() {
    std::stack<char> st;
    std::stack<char> colorStack;
    const std::map<char,int> CHARMAP = {{'r',1}, {'o',2}, {'y',3}, {'g',4}, {'b',5}, {'v',6}};
    std::fstream file("input.txt");
    char c;

    while (file >> c) {
        st.push(c);
    }
    reverseStack(st);
    setColorStack(colorStack, st.size() + 1);

    int mvCount = 0;
    while (!st.empty()) {
        char target = st.top();
        st.pop();
        if (target == colorStack.top()) {
            popNumber(colorStack, 6);
            mvCount += 6;
        }
        else {
            int shift = ((CHARMAP.at(target) - CHARMAP.at(colorStack.top())) + 6) % 6;
            popNumber(colorStack, shift);
            mvCount+=shift;
        }
    }

    std::cout << "The robot traveled a distance of " << mvCount << std::endl;
    std::cout << st.empty() << std::endl;
    return 0;
}

