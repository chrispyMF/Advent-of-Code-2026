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

static void pushNumber(std::stack<char> &st, int numPushs, char target) {
    for (int i = 0; i < numPushs; ++i) {
        st.push(target);
    }
}

int main() {
    std::stack<char> st;
    std::stack<char> colorStack;
    const std::map<char,int> CHARMAP = {{'r',1}, {'o',2}, {'y',3}, {'g',4}, {'b',5}, {'v',6}};
    std::map<char,int> charCount = {{'r',0}, {'o',0}, {'y',0}, {'g',0}, {'b',0}, {'v',0}};
    std::fstream file("input.txt");
    char c;

    while (file >> c) {
        st.push(c);
    }
    reverseStack(st);
    setColorStack(colorStack, st.size() + 1);
    std::stack<char> countStack = st;
    while (!countStack.empty()) {
        charCount[countStack.top()]++;
        countStack.pop();
    }
    st = std::stack<char>();
    pushNumber(st, charCount['r'], 'r');
    pushNumber(st, charCount['v'], 'v');
    pushNumber(st, charCount['b'], 'b');
    pushNumber(st, charCount['g'], 'g');
    pushNumber(st, charCount['y'], 'y');
    pushNumber(st, charCount['o'], 'o');
    reverseStack(st);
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

